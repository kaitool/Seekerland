// Local discovery mode. No replicated teleport, control or schedule changes.
namespace Tram
{
using SLBernStreet::FTramRun;
struct FJourney
{
    TWeakObjectPtr<ASLRunner> Rider;
    TWeakObjectPtr<ACameraActor> View;
    TWeakObjectPtr<AActor> Previous;
    TSharedPtr<FTramRun> Run;
    TWeakObjectPtr<ASLRunner> Waiting;
    int Queue=INDEX_NONE;
    FVector Return=FVector::ZeroVector;
    FRotator Facing=FRotator::ZeroRotator;
    bool Request=false,WasHidden=false;
    double Window=1.,Yaw=0.,Pitch=-5.,Retry=0.;
    FString Tip;
};
inline FJourney Trip;

void Leave(FJourney& J,APlayerController* PC,const FVector& Target)
{
    if(J.Run)J.Run->Requested=false;
    auto* P=J.Rider.Get();
    if(P){
        P->SetActorLocation(Target,false,nullptr,ETeleportType::TeleportPhysics);
        P->Tags.Remove(FName(TEXT("SL.TramPassenger")));
        P->Tags.Remove(FName(TEXT("SLMounted")));
        P->SetActorEnableCollision(true);
        P->SetActorHiddenInGame(J.WasHidden);
        P->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
        if(PC && PC->GetPawn()==P){
            P->EnableInput(PC);
            PC->SetControlRotation(J.Facing);
            PC->SetViewTarget(J.Previous.IsValid()?J.Previous.Get():static_cast<AActor*>(P));
        }
        auto& Fleet=SLLanes::Ride::Session(P->GetWorld());
        Fleet.PreviousFoot=Target-FVector::UpVector*P->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    }
    if(auto* View=J.View.Get())View->Destroy();
    J=FJourney();
}

// A clear doorway alone does not guarantee that the pavement behind it is free.
// Test the entire capsule path and predict traffic across the step.
bool Platform(UWorld* W,ASLRunner* P,const AActor* Car,double Side,FVector& Exit)
{
    auto& Fleet=SLLanes::Ride::Session(W);
    const auto* Shape=P->GetCapsuleComponent();
    const double Radius=Shape->GetScaledCapsuleRadius(),Half=Shape->GetScaledCapsuleHalfHeight();
    FCollisionQueryParams Q(NAME_None,false,P);Q.AddIgnoredActor(Car);
    const FTransform Frame=Car->GetActorTransform();
    const FVector Door=Frame.TransformPosition(FVector(63.5,Side*(137.+Radius),0.));
    for(double Offset:{240.,292.,364.,435.}){
        const FVector Test=Frame.TransformPosition(FVector(63.5,Side*Offset,0.));
        FVector Ground;
        if(!SLLanes::Ride::Floor(W,Test,Q,Ground,40.))continue;
        const FVector Point=Ground+FVector(0,0,Half+5.);
        if(W->OverlapBlockingTestByChannel(Point,FQuat::Identity,ECC_Pawn,Shape->GetCollisionShape(),Q))continue;
        FHitResult Hit;
        if(W->SweepSingleByChannel(Hit,Door+FVector(0,0,Half+46),Point,FQuat::Identity,
            ECC_Pawn,Shape->GetCollisionShape(),Q))continue;
        if(SLLanes::Ride::DoorCrossing(Fleet,Door,Ground,Radius,Half))continue;
        Exit=Point;return true;
    }
    return false;
}

bool Enter(FJourney& J,UWorld* W,ASLRunner* P,APlayerController* PC,const TSharedPtr<FTramRun>& Run,double Side)
{
    auto* Car=Run->Car.Get();
    if(!Car || !Run->AtDoor())return false;
    FVector Step;
    if(!Platform(W,P,Car,Side,Step)){P->ClientNotice(TEXT("Einstieg versperrt"));return false;}
    const auto* Capsule=P->GetCapsuleComponent();
    FCollisionQueryParams Q(NAME_None,false,P); Q.AddIgnoredActor(Car);
    FHitResult Hit;
    if(W->SweepSingleByChannel(Hit,P->GetActorLocation(),Step,FQuat::Identity,
        ECC_Pawn,Capsule->GetCollisionShape(),Q))return false;
    const double Half=Capsule->GetScaledCapsuleHalfHeight();
    const FVector Foot=P->GetActorLocation()-FVector::UpVector*Half;
    if(SLLanes::Ride::PedestrianCrossing(SLLanes::Ride::Session(W),Foot,Step-FVector::UpVector*Half,
        Capsule->GetScaledCapsuleRadius(),Half)){P->ClientNotice(TEXT("Bitte zuerst aussteigen lassen"));return false;}
    auto* Eye=W->SpawnActor<ACameraActor>();
    if(!Eye)return false;
    if(!Eye->AttachToActor(Car,FAttachmentTransformRules::KeepRelativeTransform)){Eye->Destroy();return false;}
    Eye->GetCameraComponent()->SetFieldOfView(91.f);
    Eye->SetActorRelativeLocation(FVector(-47,23*Side,185));
    Eye->SetActorRelativeRotation(FRotator(-5.,Side*86.,0.));
    J=FJourney();J.Rider=P;J.Run=Run;J.View=Eye;J.Previous=PC->GetViewTarget();
    J.Return=P->GetActorLocation();J.Facing=PC->GetControlRotation();
    J.WasHidden=P->IsHidden();J.Window=Side;J.Yaw=Side*86.;
    P->Tags.AddUnique(FName(TEXT("SLMounted")));
    P->Tags.AddUnique(FName(TEXT("SL.TramPassenger")));
    P->GetCharacterMovement()->StopMovementImmediately();
    P->GetCharacterMovement()->DisableMovement();
    P->DisableInput(PC);
    P->SetActorEnableCollision(false);
    P->SetActorHiddenInGame(true);
    PC->SetViewTarget(Eye);
    return true;
}

bool Update(ASLRunner* P,APlayerController* PC,UWorld* W)
{
    auto& J=Trip;
    auto& Fleet=SLLanes::Ride::Session(W);
    const bool Use=PC->WasInputKeyJustPressed(EKeys::T) || PC->WasInputKeyJustPressed(EKeys::Gamepad_Special_Left);
    if(J.Run && (J.Rider.Get()!=P || !J.View.IsValid() || !J.Run->Car.IsValid())){
        Leave(J,PC,J.Return);
        return true;
    }
    if(!J.Run){
        J.Tip.Reset();
        const int Previous=J.Waiting.Get()==P?J.Queue:INDEX_NONE;
        J.Queue=INDEX_NONE; J.Waiting.Reset();
        if(P->bMap || P->bPhone || P->Pocket.bOut || P->IsHidden() || P->bSeated || P->bInRiver || P->bIsCrouched || Fleet.Active!=INDEX_NONE ||
           !P->GetCharacterMovement()->IsMovingOnGround() || W->GetTimeSeconds()<Fleet.NextHit)return false;
        const FVector Here=P->GetActorLocation();
        for(auto& Run:SLBernStreet::TramLines(W).Run){
            if(!Run || !Run->Car.IsValid())continue;
            for(int Stop=0;Stop<=Run->End();++Stop){
                const double D=Run->Mark(Stop);
                const FVector Delta=Here-Run->Path->At(D);
                if(Delta.SizeSquared2D()>FMath::Square(3400.) || FMath::Abs(Delta.Z)>230.)continue;
                const FVector Along=(Run->Path->At(D-269.)-Run->Path->At(D+269.)).GetSafeNormal2D();
                const double Cross=FVector::DotProduct(Delta,FVector(-Along.Y,Along.X,0));
                if(FMath::Abs(Cross)>1500.)continue;
                const double ToDoor=FVector::DotProduct(Delta,Along)-63.5;
                const double ToEdge=Cross+265.;
                const int Away=FMath::RoundToInt(FMath::Sqrt(ToDoor*ToDoor+ToEdge*ToEdge)/100.);
                const int Ticket=Run->Number()*10+Stop;
                const bool Close=FMath::Abs(ToDoor)<185. && Cross > -465. && Cross < -202.;
                if(Run->Here==Stop && Run->AtDoor()){
                    const FString Hint=Close?FString(TEXT("T  Einsteigen")):FString::Printf(TEXT("Mittlere Tür  %d m"),Away);
                    J.Tip=FString::Printf(TEXT("%d   %s  ·  %s  ·  %d s"),Run->Number(),Run->Name(Run->Next),
                        *Hint,FMath::CeilToInt32(Run->Wait-.8));
                    if(Close && (Use || Previous==Ticket) && Enter(J,W,P,PC,Run,-1.))return true;
                }else{
                    const int Metres=Run->MetresTo(Stop);
                    // Leave the waiting zone, open the map, press T again or change pawns to cancel.
                    if(Close && ((Previous==Ticket)!=Use)){J.Queue=Ticket;J.Waiting=P;}
                    const FString Hint=Close?FString(J.Queue==Ticket?TEXT("T  Warten abbrechen"):TEXT("T  Bei Ankunft einsteigen")):
                        FMath::Abs(Cross)<202.?FString(TEXT("Gleise freihalten")):
                        FString::Printf(TEXT("Einstieg  %d m"),Away);
                    J.Tip=FString::Printf(TEXT("%d   %s  ·  %s  ·  Anfahrt %d m"),Run->Number(),Run->Name(Stop),*Hint,Metres);
                }
                return false;
            }
        }
        return false;
    }
    if(PC->WasInputKeyJustPressed(EKeys::H))P->bHideFieldHud=!P->bHideFieldHud;
    auto& Run=*J.Run;
    auto* Car=Run.Car.Get();
    const double Dt=FMath::Clamp(double(W->GetDeltaSeconds()),0.,.12);
    P->SetActorLocation(Car->GetActorLocation()+FVector(0,0,142),false,nullptr,ETeleportType::TeleportPhysics);
    SLLanes::Ride::Contact(Fleet,P,Dt,W->GetTimeSeconds());
    float DX=0,DY=0;PC->GetInputMouseDelta(DX,DY);
    J.Yaw=FRotator::NormalizeAxis(J.Yaw+DX*.17+PC->GetInputAnalogKeyState(EKeys::Gamepad_RightX)*115.*Dt);
    J.Pitch=FMath::Clamp(J.Pitch-DY*.15+PC->GetInputAnalogKeyState(EKeys::Gamepad_RightY)*80.*Dt,-55.,48.);
    if(PC->WasInputKeyJustPressed(EKeys::C) || PC->WasInputKeyJustPressed(EKeys::Gamepad_RightThumbstick)){
        J.Window*=-1.;J.Yaw=J.Window*86.;J.Pitch=-5.;
        J.View->SetActorRelativeLocation(FVector(-47,23*J.Window,185));
    }
    J.View->SetActorRelativeRotation(FRotator(J.Pitch,J.Yaw,0.));
    if(Use){
        J.Request=Run.AtDoor() || !J.Request;
        Run.Requested=J.Request;
        J.Retry=0.;
    }
    if(J.Request && Run.AtDoor() && W->GetTimeSeconds()>=J.Retry){
        FVector Landing;
        // The camera can face the opposite tracks. Only the platform-side doors open.
        if(Platform(W,P,Car,-1.,Landing)){
            J.Facing=(-Car->GetActorRightVector()).Rotation();
            P->SetActorRotation(FRotator(0.,J.Facing.Yaw,0.));
            const FString Stop(Run.Name(Run.Here));
            Leave(J,PC,Landing);
            P->ClientNotice(Stop);
            return true;
        }
        J.Retry=W->GetTimeSeconds()+.4;
        P->ClientNotice(TEXT("Ausstieg belegt · bitte warten"));
    }
    if(Run.AtDoor()){
        J.Tip=FString::Printf(TEXT("%d   %s  ·  T  Aussteigen  ·  weiter nach %s in %d s"),
            Run.Number(),Run.Name(Run.Here),Run.Name(Run.Next),FMath::CeilToInt32(Run.Wait));
    }else{
        const int M=FMath::RoundToInt(FMath::Abs(Run.Mark(Run.Next)-Run.Distance)/100.);
        J.Tip=FString::Printf(TEXT("%d   %s  ·  %d m  ·  T  %s  ·  C  Fenster"),Run.Number(),Run.Name(Run.Next),
            M,J.Request?TEXT("Halt abwählen"):TEXT("Haltewunsch"));
    }
    return true;
}
}
