// Included inside SLLanes::Ride. Speed is cm/s, acceleration cm/s².
inline constexpr double BikeSpeedCap=33./.036;

void TuneRide(FVehicle& Car,const FString& MeshName)
{
    auto Set=[&](double Kmh,double Power,double Brake,double Lock,double Lateral){
        Car.TopSpeed=Kmh/.036;
        Car.Accel=Power;
        Car.Decel=Brake;
        Car.SteerLock=Lock;
        Car.LateralGrip=Lateral;
    };
    if(Car.Bike){
        if(FCString::Strcmp(Car.ModelName,TEXT("Kuriervelo"))==0)Set(33.,321.,615.,43.,401.);
        else Set(33.,347.,650.,45.,413.);
    }else if(MeshName==TEXT("SM_SportsCar"))Set(84.,615.,1010.,39.,886.);
    else if(MeshName==TEXT("SM_Pickup"))Set(66.,349.,742.,37.,660.);
    else if(MeshName==TEXT("SM_SUV"))Set(72.,399.,817.,38.,701.);
    else Set(75.,453.,875.,41.,774.); // Hatchback
}

// Short steering corrections leave the pace alone. Holding a bend lets the
// rider keep pedalling while the bike settles into a smaller turning circle.
double BikeBendSpeed(double Steer)
{
    return FMath::Lerp(BikeSpeedCap,452.,FMath::SmoothStep(.28,1.,FMath::Abs(Steer)));
}

// Exact critically damped step for lean and angular velocity. A quick
// left-right change takes time to move the rider across the tyre line.
double BalanceBike(double Current,double Target,double& Velocity,double Dt)
{
    constexpr double Frequency=18.;
    const double Error=Current-Target;
    const double Change=Velocity+Frequency*Error;
    const double Relax=FMath::Exp(-Frequency*Dt);
    Velocity=(Velocity-Frequency*Change*Dt)*Relax;
    return FMath::Clamp(Target+(Error+Change*Dt)*Relax,-23.,23.);
}

double RoadGravity(const AActor* Vehicle)
{
    // Forward.Z is sin(pitch) on the grade measured by SurfacePose.
    return 981.*FMath::Clamp(Vehicle->GetActorForwardVector().Z,-.30,.30);
}

double BrakingForce(double ServiceBrake,double Speed,double Gravity)
{
    return FMath::Max(.38*ServiceBrake,ServiceBrake+FMath::Sign(Speed)*Gravity);
}

// The frame, rack and handlebar belong to the bike. Wheels and pedals
// live on separate actors and keep their existing hub and crank pivots.
static void BendCycle(AActor* A,const FVector& Local,double Amount)
{
    const bool Front=Local.X>=0.;
    const double Side=Local.Y<0.?1.:-1.;
    TInlineComponentArray<USLBernMesh*> Parts(A);
    for(auto* Mesh:Parts){
        for(int I=0;I<Mesh->GetNumSections();++I){
            const auto* Part=Mesh->GetProcMeshSection(I);
            if(!Part || Part->bEnableCollision || Part->ProcVertexBuffer.IsEmpty())continue;
            TArray<FVector> Changed;
            Changed.Reserve(Part->ProcVertexBuffer.Num());
            bool Moved=false;
            for(const auto& Vertex:Part->ProcVertexBuffer){
                FVector Q=Vertex.Position;
                const double Weight=Front?
                    FMath::SmoothStep(10.,30.,Q.X)*FMath::SmoothStep(77.,106.,Q.Z):
                    FMath::SmoothStep(26.,68.,-Q.X)*FMath::SmoothStep(30.,74.,Q.Z);
                Moved|=Weight>0.;
                Q+=(Front?FVector(-9,Side*15,-8):FVector(7,Side*9,-6))*(Weight*Amount);
                Changed.Add(Q);
            }
            if(Moved)Mesh->UpdateMeshSection(I,Changed,{},{},{},{});
        }
    }
}

// Use the scratch material already loaded with the street. Face the
// projector into the body and keep it inside the vehicle's footprint.
// One projection per panel half bounds the cost for a repeatedly hit car.
static void ScuffPanel(FVehicle& Car,AActor* A,const FVector& Local,double Force)
{
    const FVector Extent=Car.Half;
    const bool End=FMath::Abs(Local.X)*Extent.Y>=FMath::Abs(Local.Y)*Extent.X;
    const double Across=End?Local.Y:Local.X;
    const double Side=(End?Local.X:Local.Y)<0.?-1.:1.;
    const uint8 Bit=uint8(1u<<((End?0:4)+(Side<0.?2:0)+(Across<0.?1:0)));
    if(Car.Scuffs&Bit)return;
    auto* Source=FindObject<UMaterialInterface>(nullptr,TEXT("/Game/RestaurantScene/Materials/MI_Scratches.MI_Scratches"));
    if(!Source)return;
    const double Reach=End?Extent.Y:Extent.X;
    const double Width=FMath::Min(Reach*.48,44.+Force*39.);
    const double Position=FMath::Clamp(Across,Width-Reach,Reach-Width);
    const double Height=FMath::Clamp(Local.Z,41.,FMath::Max(41.,Extent.Z*1.12));
    const FVector Centre=End?FVector((Extent.X-22.)*Side,Position,Height):
                             FVector(Position,(Extent.Y-22.)*Side,Height);
    const FVector Normal=End?FVector(Side,0,0):FVector(0,Side,0);
    auto* Mark=NewObject<UDecalComponent>(A);
    A->AddInstanceComponent(Mark);
    Mark->SetupAttachment(A->GetRootComponent());
    Mark->SetRelativeLocationAndRotation(Centre,FRotationMatrix::MakeFromXZ(-Normal,FVector::UpVector).Rotator());
    Mark->DecalSize=FVector(21.9,Width,24.+Force*14.);
    Mark->SetFadeScreenSize(.011f);
    Mark->SetDecalMaterial(Source);
    if(auto* Material=Mark->CreateDynamicMaterialInstance())
        Material->SetScalarParameterValue(TEXT("OpacityMult"),.78f+float(Force)*.22f);
    Mark->RegisterComponent();
    Car.Scuffs|=Bit;
}

// The loop has three sprite emitters (flame, smoke, sparks). Attach one
// instance to the bonnet. The driver may leave or change cars while it burns.
static bool TryBonnetFire(FVehicle& Car,AActor* A)
{
    // Never stream or wait for compilation on an impact. During startup or
    // without the optional Fab pack, EngineFire still has its own atlas.
    auto* System=FindObject<UNiagaraSystem>(nullptr,SLFab::BonnetFire);
    if(!IsValid(System) || System->HasAnyFlags(RF_NeedLoad|RF_NeedPostLoad) ||
       !System->IsReadyToRun() || !System->IsValid() || !System->IsAllowedByScalability())return false;
    auto* W=A->GetWorld();
    // This additive material has no eye-adaptation node. Match the street's
    // exposure range once at ignition so the flame reads in sun and at dusk.
    const auto* Clock=W->GetGameState();
    const double Seconds=Clock?Clock->GetServerWorldTimeSeconds():W->GetTimeSeconds();
    const auto Sky=SLWeather::AtPhase(float(FMath::Fmod(FMath::Max(0.,Seconds)+232.,420.)));
    const float Heat=Clock && Clock->ActorHasTag(TEXT("SL_Dusk"))?68.f:.14f*Sky.SunLux;
    const FVector Position(Car.Half.X*.61,0,Car.Half.Z*1.25);
    auto* Fire=NewObject<UNiagaraComponent>(A);
    A->AddInstanceComponent(Fire);
    Fire->ComponentTags.Add(TEXT("SL.EngineFire"));
    Fire->SetupAttachment(A->GetRootComponent());
    Fire->SetAbsolute(false,true,true); // Follow the bonnet, keep smoke upright.
    Fire->SetRelativeLocation(Position);
    Fire->SetAutoActivate(false);
    Fire->SetAutoDestroy(false);
    Fire->SetCanEverAffectNavigation(false);
    Fire->SetGenerateOverlapEvents(false);
    Fire->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Fire->SetCastShadow(false);
    Fire->SetCullDistance(9400.f);
    Fire->SetAsset(System);
    Fire->SetVariableFloat(TEXT("User.Flame_Size"),float(FMath::Clamp(Car.Half.Y*1.52,110.,164.)));
    Fire->SetVariableFloat(TEXT("User.Flame Intensity"),Heat);
    Fire->SetVariableLinearColor(TEXT("User.Spark_Color"),FLinearColor(Heat,.23f*Heat,.026f*Heat));
    Fire->SetVariableFloat(TEXT("User.Spark_Rate"),10.f);
    Fire->RegisterComponent();
    if(!Fire->IsRegistered()){Fire->DestroyComponent();return false;}
    Fire->Activate(true);

    auto* Light=NewObject<UPointLightComponent>(A);
    A->AddInstanceComponent(Light);
    Light->ComponentTags.Add(TEXT("SL.EngineFire"));
    Light->SetupAttachment(A->GetRootComponent());
    Light->SetRelativeLocation(Position+FVector(0,0,46));
    Light->SetLightColor(FLinearColor(1.f,.17f,.013f));
    Light->SetCastShadows(false);
    Light->SetAttenuationRadius(430.f);
    Light->SetIntensity(0.f);
    Light->RegisterComponent();
    Car.Ignited=true;

    // Niagara animates the sprites. Only the light and the short extinguishing
    // phase need a timer. One update at most per frame, even after a hitch.
    const double Start=W->GetTimeSeconds();
    auto Timer=MakeShared<FTimerHandle>();
    W->GetTimerManager().SetTimer(*Timer,FTimerDelegate::CreateWeakLambda(A,
        [Timer,Start,Heat,Scene=TWeakObjectPtr<UWorld>(W),Lamp=TWeakObjectPtr<UPointLightComponent>(Light),
         Flame=TWeakObjectPtr<UNiagaraComponent>(Fire),Stopped=false]()mutable{
            auto* World=Scene.Get();
            if(!World)return;
            auto* Glow=Lamp.Get();
            auto* FX=Flame.Get();
            const double T=World->GetTimeSeconds()-Start;
            if(T>=14. || !FX || !Glow){
                // ClearTimer may free this delegate. Copy the handle first and
                // touch no captured state afterwards.
                FTimerHandle Expired=*Timer;
                World->GetTimerManager().ClearTimer(Expired);
                if(FX)FX->DestroyComponent();
                if(Glow)Glow->DestroyComponent();
                UE_LOG(LogTemp,Display,TEXT("SL_FIRE_END seconds=%.2f niagara=1"),T);
                return;
            }
            const double Fade=1.-FMath::SmoothStep(10.,12.5,T);
            const double Flicker=4110.+570.*FMath::Sin(15.*T)+380.*FMath::Sin(28.*T);
            Glow->SetIntensity(float(Flicker*Fade*FMath::SmoothStep(0.,.45,T)));
            if(T>=10. && !Stopped){
                FX->SetVariableFloat(TEXT("User.Flame Intensity"),Heat*float(Fade));
                FX->SetVariableFloat(TEXT("User.Spark_Rate"),float(10.*Fade));
                if(T>=12.5){
                    Stopped=true;
                    FX->Deactivate(); // Let existing smoke and embers dissipate.
                }
            }
        }),.08f,FTimerManagerTimerParameters{true,true,.02f});
    UE_LOG(LogTemp,Display,TEXT("SL_ENGINE_FIRE damage=%.2f niagara=1"),Car.Damage);
    return true;
}

// Persistent per vehicle, across dismounts and later handovers. A parked
// vehicle can receive a matching impact without a second driver notice.
namespace DriftFx
{
    double ExoticPull(double Kmh);
    void Impact(ASLRunner* Driver,const FVector& Point,double Speed);
}

static void ArmBlast(FVehicle& Car);

static void Ignite(FVehicle& Car,AActor* A)
{
    if(Car.Ignited || !FApp::CanEverRender() || A->GetNetMode()==NM_DedicatedServer)return;
    Car.FireStarted=A->GetWorld()->GetTimeSeconds();
    if(!TryBonnetFire(Car,A))EngineFire(Car,A);
}

void RoadImpact(FVehicle& Car,ASLRunner* P,double Speed,const FVector& ContactPoint)
{
    auto* A=Car.Object.Get();
    if(!A || Speed<175. || Car.Wrecked())return;
    const double Now=A->GetWorld()->GetTimeSeconds();
    if(Now<Car.ImpactAfter)return;
    Car.ImpactAfter=Now+.55;
    const double Force=FMath::Clamp(Speed/(Car.Bike?BikeSpeedCap:1900.),0.,1.);
    const double Amount=FMath::Min(1.-Car.Damage,.08+.63*Force*Force);
    Car.Damage+=Amount;
    const FVector Local=A->GetActorTransform().InverseTransformPosition(ContactPoint);
    if(Car.Bike){
        if(Amount>0.)BendCycle(A,Local,Amount);
    }else{
        ScuffPanel(Car,A,Local,Force);
        DriftFx::Impact(P,ContactPoint,Speed);
        if(Car.Wrecked())ArmBlast(Car);
        else if(Car.Damage>=.82)Ignite(Car,A);
        if(P && Speed>500.)P->Burst(6,ContactPoint,FMath::Lerp(.36,.9,Force));
    }
    if(P)P->ClientNotice(FString::Printf(TEXT("%s · Aufprall · Schaden %d %%"),Car.ModelName,FMath::FloorToInt32(Car.Damage*100.)));
    UE_LOG(LogTemp,Display,TEXT("SL_IMPACT vehicle=%s kmh=%.1f damage=%.2f panel=%d"),Car.ModelName,Speed*.036,Car.Damage,int(Car.Scuffs));
}
