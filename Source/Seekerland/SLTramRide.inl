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
    bool WaitingAtStop=false;
    FVector Return=FVector::ZeroVector;
    FRotator Facing=FRotator::ZeroRotator;
    bool Request=false,WasHidden=false,Sitting=false,BoardingBlocked=false;
    bool ArmProbe=true,Attached=false;
    FTransform MeshHome=FTransform::Identity;
    double SeatAlpha=0.,SeatEnd=0.;
    bool Rising=false;
    int Coach=3;
    bool Walking=false;
    double Aisle=0.,Lateral=0.,SeatX=0.,Paces=0.,Bob=0.;
    int ExitStop=INDEX_NONE,PlannedStop=INDEX_NONE;
    double UseAfter=0.;
    double Window=1.,Yaw=0.,Pitch=-5.,Retry=0.;
    // Keep manual input immediate. Ease only the automatic change of view
    // left over from sitting, getting up or choosing the opposite window.
    double LensYaw=0.,LensPitch=-5.,LensSide=1.;
    double ShiftYaw=0.,ShiftPitch=0.,ShiftSide=0.,ShiftTime=1.;
    void Reframe(){
        ShiftYaw=FRotator::NormalizeAxis(LensYaw-Yaw);
        ShiftPitch=LensPitch-Pitch;
        ShiftSide=LensSide-Window;
        ShiftTime=0.;
    }
    FString Tip;
    FVector Marker=FVector::ZeroVector;
    double NextProbe=0.,Sway=0.,PitchLag=0.;
    bool HasMarker=false;
    TWeakObjectPtr<ASLRunner> LandingPawn;
    double BufferedUntil=-1.;
};
inline FJourney Trip;

// Some local screens bypass Update entirely. A cancelled reservation must
// release the door even when the runner is no longer available to poll T.
void CancelWaiting(UWorld* W)
{
    if(Trip.Run)return;
    if(Trip.BoardingBlocked)
        for(const auto& Line:SLBernStreet::TramLines(W).Run)if(Line)Line->BoardingBlocked=false;
    Trip=FJourney();
}

// Probe the landing once, using the same shoulder and pivot as the follow
// camera. A frontal view through the door would put the boom inside the car.
// Prefer facing out; turn along the platform only to gain room for the lens.
static FRotator PlatformLook(ASLRunner* P,const FVector& Landing,const FRotator& Out)
{
    const auto* Arm=P->Arm.Get();
    FRotator Best(-11.,Out.Yaw,0.);
    if(P->bCloseView || Arm->TargetArmLength<105.f)return Best;
    const FVector Pivot=Landing+Arm->TargetOffset;
    const FCollisionQueryParams Query(NAME_None,false,P);
    const auto Probe=FCollisionShape::MakeSphere(Arm->ProbeSize+4.f);
    double Score=-1.;
    for(double Angle:{0.,-38.,38.,-58.,58.,-74.,74.}){
        const FRotator Look(-11.,Out.Yaw+Angle,0.);
        const FVector Path=Look.RotateVector(Arm->SocketOffset-FVector(Arm->TargetArmLength,0,0));
        FHitResult Hit;
        const bool Blocked=P->GetWorld()->SweepSingleByChannel(Hit,Pivot,Pivot+Path,
            FQuat::Identity,Arm->ProbeChannel,Probe,Query);
        const double Free=Blocked?double(Hit.Distance):Path.Size();
        const double Value=FMath::Min(Free,245.)-.42*FMath::Abs(Angle);
        if(Value>Score){Score=Value;Best=Look;}
        if(!Blocked || Free>=245.)break;
    }
    return Best.GetNormalized();
}

void Leave(FJourney& J,APlayerController* PC,const FVector& Target)
{
    if(J.Run){J.Run->Requested=false;J.Run->ExitBlocked=false;}
    auto* P=J.Rider.Get();
    if(P){
        if(J.Attached){
            P->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
            P->SetActorRotation(FRotator(0.,P->GetActorRotation().Yaw,0.));
        }
        if(auto* Mesh=P->GetMesh())Mesh->SetRelativeTransform(J.MeshHome);
        P->SetActorLocation(Target,false,nullptr,ETeleportType::TeleportPhysics);
        P->Tags.Remove(FName(TEXT("SL.TramPassenger")));
        P->Tags.Remove(FName(TEXT("SLMounted")));
        P->SetActorEnableCollision(true);
        P->Arm->bDoCollisionTest=J.ArmProbe;
        P->SetCabinHidden(J.WasHidden);
        P->StopJumping();
        P->ConsumeMovementInputVector();
        P->GetCharacterMovement()->StopMovementImmediately();
        P->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
        P->GetCharacterMovement()->bJustTeleported=true;
        P->GetCharacterMovement()->bForceNextFloorCheck=true;
        P->UpdateRiver(.95f);
        if(PC && PC->GetPawn()==P){
            P->EnableInput(PC);
            PC->RotationInput=FRotator::ZeroRotator;
            PC->SetControlRotation(J.Facing);
            if(auto* Arm=Cast<USLFollowArm>(P->Arm.Get()))Arm->SnapAfterRide();
#if UE_BUILD_DEVELOPMENT
            // Measure the restored lens in the door car's frame, before switching the view target.
            if(J.Run && J.Run->Car.IsValid() && J.View.IsValid()){
                const auto& Frame=J.Run->Car->GetActorTransform();
                const FVector Lens=P->View->GetComponentLocation();
                const double Side=J.Run->Side();
                UE_LOG(LogTemp,Display,TEXT("SL_EXIT_CAMERA line=%d stop=%d seated=%d pawn_side_cm=%.1f lens_side_cm=%.1f boom_cm=%.1f"),
                    J.Run->Number(),J.Run->Here,int32(J.Sitting),
                    Side*Frame.InverseTransformPosition(Target).Y,Side*Frame.InverseTransformPosition(Lens).Y,
                    FVector::Dist(Lens,Target+P->Arm->TargetOffset));
            }
#endif
            if(PC->PlayerCameraManager)PC->PlayerCameraManager->SetGameCameraCutThisFrame();
            PC->SetViewTarget(J.Previous.IsValid()?J.Previous.Get():static_cast<AActor*>(P));
        }
        auto& Fleet=SLLanes::Ride::Session(P->GetWorld());
        Fleet.PreviousFoot=P->GetActorLocation()-FVector::UpVector*P->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    }
    if(auto* View=J.View.Get())View->Destroy();
    J=FJourney();
}

// A clear doorway alone does not guarantee that the pavement behind it is free.
// Test the entire capsule path and predict traffic across the step.
bool Platform(UWorld* W,ASLRunner* P,const FTramRun& Run,FVector& Exit,bool Boarding=false,
              bool* WalkerBlocked=nullptr)
{
    const auto* Car=Run.Car.Get();
    if(!Car)return false;
    const double Side=Run.Side();
    auto& Fleet=SLLanes::Ride::Session(W);
    const auto* Shape=P->GetCapsuleComponent();
    const double Radius=Shape->GetScaledCapsuleRadius(),Half=Shape->GetScaledCapsuleHalfHeight();
    FCollisionQueryParams Q(NAME_None,false,P);Q.AddIgnoredActor(Car);
    const FTransform Frame=Car->GetActorTransform();
    const FVector Door=Frame.TransformPosition(FVector(63.5,Side*(155.+Radius),Run.Train?44.:0.));
    const FVector Here=P->GetActorLocation();
    const FVector Foot=Here-FVector::UpVector*Half;
    // A walker at the threshold blocks every route. A path check alone
    // permits moving away from an initial overlap, even on a long step out.
    if(SLLanes::Ride::PedestrianCrossing(Fleet,Door,Door,Radius,Half)){
        if(WalkerBlocked)*WalkerBlocked=true;
        return false;
    }
    auto BlockedPath=[&](const FVector& From,const FVector& To){
        // Only repeat the pedestrian part of the traffic probe for verbose logs.
        if(WalkerBlocked && !*WalkerBlocked && UE_LOG_ACTIVE(LogTemp,Verbose))
            *WalkerBlocked=SLLanes::Ride::PedestrianCrossing(Fleet,From,To,Radius,Half);
        return false;
    };
    auto TryStep=[&](const FVector& Test){
        FVector Ground;
        if(!SLLanes::Ride::Floor(W,Test,Q,Ground,40.))return false;
        const FVector Point=Ground+FVector(0,0,Half+5.);
        if(W->OverlapBlockingTestByChannel(Point,FQuat::Identity,ECC_Pawn,Shape->GetCollisionShape(),Q))return false;
        FHitResult Hit;
        if(W->SweepSingleByChannel(Hit,Door+FVector(0,0,Half+46),Point,FQuat::Identity,
            ECC_Pawn,Shape->GetCollisionShape(),Q))return false;
        if(Boarding){
            // Predict moving traffic in the direction of travel, towards the door.
            if(SLLanes::Ride::DoorCrossing(Fleet,Ground,Door,Radius,Half))return BlockedPath(Ground,Door);
            // The first valid landing may be on the far side of a bench.
            // Check the entire approach for each candidate before accepting it.
            if(W->SweepSingleByChannel(Hit,Here,Point,FQuat::Identity,ECC_Pawn,Shape->GetCollisionShape(),Q)){
                if(Hit.bStartPenetrating || !P->GetCharacterMovement()->IsWalkable(Hit))return false;
                const FVector Lift(0,0,10.);
                if(W->SweepSingleByChannel(Hit,Here+Lift,Point+Lift,FQuat::Identity,
                    ECC_Pawn,Shape->GetCollisionShape(),Q))return false;
            }
            if(SLLanes::Ride::DoorCrossing(Fleet,Foot,Ground,Radius,Half,Car))return BlockedPath(Foot,Ground);
        }else if(SLLanes::Ride::DoorCrossing(Fleet,Door,Ground,Radius,Half))return false;
        Exit=Point;return true;
    };
    // Someone already at the door need not step back into a waiting crowd.
    // Never use this narrow spot as an exit onto the platform.
    if(Boarding && FVector::DistSquared2D(Here,Door)<=FMath::Square(60.) && TryStep(Door))return true;
    auto TryLanding=[&](double Shift,double Offset){
        return TryStep(Frame.TransformPosition(FVector(63.5+Shift,Side*Offset,Run.Train?44.:0.)));
    };
    if(Run.Bus){
        for(double Shift:FTramRun::BusShifts)for(double Offset:FTramRun::BusOffsets)
            if(TryLanding(Shift,Offset))return true;
    }else{
        for(double Shift:{0.,-76.,76.})for(double Offset:{240.,292.,364.,435.})
            if(TryLanding(Shift,Offset))return true;
    }
    return false;
}

bool Enter(FJourney& J,UWorld* W,ASLRunner* P,APlayerController* PC,const TSharedPtr<FTramRun>& Run,
           bool& WalkerBlocked)
{
    auto* Car=Run->Car.Get();
    if(!Car || !Run->AtDoor())return false;
    FVector Step;
    J.BoardingBlocked=!Platform(W,P,*Run,Step,true,&WalkerBlocked);
    if(J.BoardingBlocked)return false;
    const double Side=Run->Side();
    auto* Eye=W->SpawnActor<ACameraActor>();
    if(!Eye)return false;
    if(!Eye->AttachToActor(Car,FAttachmentTransformRules::KeepRelativeTransform)){Eye->Destroy();return false;}
    Eye->GetCameraComponent()->PostProcessSettings=P->View->PostProcessSettings;
    Eye->GetCameraComponent()->SetFieldOfView(91.f);
    J=FJourney();J.Rider=P;J.Run=Run;J.View=Eye;J.Previous=PC->GetViewTarget();
    J.Aisle=Run->Bus?-32.:-47.;J.Lateral=Side*(Run->Bus?16.:23.);
    Eye->GetRootComponent()->SetRelativeLocationAndRotation(FVector(J.Aisle,J.Lateral,185),FRotator(-5.,Side*86.,0.));
    J.Return=P->GetActorLocation();J.Facing=PC->GetControlRotation();
    J.MeshHome=P->GetMesh()->GetRelativeTransform();
    J.WasHidden=P->IsHidden();J.Window=Side;J.Yaw=Side*86.;
    J.LensYaw=J.Yaw;J.LensSide=Side;
    // The passenger uses the cabin camera. Skip the unused follow arm sweep
    // from inside the moving carriage until the controller returns to walking.
    J.ArmProbe=P->Arm->bDoCollisionTest;
    P->Arm->bDoCollisionTest=false;
    P->Tags.AddUnique(FName(TEXT("SLMounted")));
    P->Tags.AddUnique(FName(TEXT("SL.TramPassenger")));
    J.UseAfter=W->GetTimeSeconds()+.32;
    P->BeginCabinRide();
    P->GetCharacterMovement()->StopMovementImmediately();
    P->GetCharacterMovement()->DisableMovement();
    P->DisableInput(PC);
    P->SetActorEnableCollision(false);
    // The service timer can advance after the pawn tick. The seated mesh
    // and camera must inherit the same parent motion on that very frame.
    J.Attached=!P->GetAttachParentActor() && P->AttachToActor(Car,FAttachmentTransformRules::KeepWorldTransform);
    if(J.Attached)P->GetRootComponent()->SetRelativeLocationAndRotation(FVector(J.Aisle,J.Lateral,142),FRotator::ZeroRotator);
    PC->SetViewTarget(Eye);
    // Replace the previous "hier warten" notice even on a fast retry.
    P->ClientNotice(FString::Printf(TEXT("%d   %s  ·  Eingestiegen"),Run->Number(),Run->Name(Run->Here)));
    UE_LOG(LogTemp,Display,TEXT("SL_BOARD entered line=%d stop=%d"),Run->Number(),Run->Here);
    return true;
}

#include "SLAisle.inl"

bool Update(ASLRunner* P,APlayerController* PC,UWorld* W)
{
    auto& J=Trip;
    auto& Fleet=SLLanes::Ride::Session(W);
    bool Use=PC->WasInputKeyJustPressed(EKeys::T) || PC->WasInputKeyJustPressed(EKeys::Gamepad_Special_Left);
    if(Use){
        const FVector At=P->GetActorLocation();
        UE_LOG(LogTemp,Display,TEXT("SL_BOARD input mode=Explore x=%.1f y=%.1f z=%.1f map=%d phone=%d pocket=%d ground=%d crouched=%d aboard=%d driving=%d"),
            At.X,At.Y,At.Z,int(P->bMap),int(P->bPhone),int(P->Pocket.bOut),
            int(P->GetCharacterMovement()->IsMovingOnGround()),int(P->bIsCrouched),int(J.Run.IsValid()),int(Fleet.Active!=INDEX_NONE));
    }
    if(J.Run && (J.Rider.Get()!=P || !J.View.IsValid() || !J.Run->Car.IsValid())){
        if(J.Rider.Get()==P)SLRegion::Focus(W,J.Return);
        Leave(J,PC,J.Return);
        return true;
    }
    if(!J.Run){
        // Renew the hold only for a still valid, obstructed queue. Releasing
        // T's reservation, leaving the platform or opening the map releases it.
        const auto& Lines=SLBernStreet::TramLines(W);
        for(const auto& Line:Lines.Run)if(Line)Line->BoardingBlocked=false;
        J.Tip.Reset(); J.HasMarker=false;
        const int Previous=J.Waiting.Get()==P?J.Queue:INDEX_NONE;
        J.Queue=INDEX_NONE; J.Waiting.Reset();
        const double Clock=W->GetTimeSeconds();
        const bool Pending=J.LandingPawn.Get()==P && Clock<=J.BufferedUntil;
        if(P->bMap || P->bPhone || P->Pocket.bOut || P->IsHidden() || Fleet.Active!=INDEX_NONE ||
           P->ActorHasTag(TEXT("SLKnockedOut")) || P->bSeated || P->bInRiver || P->bIsCrouched || Clock<Fleet.NextHit){
            J.LandingPawn.Reset(); J.BufferedUntil=-1.;
            if(Use && Fleet.Active==INDEX_NONE)
                P->ClientNotice(P->bMap?TEXT("Zum Einsteigen Karte schliessen"):
                    P->bPhone?TEXT("Zum Einsteigen Handy schliessen"):TEXT("Zum Einsteigen auf dem Perron stehen"));
            return false;
        }
        // A curb can put CharacterMovement into Falling for a frame. Recheck
        // the platform and the door on landing, never board in mid-air.
        if(!P->GetCharacterMovement()->IsMovingOnGround()){
            if(P->GetCharacterMovement()->IsFalling() && P->GetVelocity().Z<=0.){
                // T toggles a request. Two presses before touching down
                // must cancel just as they do on the platform.
                if(Use && (Pending || Previous!=INDEX_NONE)){
                    J.LandingPawn.Reset(); J.BufferedUntil=-1.;
                    if(Previous!=INDEX_NONE)P->ClientNotice(TEXT("Vormerkung aufgehoben"));
                    return false;
                }
                if(Use){J.LandingPawn=P;J.BufferedUntil=Clock+.30;}
                if(Previous!=INDEX_NONE){
                    if(J.BufferedUntil<0.)J.BufferedUntil=Clock+.30;
                    if(Clock<=J.BufferedUntil){J.Queue=Previous;J.Waiting=P;}
                }
            }else {J.LandingPawn.Reset();J.BufferedUntil=-1.;}
            return false;
        }
        Use=(Use!=Pending);
        J.LandingPawn.Reset(); J.BufferedUntil=-1.;

        // Score every stop. Platform side, actual door centre and proximity
        // take precedence over array order at Bahnhof and Hirschengraben.
        const FVector Here=P->GetActorLocation();
        const double HullEdge=124.+P->GetCapsuleComponent()->GetScaledCapsuleRadius()-2.;
        TSharedPtr<FTramRun> Choice;
        double Best=1.e12,Range=0.,Edge=0.;
        int StopId=INDEX_NONE;
        bool Close=false;
        for(const auto& Line:Lines.Run){
            if(!Line || !Line->Path || !Line->Car.IsValid())continue;
            for(int Stop=0;Stop<Line->Platforms.Num();++Stop){
                const auto& Frame=Line->Platforms[Stop];
                const FVector Delta=Here-Frame.Base;
                if(Delta.SizeSquared2D()>FMath::Square(3400.) || FMath::Abs(Delta.Z)>230.)continue;
                const double Across=Delta|Frame.Out;
                if(FMath::Abs(Across)>1500.)continue;
                const FVector& Pad=Frame.Pad;
                const double Distance=FVector::Dist2D(Here,Pad);
                const int Ticket=Line->Number()*10+Stop;
                const bool Eligible=Across>=HullEdge && Across<=565. && Distance<=415.;
                const double Rank=Distance+(Eligible?0.:Across<HullEdge?8000.:4000.)-
                    (Eligible && Previous==Ticket?600.:0.);
                if(Rank>=Best)continue;
                Best=Rank; Choice=Line; StopId=Stop; Range=Distance; Edge=Across;
                Close=Eligible; J.Marker=Pad+FVector(0,0,115.);
            }
        }
        // Replace the three-second "hier warten" notice as soon as walking
        // away discards a ticket. An explicit T already gives a direction.
        if(!Close && Previous!=INDEX_NONE && !Use)
            P->ClientNotice(TEXT("Einstiegsbereich verlassen  ·  Vormerkung aufgehoben"));
        if(!Choice){
            if(Use){
                P->ClientNotice(TEXT("Zum Halt   ·   M > ÖV   ·   6 Wander   7 Sulgenau"));
                UE_LOG(LogTemp,Display,TEXT("SL_BOARD outside stop_area=0"));
            }
            return false;
        }
        const int Ticket=Choice->Number()*10+StopId;
        const bool Queued=Previous==Ticket;
        const bool Open=Choice->Here==StopId && Choice->AtDoor();
        const int Metres=FMath::CeilToInt32(Range*.01);
        J.HasMarker=!Close;
        if(!Close){
            const TCHAR* Hint=Edge<0.?TEXT("Zum gegenüberliegenden Perron"):
                              Edge<HullEdge?TEXT("Gleis freihalten"):TEXT("Zur markierten Tür");
            J.Tip=FString::Printf(TEXT("%d   %s  ·  %s  ·  %d m"),Choice->Number(),Choice->Name(StopId),Hint,Metres);
            if(Use){
                P->ClientNotice(J.Tip);
                UE_LOG(LogTemp,Display,TEXT("SL_BOARD approach line=%d stop=%d metres=%d side_cm=%.0f"),
                    Choice->Number(),StopId,Metres,Edge);
            }
            return false;
        }
        // The ticket identifies a platform, not a particular visit. Once the
        // vehicle has served it, never carry a blocked entry into another lap.
        // A new T press during closing may still reserve the next visit.
        const bool Serving=Choice->Here==StopId && Choice->Wait>.85;
        if(Queued && J.WaitingAtStop && !Serving){
            Use=false;
            P->ClientNotice(TEXT("Einstieg verpasst  ·  T für die nächste Fahrt"));
            UE_LOG(LogTemp,Display,TEXT("SL_BOARD queue=0 line=%d stop=%d reason=missed"),Choice->Number(),StopId);
        }else if(Queued!=Use){
            J.Queue=Ticket; J.Waiting=P;
        }
        J.WaitingAtStop=J.Queue==Ticket && Serving;
        if(!Queued || J.Queue!=Ticket){J.NextProbe=0.;J.BoardingBlocked=false;}
        if(Open && J.Queue==Ticket){
            // A pedestrian walking past the door must not consume a T press.
            if(W->GetTimeSeconds()>=J.NextProbe){
                bool WalkerBlocked=false;
                if(Enter(J,W,P,PC,Choice,WalkerBlocked))return true;
                J.NextProbe=W->GetTimeSeconds()+.22;
                UE_LOG(LogTemp,Verbose,TEXT("SL_BOARD blocked line=%d stop=%d reason=%s"),Choice->Number(),StopId,
                    !J.BoardingBlocked?TEXT("camera"):WalkerBlocked?TEXT("npc"):TEXT("platform-or-traffic"));
            }
            Choice->BoardingBlocked=J.BoardingBlocked;
            J.HasMarker=true;
            J.Tip=FString::Printf(TEXT("%d   %s  ·  T  Abbrechen"),Choice->Number(),
                J.BoardingBlocked?TEXT("Durchgang belegt  ·  Einstieg vorgemerkt"):TEXT("Einstieg wird erneut versucht"));
        }else if(Open){
            J.Tip=FString::Printf(TEXT("%d   %s  ·  T  Einsteigen  ·  %d s"),Choice->Number(),
                Choice->Name(Choice->Next),FMath::CeilToInt32(Choice->Wait-.85));
        }else if(Choice->Here==StopId){
            const TCHAR* Phase=Serving?TEXT("Tür öffnet"):TEXT("Tür schliesst");
            const TCHAR* Action=J.Queue==Ticket?TEXT("Vorgemerkt · T  Abbrechen"):
                Serving?TEXT("T  Einsteigen"):TEXT("T  Nächste Fahrt");
            J.Tip=FString::Printf(TEXT("%d   %s  ·  %s  ·  %s"),Choice->Number(),Choice->Name(StopId),Phase,Action);
        }else if(Edge<190. && Choice->Here!=StopId){
            // At this distance an approaching driver has to brake for the player.
            J.Tip=FString::Printf(TEXT("%d   1 m zurücktreten   ·   %s"),Choice->Number(),
                J.Queue==Ticket?TEXT("Vorgemerkt · T  Abbrechen"):TEXT("T  Bei Ankunft einsteigen"));
            J.HasMarker=true;
        }else{
            J.Tip=FString::Printf(TEXT("%d   %s  ·  %s  ·  %d m"),Choice->Number(),Choice->Name(StopId),
                J.Queue==Ticket?TEXT("Vorgemerkt · T  Abbrechen"):TEXT("T  Bei Ankunft einsteigen"),Choice->MetresTo(StopId));
        }
        if(Use){
            P->ClientNotice(J.Queue!=Ticket?TEXT("Vormerkung aufgehoben"):
                Edge<190. && Choice->Here!=StopId?TEXT("Einstieg vorgemerkt · 1 m zurücktreten"):TEXT("Einstieg vorgemerkt · hier warten"));
            UE_LOG(LogTemp,Display,TEXT("SL_BOARD queue=%d line=%d stop=%d"),int(J.Queue==Ticket),Choice->Number(),StopId);
        }
        return false;
    }
    if(PC->WasInputKeyJustPressed(EKeys::H))P->bHideFieldHud=!P->bHideFieldHud;
    auto& Run=*J.Run;
    auto* Car=Run.Car.Get();
    // One first-person view throughout the ride. Keep the retargeted child
    // (including its groom) hidden even if it finishes loading mid-journey.
    // Leave() restores the pre-boarding visibility before the camera handoff.
    P->SetCabinHidden(true);
    const double Dt=FMath::Clamp(double(W->GetDeltaSeconds()),0.,.12);
    if(!WalkCabin(J,PC,P,Dt)){
        SLRegion::Focus(W,J.Return);
        Leave(J,PC,J.Return);
        return true;
    }
    const auto* Unit=Run.Coach(J.Coach);
    const FTransform Cabin=CabinFrame(J);
    const FTransform Relative=Cabin.GetRelativeTransform(Unit->GetActorTransform());
    auto* Pose=Cast<USLStrokeMesh>(P->GetMesh());
    auto* Node=Pose?Pose->GetSingleNodeInstance():nullptr;
    const double Now=W->GetTimeSeconds();
    auto PlaySeat=[&](int32 Slot,bool Loop){
        auto* Clip=P->CabinSeatClip(Slot);
        if(!Node || !Clip)return false;
        const float Length=Clip->GetPlayLength();
        const float Rate=Loop?1.f:FMath::Clamp(Length/.84f,.85f,2.5f);
        Pose->TravelPose=0; Pose->Blend=0.;
        Node->SetAnimationAsset(Clip,Loop,Rate);
        Node->SetRootMotionMode(ERootMotionMode::IgnoreRootMotion);
        Node->SetPosition(0.f,false);Node->SetPlaying(true);
        J.SeatEnd=Loop?0.:Now+Length/Rate;
        return true;
    };
    auto Stand=[&](){
        if(!J.Rising){J.Yaw=J.Window*86.;J.Pitch=-5.;J.Reframe();}
        J.Rising=J.Sitting=J.Walking=false; J.SeatEnd=0.;
        P->GetMesh()->SetRelativeTransform(J.MeshHome);
    };
    if(J.SeatEnd>0. && Now>=J.SeatEnd){
        if(J.Rising || !PlaySeat(11,true))Stand();
    }
    if(J.SeatEnd==0. && (PC->WasInputKeyJustPressed(EKeys::E) ||
       PC->WasInputKeyJustPressed(EKeys::Gamepad_FaceButton_Bottom))){
        if(J.Sitting){
            J.Rising=PlaySeat(61,false);
            if(J.Rising){J.Yaw=J.Window*86.;J.Pitch=-5.;J.Reframe();}
            else Stand();
        }else{
            J.SeatX=FreeSeat(J);
            // The cabin is first person even while the avatar streams in.
            // The seated eye and E to rise also work without a loaded clip.
            if(Node && P->CabinSeatClip(11) && !PlaySeat(60,false))PlaySeat(11,true);
            J.Sitting=true;
            // Sit at the currently selected window, also after a manual turn.
            J.Yaw=J.Window*86.;J.Pitch=-5.;
            J.Reframe();
        }
    }
    J.SeatAlpha=FMath::FInterpConstantTo(J.SeatAlpha,J.Sitting && !J.Rising?1.:0.,Dt,1.20);
    const double IntoRow=FMath::SmoothStep(0.,.72,J.SeatAlpha);
    const double IntoSeat=FMath::SmoothStep(.55,1.,J.SeatAlpha);
    const FVector Body(FMath::Lerp(CabinX(J),J.SeatX,IntoRow),
                       FMath::Lerp(J.Lateral,81.*SeatSide(J),IntoSeat),142.);
    if(J.Attached)P->GetRootComponent()->SetRelativeLocationAndRotation(Relative.TransformPosition(Body),Relative.GetRotation());
    else P->SetActorLocationAndRotation(Cabin.TransformPosition(Body),Cabin.GetRotation(),false,nullptr,ETeleportType::TeleportPhysics);
    if(J.Sitting && Pose){
        const FVector Hip=Pose->GetSocketTransform(FName(TEXT("pelvis")),RTS_Component).GetLocation();
        FVector Anchor(J.SeatX,81.*SeatSide(J),101.);
        if(J.SeatEnd>0.){
            Anchor.Z=FMath::Clamp(Hip.Z+41.,101.,147.);
            Anchor.Y-=SeatSide(J)*FMath::SmoothStep(101.,144.,Anchor.Z)*46.;
        }
        const FVector Local=P->GetActorTransform().InverseTransformPosition(Cabin.TransformPosition(Anchor));
        const FQuat Rotation=P->GetActorQuat().Inverse()*Cabin.GetRotation()*FRotator(0,-90,0).Quaternion();
        Pose->SetRelativeLocationAndRotation(Local-Rotation.RotateVector(Hip),Rotation);
    }
    SLLanes::Ride::Contact(Fleet,P,Dt,W->GetTimeSeconds());
    const bool Jump=(PC->WasInputKeyJustPressed(EKeys::Enter) &&
                     (PC->IsInputKeyDown(EKeys::LeftShift) || PC->IsInputKeyDown(EKeys::RightShift))) ||
                    (PC->WasInputKeyJustPressed(EKeys::Gamepad_LeftThumbstick) &&
                     PC->IsInputKeyDown(EKeys::Gamepad_RightShoulder));
    if(Jump && Now>=J.UseAfter){
        if(JumpCabin(J,PC,P,W))return true;
        P->ClientNotice(Run.Here!=INDEX_NONE?TEXT("T   Am Halt aussteigen"):TEXT("Absprung blockiert · Hier ist kein Platz"));
    }
    float DX=0,DY=0;PC->GetInputMouseDelta(DX,DY);
    J.Yaw=FRotator::NormalizeAxis(J.Yaw+DX*.17+PC->GetInputAnalogKeyState(EKeys::Gamepad_RightX)*115.*Dt);
    J.Pitch=FMath::Clamp(J.Pitch-DY*.15+PC->GetInputAnalogKeyState(EKeys::Gamepad_RightY)*80.*Dt,-55.,48.);
    if(PC->WasInputKeyJustPressed(EKeys::C) || PC->WasInputKeyJustPressed(EKeys::Gamepad_RightThumbstick)){
        J.Window*=-1.;J.Yaw=J.Window*86.;J.Pitch=-5.;J.Reframe();
    }
    J.ShiftTime=FMath::Min(1.,J.ShiftTime+Dt*1.10);
    const double Remaining=1.-FMath::SmoothStep(0.,1.,J.ShiftTime);
    J.LensYaw=FRotator::NormalizeAxis(J.Yaw+J.ShiftYaw*Remaining);
    J.LensPitch=FMath::Clamp(J.Pitch+J.ShiftPitch*Remaining,-55.,48.);
    J.LensSide=J.Window+J.ShiftSide*Remaining;
    // Use the vehicle timer, not render frames that can repeat the same transform.
    const double Spring=1.-.52*J.SeatAlpha;
    J.PitchLag=FMath::FInterpTo(J.PitchLag,-Run.Accel*.003*Spring,Dt,5.);
    J.Sway=FMath::FInterpTo(J.Sway,-Run.Accel*.009*Spring,Dt,6.);
    // Line up with the selected row before crossing the poles. The eye
    // stays above the 154 cm seat backs and below the 200 cm straps.
    const double EyeOffset=Run.Bus?(J.SeatX==-184.?0.:J.SeatX<0.?12.:4.):J.SeatX<-120.?2.:6.;
    const FVector SeatedEye(J.SeatX+EyeOffset,74.*SeatSide(J),168.);
    const FVector Seat(FMath::Lerp(CabinX(J),SeatedEye.X,IntoRow)+J.Sway,
                       FMath::Lerp(J.Lateral,SeatedEye.Y,IntoSeat),
                       FMath::Lerp(185.+J.Bob*1.35*FMath::Sin(J.Paces),SeatedEye.Z,IntoSeat));
    J.View->GetRootComponent()->SetRelativeLocationAndRotation(Relative.TransformPosition(Seat),
        Relative.GetRotation()*FRotator(J.LensPitch+J.PitchLag,J.LensYaw,0.).Quaternion());
    // Bind a request to one actual stop. The first frames of an opening
    // door still belong to this stop, even though AtDoor() is false.
    const bool Here=Run.Here!=INDEX_NONE && Run.Wait>.85;
    const int Target=Here?Run.Here:Run.Next;
    // Select a later stop using the numbers from the atlas. Arm the actual
    // door request on the final leg only. Never carry it onto a return trip.
    static const FKey Keys[]={EKeys::One,EKeys::Two,EKeys::Three,EKeys::Four,
                              EKeys::Five,EKeys::Six,EKeys::Seven};
    int Pick=INDEX_NONE;
    if(!Use)for(int K=0;K<=Run.End();++K){
        if(PC->WasInputKeyJustPressed(Keys[Run.StopKey(K)-1])){Pick=K;break;}
    }
    if(Pick!=INDEX_NONE){
        if(!Run.Upcoming(Pick) && J.ExitStop!=Pick){
            P->ClientNotice(TEXT("Ziel liegt nicht in Fahrtrichtung"));
        }else{
            const bool Clear=J.PlannedStop==Pick || J.ExitStop==Pick;
            J.Request=Run.Requested=Run.ExitBlocked=false;
            J.ExitStop=INDEX_NONE; J.Retry=0.;
            J.PlannedStop=Clear?INDEX_NONE:Pick;
            P->ClientNotice(Clear?FString(TEXT("Fahrtziel gelöscht")):
                FString::Printf(TEXT("Ausstieg in %s vorgemerkt"),Run.Name(Pick)));
            UE_LOG(LogTemp,Display,TEXT("SL_BOARD destination line=%d stop=%d"),Run.Number(),J.PlannedStop);
        }
    }
    if(J.PlannedStop!=INDEX_NONE){
        if(Use && Now>=J.UseAfter){
            Use=false;
            J.PlannedStop=INDEX_NONE;
            P->ClientNotice(TEXT("Fahrtziel gelöscht"));
        }else if(J.PlannedStop==Target){
            J.ExitStop=Target; J.PlannedStop=INDEX_NONE;
            J.Request=Run.Requested=true; J.Retry=0.;
        }else if(!Run.Upcoming(J.PlannedStop)){
            J.PlannedStop=INDEX_NONE;
            P->ClientNotice(TEXT("Ziel verpasst  ·  Bitte neu wählen"));
        }
    }
    if(J.Request && J.ExitStop!=Target){
        UE_LOG(LogTemp,Display,TEXT("SL_BOARD exit_missed line=%d stop=%d"),Run.Number(),J.ExitStop);
        J.Request=Run.Requested=Run.ExitBlocked=false;
        J.ExitStop=INDEX_NONE;
        P->ClientNotice(TEXT("Ausstieg blockiert  ·  T für den nächsten Halt"));
    }else if(Use && Now>=J.UseAfter){
        // A press cancelling a blocked stop cannot select the next stop in
        // the same frame. A request can also be cancelled while doors open.
        J.Request=!J.Request;
        J.ExitStop=J.Request?Target:INDEX_NONE;
        Run.Requested=J.Request; Run.ExitBlocked=false;
        J.Retry=0.; J.UseAfter=Now+.28;
    }
    if(J.Request && Run.AtDoor() && J.ExitStop==Run.Here && Now>=J.Retry){
        FVector Landing;
        // The camera can face the opposite tracks. Only the platform-side doors open.
        if(Platform(W,P,Run,Landing)){
            J.Facing=(Car->GetActorRightVector()*Run.Side()).Rotation();
            P->SetActorRotation(FRotator(0.,J.Facing.Yaw,0.));
            J.Facing=PlatformLook(P,Landing,J.Facing);
            const FString Stop(Run.Name(Run.Here));
            UE_LOG(LogTemp,Display,TEXT("SL_BOARD exited line=%d stop=%d"),Run.Number(),Run.Here);
            Leave(J,PC,Landing);
            P->ClientNotice(Stop);
            return true;
        }
        J.Retry=Now+.22;
        Run.ExitBlocked=true;
    }
    if(J.PlannedStop!=INDEX_NONE){
        J.Tip=FString::Printf(TEXT("%d   %s   ·   Ziel %s   ·   T  Abbrechen"),Run.Number(),
            Run.Name(Target),Run.Name(J.PlannedStop));
    }else if(Run.ExitBlocked && J.Request){
        J.Tip=FString::Printf(TEXT("%d   %s  ·  Ausstieg belegt  ·  T  Abbrechen"),Run.Number(),Run.Name(Run.Here));
    }else if(Here && !Run.AtDoor()){
        J.Tip=FString::Printf(TEXT("%d   %s  ·  Tür öffnet  ·  %s"),Run.Number(),Run.Name(Run.Here),
            J.Request?TEXT("Ausstieg vorgemerkt  ·  T  Abbrechen"):TEXT("T  Aussteigen"));
    }else if(Run.Here!=INDEX_NONE && !Here){
        J.Tip=FString::Printf(TEXT("%d   Tür schliesst  ·  %s  ·  T  %s"),Run.Number(),Run.Name(Run.Next),
            J.Request?TEXT("Halt abwählen"):TEXT("Haltewunsch"));
    }else if(Run.AtDoor()){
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
