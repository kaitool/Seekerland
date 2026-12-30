#include "SLRoadTrial.inl"
// Explicit standalone Development trial. Only the setup moves the pawn to
// the test site. Entry, steering, braking and exit use the normal input path.
static void DriveTrial(ASLRunner* P,APlayerController* PC,UWorld* World)
{
    using namespace SLLanes::Ride;
    if(FParse::Param(FCommandLine::Get(),TEXT("SLRoadTrial"))){RoadTrial(P,PC,World);return;}
    enum class EStage { Select, Approach, Reach, Start, Drive, Brake, Exit, Result, Done };
    struct FTrial {
        TWeakObjectPtr<ASLRunner> Owner;
        EStage Stage=EStage::Select;
        int Case=0,Index=INDEX_NONE,Attempts=0,Passed=0,Image=0;
        double Since=0.,Peak=0.;
        FVector Origin=FVector::ZeroVector;
        bool Steering=false,Ground=false,Rotated=false;
        double MaxRPM=0.,Spring=0.;
        int32 MaxGear=0;
    };
    static FTrial Test;
    if(Test.Owner.Get()!=P){Test=FTrial{};Test.Owner=P;}
    if(Test.Stage==EStage::Done)return;
    auto& S=Session(World);
    const double Now=World->GetTimeSeconds(),Age=Now-Test.Since;
    auto Change=[&](EStage Stage){Test.Stage=Stage;Test.Since=Now;};
    auto Key=[&](FKey Button,bool Down){
        PC->InputKey(FInputKeyEventArgs::CreateSimulated(Button,Down?IE_Pressed:IE_Released,Down?1.f:0.f));
    };
    auto Photo=[&](const TCHAR* Label){
        if(FScreenshotRequest::IsScreenshotRequested())return;
        const FString Name=FString::Printf(TEXT("Fahrt-%02d-%d-%s.png"),++Test.Image,Test.Case,Label);
        FScreenshotRequest::RequestScreenshot(FPaths::Combine(FPaths::ScreenShotDir(),Name),false,false,false,FIntRect(),true);
    };
    auto Result=[&](const TCHAR* Reason,bool Good){
        UE_LOG(LogTemp,Display,TEXT("SL_DRIVE_TRIAL case=%d result=%s reason=%s peak_kmh=%.2f"),
            Test.Case,Good?TEXT("PASS"):TEXT("FAIL"),Reason,Test.Peak);
        Test.Passed+=int(Good);
        if(++Test.Case==4 || S.Active!=INDEX_NONE){
            UE_LOG(LogTemp,Display,TEXT("SL_DRIVE_TRIAL done passed=%d/4"),Test.Passed);
            Change(EStage::Done);
        }else{
            Test.Attempts=0;Test.Peak=0.;Test.Index=INDEX_NONE;
            Test.Ground=Test.Rotated=false;Test.MaxGear=0;Test.MaxRPM=Test.Spring=0.;
            Change(EStage::Select);
        }
    };
    const bool Bike=Test.Case%2==0,Moving=Test.Case<2;
    // Ride the moving Cityvelo with W alone. Keep the rack case for the
    // optional quicker launch and the single-press moving dismount.
    const bool Sprint=Bike && !Moving;
    switch(Test.Stage){
    case EStage::Select:{
        if(Age<.35)return;
        if(++Test.Attempts>8){Result(TEXT("approach"),false);return;}
        auto Matches=[&](const FVehicle& V){
            return V.Object.IsValid() && V.Bike==Bike && V.Occupied==Moving && (Moving || V.Kerbside);
        };
        TArray<int> Choices;
        for(int I=0;I<S.Vehicles.Num();++I)if(Matches(S.Vehicles[I]))Choices.Add(I);
        if(Choices.IsEmpty()){Result(TEXT("missing"),false);return;}
        Test.Index=Choices[(Test.Attempts-1)%Choices.Num()];
        const auto& V=S.Vehicles[Test.Index];
        const FVector Point=V.Object->GetActorLocation();
        if(!SLRegion::Focus(World,Point))return;
        const auto* Cap=P->GetCapsuleComponent();
        const FCollisionQueryParams Q(NAME_None,false,P);
        const double Gap=V.Half.Y+(V.Bike && !Moving?134.:78.);
        for(double Side:{1.,-1.}){
            const FVector Target=V.Object->GetActorTransform().TransformPosition(FVector(Moving?42.:0.,Side*Gap,0));
            FVector FloorPoint;
            if(!Floor(World,Target,Q,FloorPoint,42.))continue;
            const FVector Land=FloorPoint+FVector(0,0,Cap->GetScaledCapsuleHalfHeight()+3.);
            if(World->OverlapBlockingTestByChannel(Land,FQuat::Identity,ECC_Pawn,Cap->GetCollisionShape(),Q))continue;
            const FRotator Face(0,V.Object->GetActorRotation().Yaw,0);
            if(!P->TeleportTo(Land,Face))continue;
            P->GetCharacterMovement()->StopMovementImmediately();
            PC->SetControlRotation(FRotator(-13.,Face.Yaw,0));
            Change(EStage::Approach);
            UE_LOG(LogTemp,Display,TEXT("SL_DRIVE_TRIAL case=%d target=%d model=%s position=%s"),
                Test.Case,Test.Index,V.ModelName,*Land.ToString());
            break;
        }
        break;
    }
    case EStage::Approach:
        if(S.Vehicles.IsValidIndex(S.Nearby) && S.Vehicles[S.Nearby].Bike==Bike &&
            S.Vehicles[S.Nearby].Occupied==Moving && (Moving || S.Vehicles[S.Nearby].Kerbside)){
            Test.Index=S.Nearby;
            Key(EKeys::Enter,true);
            Change(EStage::Reach);
        }else if(Age>1.2)Change(EStage::Select);
        break;
    case EStage::Reach:
        Key(EKeys::Enter,false);Change(EStage::Start);break;
    case EStage::Start:
        if(Age<.37)return;
        if(S.Active==INDEX_NONE){Change(EStage::Select);return;}
        Test.Origin=P->GetActorLocation();
        Photo(Moving?TEXT("Uebernahme"):TEXT("Einstieg"));
        Key(EKeys::W,true);if(Sprint)Key(EKeys::LeftShift,true);
        Test.Steering=false;
        Change(EStage::Drive);break;
    case EStage::Drive:{
        Test.Peak=FMath::Max(Test.Peak,FMath::Abs(S.Speed)*.036);
        if(!Bike && S.Chaos.IsValid()){
            auto& Sim=*S.Chaos.Get();
            Test.MaxRPM=FMath::Max(Test.MaxRPM,Sim.RPM);
            Test.MaxGear=FMath::Max(Test.MaxGear,Sim.Gear);
            Test.Ground|=Sim.Grounded>=3;
            Test.Rotated|=FMath::Abs(Sim.Steering)>.01;
            Test.Spring=FMath::Max(Test.Spring,Sim.Travel);
        }
        const bool Steer=Age>1.12 && Age<1.25;
        if(Test.Steering!=Steer){Key(EKeys::A,Steer);Test.Steering=Steer;}
        if(Age<(Moving?5.8:3.4))return;
        Key(EKeys::W,false);if(Sprint)Key(EKeys::LeftShift,false);
        Photo(TEXT("Fahrt"));
        if(Bike && !Moving){
            Key(EKeys::Enter,true);Change(EStage::Exit);break;
        }
        Key(Bike?EKeys::S:EKeys::SpaceBar,true);
        Change(EStage::Brake);break;
    }
    case EStage::Brake:
        if(FMath::Abs(S.Speed)>1. && Age<6.)return;
        Key(Bike?EKeys::S:EKeys::SpaceBar,false);Key(EKeys::Enter,true);Change(EStage::Exit);break;
    case EStage::Exit:
        Key(EKeys::Enter,false);Change(EStage::Result);break;
    case EStage::Result:{
        if(Age<.52 || (Bike && !Moving && S.Active!=INDEX_NONE && Age<4.))return;
        Photo(TEXT("Ausstieg"));
        const bool Off=S.Active==INDEX_NONE && P->GetActorEnableCollision();
        const bool Drove=Test.Peak>3. && FVector::Dist2D(Test.Origin,P->GetActorLocation())>125.;
        const bool Limit=!Bike || Test.Peak<=33.001;
        const bool FullPace=!Bike || !Moving || Test.Peak>=32.85;
        const bool Released=S.Vehicles.IsValidIndex(Test.Index) && !S.Vehicles[Test.Index].Occupied &&
            !World->GetTimerManager().IsTimerActive(S.Vehicles[Test.Index].LaneTimer);
        const bool Physical=Bike || (Test.Ground && Test.Rotated && Test.MaxRPM>1100. &&
            Test.Spring>.01 && Test.MaxGear>0 && !S.Chaos.IsValid());
        if(!Bike)UE_LOG(LogTemp,Display,TEXT("SL_CHAOS_TRIAL case=%d ground=%d steering=%d rpm=%.0f gear=%d spring=%.2f"),
            Test.Case,int(Test.Ground),int(Test.Rotated),Test.MaxRPM,Test.MaxGear,Test.Spring);
        Result(!Physical?TEXT("chaos"):!Off?TEXT("exit"):!Drove?TEXT("distance"):!Limit?TEXT("speed"):
            !FullPace?TEXT("W-only-pace"):!Released?TEXT("driver"):TEXT("ok"),
            Off && Drove && Limit && FullPace && Released && Physical);
        break;
    }
    default:break;
    }
}
