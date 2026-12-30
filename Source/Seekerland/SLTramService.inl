// Station distances come from the actual rail path, including the sloped Hasler section.
// The visible doors, stop display and boarding gate all use this single clock.
struct FTramRun
{
    TWeakObjectPtr<AActor> Car,Leaf[2];
    TWeakObjectPtr<UTextRenderComponent> Boards[2];
    int LastBoard=INDEX_NONE;
    bool Requested=false,Outward=true;
    const FNorthLine* Path=nullptr;
    double Distance=0.,Wait=0.,Open=0.;
    int Here=INDEX_NONE,Next=0;
    bool South=false;
    int Number() const {return South?3:9;}
    int End() const {return South?2:1;}
    double Mark(int Index) const {return Index==0?Path->Station:Index==End()?Path->Hirsch:Path->Middle;}
    const TCHAR* Name(int Index) const {
        if(!South)return Index==0?TEXT("Bahnhof"):TEXT("Hirschengraben");
        return Index==0?TEXT("Kocherpark"):Index==1?TEXT("Hasler"):TEXT("Eigerplatz");
    }
    int MetresTo(int Index) const {
        if(Here==Index)return 0;
        const double Target=Mark(Index),Turn=Outward?Path->Hirsch:Path->Station;
        const double Travel=(Target-Distance)*(Outward?1.:-1.)>=0.?FMath::Abs(Target-Distance):
            FMath::Abs(Turn-Distance)+FMath::Abs(Turn-Target);
        return FMath::RoundToInt32(Travel*.01);
    }
    bool AtDoor() const {return Here!=INDEX_NONE && Wait>.85 && Open>.96 && Leaf[0].IsValid() && Leaf[1].IsValid();}
    void Step(double D,double Dwell,double Direction,bool Served,double Dt)
    {
        Outward=Direction>0.;Distance=D; Wait=FMath::Max(0.,Dwell);
        Here=Wait>0.?(FMath::Abs(D-Path->Station)<1.?0:FMath::Abs(D-Path->Hirsch)<1.?End():1):INDEX_NONE;
        Next=South && !Served?1:Direction>0.?End():0;
        // The display also works with the screen HUD hidden. Update only on a state change.
        const int State=Here!=INDEX_NONE?Here:Next+(Requested?6:3);
        if(State!=LastBoard){
            LastBoard=State;
            const bool AtStop=Here!=INDEX_NONE;
            const FString Caption=FString::Printf(TEXT("%d   %s%s"),Number(),
                !AtStop && Requested?TEXT("HALT  "):TEXT(""),Name(AtStop?Here:Next));
            for(auto& Weak:Boards)if(auto* Board=Weak.Get()){
                Board->SetText(FText::FromString(Caption));
                Board->SetTextRenderColor(!AtStop && Requested?FColor(255,185,61):FColor::White);
            }
        }
        const double Prior=Open;
        Open=FMath::FInterpConstantTo(Open,Wait>.8?1.:0.,Dt,1.7);
        if(Open!=Prior)for(int I=0;I<2;++I)if(auto* Panel=Leaf[I].Get()){
            const double Slide=FMath::SmoothStep(0.,1.,Open);
            Panel->SetActorRelativeLocation(V((I?60.:-60.)*Slide,0,0));
        }
    }
};
struct FTramLines
{
    TWeakObjectPtr<UWorld> Owner;
    TSharedPtr<FTramRun> Run[2];
};
inline FTramLines& TramLines(UWorld* W)
{
    static FTramLines Fleet;
    if(Fleet.Owner.Get()!=W){Fleet=FTramLines();Fleet.Owner=W;}
    return Fleet;
}
