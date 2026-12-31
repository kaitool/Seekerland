// Local exploration only. Round ownership, travel fees and capture rules remain authoritative.
struct FRecovery
{
    TWeakObjectPtr<ASLRunner> Victim;
    double Started=0.,NextProbe=0.,Grace=0.;
    bool Fade=false,Fatal=false,Posed=false;
};
static FRecovery IncidentState;

static void BeginRecovery(ASLRunner* Player,APlayerController* PC,double Now,bool Fatal)
{
    if(Fatal && Player->ActorHasTag(TEXT("SLBlastDeath")))return;
    IncidentState=FRecovery();IncidentState.Victim=Player;IncidentState.Started=Now;
    IncidentState.Fatal=Fatal;
    if(Fatal)Player->Tags.AddUnique(TEXT("SLBlastDeath"));
    Player->bSeated=false;
    Player->Tags.AddUnique(TEXT("SLKnockedOut"));
    Player->bMap=Player->bPhone=Player->bJoinAddress=false;
    Player->StopJumping();
    Player->GetCharacterMovement()->StopMovementImmediately();
    Player->GetCharacterMovement()->DisableMovement();
    Player->DisableInput(PC);
}

static void CounterHit(ASLRunner* Player,FVector Away,bool Knockout)
{
    if(!Player || Player->GetNetMode()!=NM_Standalone || !Player->IsLocallyControlled() ||
       Player->ActorHasTag(TEXT("SLKnockedOut")) || Player->ActorHasTag(TEXT("SLMounted")))return;
    auto* PC=Cast<APlayerController>(Player->GetController());
    auto* World=Player->GetWorld();
    if(!PC || !World)return;
    const double Now=World->GetTimeSeconds();
    if(IncidentState.Victim.Get()==Player && Now<IncidentState.Grace)return;
    if(!Knockout){
        Player->LaunchCharacter(Away.GetSafeNormal2D()*212.+FVector(0,0,55.),true,true);
        Player->ClientNotice(TEXT("Treffer   ·   N für Parade oder U + A/D ausweichen"));
        return;
    }
    BeginRecovery(Player,PC,Now,false);
}

// This entrance is closer to the Zahnklinik map pin than the main hospital.
// Match the actual exit walls and the short ramp, including the landing alternatives.
static bool AtHospitalExit(const FVector& Where)
{
    const FVector Local=Where-FVector(-192288,-12271,4448);
    if(FMath::Abs(Local.X)>1150. || FMath::Abs(Local.Y)>1150. || Local.Z< -30. || Local.Z>192.)return false;
    const FVector Axis=FVector(818,-369,0).GetSafeNormal();
    const double X=Local|Axis,D=Local|FVector(-Axis.Y,Axis.X,0);
    return (D>=-604. && D<=0. && X>=65. && X<=835.) ||
           (D>0. && D<=318. && X>=306. && X<=594.);
}

static bool RecoverAtHospital(ASLRunner* P,APlayerController* PC,UWorld* W)
{
    if(!P->ActorHasTag(TEXT("SLKnockedOut")))return false;
    const double Now=W->GetTimeSeconds(),Age=Now-IncidentState.Started;
    if(IncidentState.Victim.Get()==P && Age<1.37)return true;
    if(!IncidentState.Fade){
        IncidentState.Fade=true;
        if(PC->PlayerCameraManager)PC->PlayerCameraManager->StartCameraFade(0.f,1.f,.63f,FLinearColor::Black,false,true);
    }
    if(Age<2.22 || Now<IncidentState.NextProbe)return true;
    IncidentState.NextProbe=Now+.2;
    const FVector U=FVector(818,-369,0).GetSafeNormal(),Out(-U.Y,U.X,0.);
    const FRotator Facing=Out.Rotation();
    const auto* Cap=P->GetCapsuleComponent();
    const double Half=Cap->GetScaledCapsuleHalfHeight();
    const FCollisionQueryParams Query(NAME_None,false,P);
    bool Success=false;
    // Spread probes across the covered foyer, never drop through unloaded tiles.
    for(double X:{450.,344.,555.,233.,666.,140.,748.}){
        const FVector Point=FVector(-192288,-12271,4448)+U*X-Out*330.;
        if(!SLRegion::Focus(W,Point))break;
        FHitResult Hit;
        if(!W->LineTraceSingleByChannel(Hit,Point+FVector(0,0,54),Point-FVector(0,0,24),ECC_Pawn,Query) ||
           Hit.bStartPenetrating || Hit.ImpactNormal.Z<.96 || FMath::Abs(Hit.ImpactPoint.Z-4448)>4.)continue;
        const FVector Landing=Hit.ImpactPoint+FVector(0,0,Half+5.);
        if(W->OverlapBlockingTestByChannel(Landing,FQuat::Identity,ECC_Pawn,Cap->GetCollisionShape(),Query) ||
           Ride::PedestrianCrossing(Ride::Session(W),Hit.ImpactPoint,Hit.ImpactPoint,Cap->GetScaledCapsuleRadius(),Half))continue;
        if(P->TeleportTo(Landing,Facing)){Success=true;break;}
    }
    if(!Success && Age<5.)return true;
    if(IncidentState.Fatal){
        // An occupied doorway is possible. Give streaming additional time,
        // then ask UE to resolve a free capsule position at the lobby centre.
        if(!Success){
            if(Age<8.)return true;
            const FVector Lobby=FVector(-192288,-12271,4448)+U*450.-Out*176.+FVector(0,0,Half+5.);
            Success=SLRegion::Focus(W,Lobby) && P->TeleportTo(Lobby,Facing);
            if(!Success && Age<12.)return true;
        }
        P->Tags.Remove(TEXT("SLBlastDeath"));
        P->UnCrouch();
        UE_LOG(LogTemp,Display,TEXT("SL_BLAST_WAKE hospital=%d seconds=%.2f"),
            int(Success && AtHospitalExit(P->GetActorLocation())),Age);
    }
    P->Tags.Remove(TEXT("SLKnockedOut"));
    P->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
    P->EnableInput(PC);
    P->GetCharacterMovement()->StopMovementImmediately();
    PC->RotationInput=FRotator::ZeroRotator;
    if(Success)PC->SetControlRotation(Facing);
    else SLRegion::Focus(W,P->GetActorLocation());
    if(PC->PlayerCameraManager){
        PC->PlayerCameraManager->SetGameCameraCutThisFrame();
        PC->PlayerCameraManager->StartCameraFade(1.f,0.f,.82f,FLinearColor::Black,false,false);
    }
    IncidentState.Grace=Now+5.;
    Ride::Session(W).NextHit=Now+1.;
    P->ClientNotice(Success?TEXT("Inselspital    ·    Ausgang Freiburgstrasse"):TEXT("Ausgang blockiert   ·   vor Ort erholt"));
    return true;
}