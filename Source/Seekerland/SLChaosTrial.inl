// Opt-in development test. A temporary, level deck above the map gives each
// chassis identical grip and room. Normal riding and takeover remain covered
// separately by SLDriveTrial. No physical verdict comes from a seeded speed.
static void ChaosTrial(UWorld* World)
{
    using namespace SLLanes::Ride;
    enum class EPhase { Spawn, Settle, Launch, Stop, Reverse, Done };
    struct FCheck
    {
        TWeakObjectPtr<UWorld> Owner;
        TWeakObjectPtr<AActor> Deck,Shell;
        TWeakObjectPtr<ASLChaosCar> Car;
        EPhase Stage=EPhase::Spawn;
        FSLCarTune Tune{};
        int32 Model=0,Pass=0,MaxGear=0,Contacts=0;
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
        Box->InitBoxExtent(FVector(19000.,5500.,40.));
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
        if(Car->Gear<0 && Speed<-50. && Car->Grounded>=3)Finish(true,TEXT("ok"));
        else if(Age>3.)Finish(false,TEXT("reverse"));
        break;
    default:break;
    }
}
