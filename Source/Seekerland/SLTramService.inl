// Station distances come from the actual rail path, including the sloped Hasler section.
// The visible doors, stop display and boarding gate all use this single clock.
inline FNorthLine ThroughLine()
{
    FNorthLine North,South(true),Link(nullptr),Path(nullptr);
    ConnectTracks(Link);
    for(int I=0;I<North.Points.Num() && North.Dist[I]<=North.Hirsch+.01;++I)Path.Push(North.Points[I]);
    Path.Station=North.Station;
    Path.City=Path.Dist.Last();
    for(int I=1;I<Link.Points.Num();++I)Path.Push(Link.Points[I]);
    Path.Park=Path.Dist.Last();
    for(int I=3;I<South.Points.Num();++I)Path.Push(South.Points[I]);
    Path.Middle=Path.Park+(South.Middle-South.Station);
    Path.Hirsch=Path.Park+(South.Hirsch-South.Station);
    return Path;
}
// The 9 uses the other pair of rails. Use the same mitres as the street mesh.
inline FNorthLine ParallelLine()
{
    FNorthLine North,Path(nullptr);
    const auto& R=SLRegion::FGrid::TramRoute;
    for(int I=0;I<North.Points.Num();++I){
        const V B=I<2?(North.Points[1]-North.Points[0]).GetSafeNormal2D():(R[I-1]-R[I-2]).GetSafeNormal2D();
        const V A=I<=2?B:(R[I-2]-R[I-3]).GetSafeNormal2D();
        Path.Push(North.Points[I]-V(-A.Y-B.Y,A.X+B.X,0)*(400./(1.+V::DotProduct(A,B))));
    }
    Path.Station=Path.Dist[1];Path.Hirsch=Path.Dist[16];
    return Path;
}
// Short fictional station shuttle between the two ends of track 5.
// The centreline uses the same normal offsets as Platforms/ThroughPerrons.
inline FNorthLine StationShuttle()
{
    FNorthLine Path(nullptr);
    const V East=V(964,-268,0).GetSafeNormal2D(),South(-East.Y,East.X,0);
    auto Point=[&](double X,double Y){Path.Push(V(-115764,-21138,4036)+East*X+South*Y);};
    for(double X:{-5000.,0.})Point(X,FBuilder::RailY(3,X)+457.);
    Path.Station=Path.Dist.Last()+2200.;
    const auto& Rows=SLRegion::ThroughRows;
    constexpr double Width[]={286,286,290,290,300,300,310,310,320,320,329};
    for(int J=0;J<=10;++J){
        const double Slope=J?(Rows[J+1][4]-Rows[J-1][4])/(Rows[J+1][0]-Rows[J-1][0]):0.;
        Point(Rows[J][0],Rows[J][4]+Width[J]+(J?173.:171.)*FMath::Sqrt(1.+Slope*Slope));
        if(J==8)Path.Hirsch=Path.Dist.Last()-290.;
    }
    return Path;
}
struct FTramRun
{
    // Track distances and rates are in centimetres and seconds.
    inline static constexpr double CruiseDelta=6./.036;
    static double ApproachSpeed(double Limit,double Free,double Decel,double Dt){
        // Reserve this entire movement step before computing the remaining
        // braking distance. Still clamp actual motion if an obstacle appears.
        const double Step=Decel*Dt;
        return FMath::Min(Limit+CruiseDelta,FMath::Sqrt(2.*Decel*Free+Step*Step)-Step);
    }
    static double TravelTime(double Length,double Previous){
        // Network scenery follows a shared SmoothStep clock. Its peak rate
        // is 1.5 times average. Preserve the dwell duration on both ends.
        return 1.5*Length/(1.5*Length/Previous+CruiseDelta);
    }
    // On line 19 the tram's outer candidates land in the bench and shelter.
    // Map arrivals and the physical step share these six clear apron positions.
    inline static constexpr double BusShifts[]={0.,-76.,76.};
    inline static constexpr double BusOffsets[]={240.,292.};
    TWeakObjectPtr<AActor> Car,Leaf[2],Coaches[7];
    AActor* Coach(int Index) const {
        return Index==3?Car.Get():Index>=0 && Index<7?Coaches[Index].Get():nullptr;
    }
    TWeakObjectPtr<UTextRenderComponent> Boards[2];
    int LastBoard=INDEX_NONE;
    bool Requested=false,Outward=true;
    bool ExitBlocked=false,BoardingBlocked=false;
    double ExtraDwell=0.;
    // Entry and exit share one allowance per stop, even after cancellation.
    double TickDwell(double Left,double Dt){
        if((BoardingBlocked || (ExitBlocked && Requested)) && AtDoor() && Left<=1.35 && ExtraDwell<3.){
            const double Hold=FMath::Min(Dt,3.-ExtraDwell);
            ExtraDwell+=Hold; Dt-=Hold;
        }
        return FMath::Max(0.,Left-Dt);
    }
    const FNorthLine* Path=nullptr;
    double Distance=0.,Wait=0.,Open=0.;
    double Accel=0.,LastSpeed=0.,SampleTime=0.,SampleD=0.;
    int Here=INDEX_NONE,Next=0;
    bool South=false,Bus=false,Train=false;
    double Side() const {return South || Bus?-1.:1.;}
    int Number() const {return Train?5:Bus?19:South?3:9;}
    int End() const {return South?4:1;}
    int StopKey(int Index) const {return Index+(Bus?6:1);}
    bool Upcoming(int Index) const {
        return Index>=0 && Index<=End() && (Outward?Index>=Next:Index<=Next);
    }
    double Mark(int Index) const {
        if(Index==0)return Path->Station;
        if(Index==End())return Path->Hirsch;
        return Index==1?Path->City:Index==2?Path->Park:Path->Middle;
    }
    // The atlas, street markings and boarding prompt all refer to the
    // same door. Only the surveyed stop positions are fixed per service.
    struct FPlatform { V Base,Along,Out,Pad; };
    TArray<FPlatform,TInlineAllocator<5>> Platforms;
    void PreparePlatforms(){
        Platforms.Reset();
        const double Axle=Bus?334.:269.;
        for(int Stop=0;Stop<=End();++Stop){
            const double D=Mark(Stop);
            const V Base=Path->At(D)+V(0,0,Train?44.:0.);
            const V Along=(Path->At(D-Axle)-Path->At(D+Axle)).GetSafeNormal2D();
            const V Out=V(-Along.Y,Along.X,0.)*Side();
            Platforms.Add(FPlatform{Base,Along,Out,Base+Along*63.5+Out*265.});
        }
    }
    int NextStop(double D,double Direction) const {
        const int StepIndex=Direction>0.?1:-1;
        for(int I=Direction>0.?0:End();I>=0 && I<=End();I+=StepIndex)
            if((Mark(I)-D)*StepIndex>.001)return I;
        return Direction>0.?End():0;
    }
    const TCHAR* Name(int Index) const {
        if(Train)return Index==0?TEXT("Welle · Gleis 5"):TEXT("Halle · Gleis 5");
        if(Bus)return Index==0?TEXT("Wander"):TEXT("Sulgenau");
        if(Index<=1)return Index==0?TEXT("Bahnhof"):TEXT("Hirschengraben");
        return Index==2?TEXT("Kocherpark"):Index==3?TEXT("Hasler"):TEXT("Eigerplatz");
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
        // The car's forward axis points towards decreasing track distance.
        if(Dt<=0. || Dt>.15 || FMath::Abs(D-Distance)>180.){
            SampleTime=Accel=LastSpeed=0.; SampleD=D;
        }else if((SampleTime+=Dt)>=.10){
            const double Speed=(SampleD-D)/SampleTime;
            Accel=FMath::Clamp((Speed-LastSpeed)/SampleTime,-215.,215.);
            LastSpeed=Speed; SampleD=D; SampleTime=0.;
        }
        Outward=Direction>0.;Distance=D; Wait=FMath::Max(0.,Dwell);
        Here=INDEX_NONE;
        if(Wait>0.)for(int I=0;I<=End();++I)if(FMath::Abs(D-Mark(I))<.5){Here=I;break;}
        Next=NextStop(D,Direction);
        if(Here==INDEX_NONE){ExtraDwell=0.;ExitBlocked=BoardingBlocked=false;}
        // The display also works with the screen HUD hidden. Update only on a state change.
        const int State=Here!=INDEX_NONE?Here:Next+(Requested?12:6);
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
    TSharedPtr<FTramRun> Run[4];
};
inline FTramLines& TramLines(UWorld* W)
{
    static FTramLines Fleet;
    if(Fleet.Owner.Get()!=W){Fleet=FTramLines();Fleet.Owner=W;}
    return Fleet;
}
