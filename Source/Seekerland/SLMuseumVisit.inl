// Optional guide in free exploration. No account item, multiplayer state or cash change.
namespace Museum
{
struct FVisit
{
    TWeakObjectPtr<ASLRunner> Owner;
    int Card=INDEX_NONE;
    double Stamped=-100.;
};
inline FVisit Visit;
inline void Look(ASLRunner* P,APlayerController* PC,UWorld* W)
{
    if(Visit.Owner.Get()!=P){Visit=FVisit();Visit.Owner=P;}
    Visit.Card=INDEX_NONE;
    if(P->bMap || P->bPhone || P->bSeated || P->bInRiver || P->IsHidden() ||
       P->ActorHasTag(FName(TEXT("SLMounted"))))return;
    const FVector Q=P->GetActorLocation()-FVector(-142777,125377,4204);
    if(FMath::Abs(Q.X)>4100. || FMath::Abs(Q.Y)>4100. || FMath::Abs(Q.Z-92.)>92.)return;
    const double U=-.704715908*Q.X-.709489598*Q.Y;
    const double D=.709489598*Q.X-.704715908*Q.Y;
    if(U<25. || U>1650. || D> -100. || D< -1070.)return;
    // Measured at the front of each plinth. Keep the approach distinct from the counter.
    const FVector2D Stops[]={{382,-648},{740,-808},{1098,-561},{1594,-757}};
    for(int I=0;I<4;++I){
        const FVector2D Delta=FVector2D(U,D)-Stops[I];
        if(Delta.SizeSquared()>FMath::Square(158.) || (I<3 && Delta.Y<0.))continue;
        Visit.Card=I;
        if(I==3 && W->GetTimeSeconds()-Visit.Stamped>4. && PC->WasInputKeyJustPressed(EKeys::E))
            Visit.Stamped=W->GetTimeSeconds();
        break;
    }
}
}