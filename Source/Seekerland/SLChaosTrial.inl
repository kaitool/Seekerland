// Opt-in development test. A temporary, level deck above the map gives each
// chassis identical grip and room. Normal riding and takeover remain covered
// separately by SLDriveTrial. No physical verdict comes from a seeded speed.
static void ChaosTrial(UWorld* World)
{
    using namespace SLLanes::Ride;
    enum class EPhase { Spawn, Settle, Launch, Stop, Reverse, Approach, Measure, Lever, Done };
    struct FCheck
    {
        TWeakObjectPtr<UWorld> Owner;
        TWeakObjectPtr<AActor> Deck,Shell;
        TWeakObjectPtr<ASLChaosCar> Car;
        EPhase Stage=EPhase::Spawn;
        FSLCarTune Tune{};
        int32 Model=0,Pass=0,MaxGear=0,Contacts=0;
        int32 PassIndex=0;
        FVector BrakePoint=FVector::ZeroVector;
        double StartSpeed=0.,Dry=0.,Yaw=0.;
        bool RearSlide=false;
        double Since=0.,Peak=0.,PeakRPM=0.,Steering=0.,Spring=0.,StopStart=0.;
    };
    static FCheck Check;
    if(Check.Owner.Get()!=World){Check=FCheck{};Check.Owner=World;}
    if(Check.Stage==EPhase::Done)return;
    const double Now=World->GetTimeSeconds(),Age=Now-Check.Since;
    static const TCHAR* Types[]={
        TEXT("/Game/VehicleVarietyPack/Meshes/SM_Hatchback.SM_Hatchback"),
        TEXT("/Game/VehicleVarietyPack/Meshes/SM_SUV.SM_SUV"),
        TEXT("/Game/VehicleVarietyPack/Meshes/SM_Pickup.SM_Pickup"),
        TEXT("/Game/VehicleVarietyPack/Meshes/SM_SportsCar.SM_SportsCar")
    };
    auto Next=[&](EPhase Phase){Check.Stage=Phase;Check.Since=Now;};
    auto Finish=[&](bool OK,const TCHAR* Reason){
        UE_LOG(LogTemp,Display,TEXT("SL_CHASSIS model=%d result=%s reason=%s contacts=%d peak_kmh=%.1f rpm=%.0f gear=%d spring_cm=%.2f steering=%.2f"),
            Check.Model,OK?TEXT("PASS"):TEXT("FAIL"),Reason,Check.Contacts,Check.Peak*.036,Check.PeakRPM,
            Check.MaxGear,Check.Spring,Check.Steering);
        const int32 Passed=Check.Pass+int(OK),Index=Check.Model+1;
        if(Check.Car.IsValid())Check.Car->Park();
        if(Check.Shell.IsValid())Check.Shell->Destroy();
        if(Check.Deck.IsValid())Check.Deck->Destroy();
        Check=FCheck{};Check.Owner=World;Check.Model=Index;Check.Pass=Passed;
        if(Index==UE_ARRAY_COUNT(Types)){
            UE_LOG(LogTemp,Display,TEXT("SL_CHASSIS done passed=%d/4"),Passed);
            Next(EPhase::Done);
        }
    };
    const FVector Start(-85000.,-64000.,28000.);
    if(Check.Stage==EPhase::Spawn){
        auto* Model=SLFab::Load<UStaticMesh>(Types[Check.Model]);
        if(!Model){Finish(false,TEXT("asset"));return;}
        auto* Platform=World->SpawnActor<AActor>();
        auto* Shell=World->SpawnActor<AActor>();
        Check.Deck=Platform;Check.Shell=Shell;
        if(!Platform || !Shell){Finish(false,TEXT("spawn"));return;}
        auto* Box=NewObject<UBoxComponent>(Platform);
        Platform->AddInstanceComponent(Box);Platform->SetRootComponent(Box);
        Box->SetCollisionProfileName(TEXT("BlockAll"));
        Box->InitBoxExtent(FVector(25000.,12000.,40.));
        Box->SetWorldLocation(Start+FVector(12000.,0.,-40.));
        Box->RegisterComponent();
        auto* Skin=NewObject<UStaticMeshComponent>(Shell);
        Shell->AddInstanceComponent(Skin);Shell->SetRootComponent(Skin);
        Skin->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Skin->SetStaticMesh(Model);
        Skin->SetWorldLocation(Start-FVector(0,0,Model->GetBoundingBox().Min.Z));
        Skin->RegisterComponent();
        FVehicle V;
        TuneRide(V,Model->GetName());
        Check.Tune=CarTune(V);
        auto* Car=World->SpawnActor<ASLChaosCar>();
        Check.Car=Car;
        if(!Car || !Car->Start(Skin,Check.Tune,FVector::ZeroVector)){Finish(false,TEXT("chassis"));return;}
        Next(EPhase::Settle);
        return;
    }
    auto* Car=Check.Car.Get();
    FTransform Pose;
    if(!Car || !Car->ReadPose(Pose) || Pose.ContainsNaN() || Car->RecoveryCount()>0 ||
        FMath::Abs(Pose.GetLocation().Z-Start.Z)>110.){Finish(false,TEXT("body"));return;}
    const double Speed=Car->ForwardSpeed;
    Check.Contacts=FMath::Max(Check.Contacts,Car->Grounded);
    Check.Spring=FMath::Max(Check.Spring,Car->Travel);
    switch(Check.Stage){
    case EPhase::Settle:
        Car->Control(Check.Tune,0.,0.,1.,true,false,false);
        if(Age>.7 && Car->Grounded==4)Next(EPhase::Launch);
        else if(Age>3.)Finish(false,TEXT("contact"));
        break;
    case EPhase::Launch:
        Car->Control(Check.Tune,1.,Age>.76 && Age<1.08?.3:0.,1.,false,false,false);
        Check.Peak=FMath::Max(Check.Peak,Speed);
        Check.PeakRPM=FMath::Max(Check.PeakRPM,Car->RPM);
        Check.MaxGear=FMath::Max(Check.MaxGear,Car->Gear);
        Check.Steering=FMath::Max(Check.Steering,FMath::Abs(Car->Steering));
        if(Age>5.){
            if(Check.Peak<750. || Check.PeakRPM<1400. || Check.MaxGear<1 || Check.Steering<.02 ||
               Check.Spring<.01 || Check.Peak>Check.Tune.Limit+160.){Finish(false,TEXT("launch"));return;}
            Check.StopStart=Pose.GetLocation().X;
            Next(EPhase::Stop);
        }
        break;
    case EPhase::Stop:
        Car->Control(Check.Tune,0.,0.,.8,true,false,false);
        if(Car->Velocity.Size()<14. && Car->Grounded>=3){
            UE_LOG(LogTemp,Display,TEXT("SL_CHASSIS wet_brake_m=%.2f"),(Pose.GetLocation().X-Check.StopStart)*.01);
            Next(EPhase::Reverse);
        }else if(Age>6.)Finish(false,TEXT("brake"));
        break;
    case EPhase::Reverse:
        Car->Control(Check.Tune,-1.,0.,1.,false,false,true);
        if(Car->Gear<0 && Speed<-50. && Car->Grounded>=3){
            Check.Tune.Limit=50./.036;
            Next(EPhase::Approach);
        }else if(Age>3.)Finish(false,TEXT("reverse"));
        break;
    case EPhase::Approach:
        // Reach the test speed on engine power for each pass. Holding it
        // briefly eliminates kick-down and the reversal at the start.
        Car->Control(Check.Tune,1.,0.,1.,false,false,false);
        if(Age>4.5 && Speed*.036>=48. && Car->Grounded==4){
            Check.BrakePoint=Pose.GetLocation();
            Check.StartSpeed=Speed;
            Check.Yaw=Pose.Rotator().Yaw;
            Next(Check.PassIndex<2?EPhase::Measure:EPhase::Lever);
        }else if(Age>8.)Finish(false,TEXT("cruise"));
        break;
    case EPhase::Measure:
        Car->Control(Check.Tune,0.,0.,Check.PassIndex==0?1.:.76,true,false,false);
        if(Car->Velocity.Size()<14. && Car->Grounded>=3){
            const double Distance=FVector::Dist2D(Check.BrakePoint,Pose.GetLocation())*.01;
            UE_LOG(LogTemp,Display,TEXT("SL_GRIP model=%d wet=%d from_kmh=%.2f stop_m=%.2f"),
                Check.Model,Check.PassIndex,Check.StartSpeed*.036,Distance);
            if(Check.PassIndex==0)Check.Dry=Distance;
            else if(Distance<Check.Dry*.98){Finish(false,TEXT("wet_shorter"));return;}
            ++Check.PassIndex;
            Next(EPhase::Approach);
        }else if(Age>5.)Finish(false,TEXT("stop-distance"));
        break;
    case EPhase::Lever:{
        const bool Held=Age>.18 && Age<.68;
        Car->Control(Check.Tune,0.,Age<.55?.7:Age<.89?-.35:0.,1.,Age>1.,Held,false);
        Check.RearSlide|=Held && Car->Slip>.04;
        if(Age>1.25){
            const double Change=FMath::Abs(FRotator::NormalizeAxis(Pose.Rotator().Yaw-Check.Yaw));
            UE_LOG(LogTemp,Display,TEXT("SL_HANDBRAKE model=%d turn_deg=%.2f slide=%d contacts=%d"),
                Check.Model,Change,int(Check.RearSlide),Car->Grounded);
            const bool Stable=Check.RearSlide && Change>2. && Change<145. && Car->Grounded>=3 && Pose.GetRotation().GetUpVector().Z>.85;
            Finish(Stable,Stable?TEXT("ok"):TEXT("handbrake"));
        }
        break;
    }
    default:break;
    }
}
