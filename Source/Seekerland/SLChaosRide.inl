// SLLanes::Ride. The actor with the paint, passenger and scuffs remains the
// interaction target. Only the Chaos body may determine its pose on the road.
static FSLCarTune CarTune(const FVehicle& V)
{
    return {V.TopSpeed,V.Accel,V.Decel,V.SteerLock,V.LateralGrip,V.Damage};
}

static void WheelsVisible(FVehicle& Car,bool Static)
{
    if(auto* TrimMesh=Car.Accent.Get();TrimMesh && TrimMesh->GetNumSections()>1)
        TrimMesh->SetMeshSectionVisible(1,Static);
}

static void StartCar(FSession& S,FVehicle& Car,AActor* A,const FVector& Motion)
{
    if(Car.Bike || A->GetNetMode()!=NM_Standalone)return;
    auto* Shell=A->FindComponentByClass<UStaticMeshComponent>();
    auto* Sim=A->GetWorld()->SpawnActor<ASLChaosCar>();
    if(!Sim || !Sim->Start(Shell,CarTune(Car),Motion)){
        if(Sim)Sim->Destroy();
        UE_LOG(LogTemp,Warning,TEXT("SL_CHAOS unavailable model=%s fallback=road"),Car.ModelName);
        return;
    }
    S.Chaos=Sim;
    S.Overturned=0.;
    S.Speed=Sim->ForwardSpeed;
    WheelsVisible(Car,false);
    UpdateChaosTraffic(S);
}

static void ParkBody(FVehicle& Car,ASLChaosCar* Sim)
{
    if(Sim)Sim->Park();
    if(auto* A=Car.Object.Get()){
        if(Sim){
            FVector Position=A->GetActorLocation();
            FRotator Face=A->GetActorRotation();
            FCollisionQueryParams Query(NAME_None,false,A);
            if(SurfacePose(A->GetWorld(),Car,Position,Face,Query,28.))
                A->SetActorLocationAndRotation(Position,Face);
        }
        if(auto* Shell=A->FindComponentByClass<UStaticMeshComponent>())Shell->SetVisibility(true,false);
    }
    WheelsVisible(Car,true);
    if(Car.Block.IsValid())Car.Block->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
}

static void StopCar(FSession& S,FVehicle& Car,bool AllowRoll)
{
    auto* Sim=S.Chaos.Get();
    S.Chaos.Reset();
    if(Car.Bike){
        if(Car.Block.IsValid())Car.Block->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
        return;
    }
    if(AllowRoll && Sim && Car.Object.IsValid() && Sim->Velocity.Size2D()>80.){
        S.Runouts.Add(FRunout{S.Active,Sim,S.Pilot,MoveTemp(S.PassedWalkers)});
        return;
    }
    if(S.Runouts.IsEmpty())ClearChaosTraffic(S);
    ParkBody(Car,Sim);
}

static void BodyImpact(FSession& S,FVehicle& Car,ASLChaosCar& Sim,ASLRunner* Rider)
{
    const FSLCarHit Hit=Sim.Pending;
    Sim.Pending={};
    if(Hit.Delta<=0.)return;
    auto* Other=Hit.Other.Get();
    const FVector Relative=Hit.Before-TrafficVelocity(S,Other);
    const double Approach=FMath::Max(0.,-(Relative|Hit.Normal));
    const bool Moving=Other && (TrafficHullIndex(S,Other)!=INDEX_NONE || Other->IsA<ASLChaosCar>());
    const double Closing=Moving?Approach:FMath::Max(Hit.Delta,Approach);
    RoadImpact(Car,Rider,Closing,Hit.At);
    if(SplitWall(Other,Relative.GetSafeNormal2D(),Closing)){
        // A thin brick wall yields after contact. Return only the missing
        // normal momentum, keeping the actual spin and lateral motion.
        const double Add=FMath::Clamp(.42*Closing+(Sim.Velocity|Hit.Normal),0.,.62*Closing);
        Sim.Kick(-Hit.Normal*Add);
    }else HitTraffic(S,Other,Closing,Hit.At);
}

// Our crowd is procedurally animated. One swept footprint per physics frame
// keeps a real contact separate from the driver's advance braking decisions.
static void CarWalkers(FSession& S,FVehicle& Car,ASLChaosCar& Sim,ASLRunner* Driver,
                       const FTransform& Old,const FTransform& Pose,FWalkerHits* Rolling=nullptr)
{
    const FVector From=Old.GetLocation(),To=Pose.GetLocation();
    const double Speed=Sim.Velocity.Size2D();
    if(!Driver || Speed<85. || FVector::DistSquared(From,To)>FMath::Square(4000.))return;
    const FVector Before=Old.GetRotation().GetForwardVector().GetSafeNormal2D();
    const FVector After=Pose.GetRotation().GetForwardVector().GetSafeNormal2D();
    if(Before.IsNearlyZero() || After.IsNearlyZero())return;
    auto& Passed=Rolling?*Rolling:S.PassedWalkers;
    if(Rolling && !Passed.IsEmpty()){
        const double Radius2=FMath::Square(Car.Half.Size2D()+WalkerRadius+12.);
        Passed.RemoveAllSwap([&](const TWeakObjectPtr<AActor>& Item){
            return !Item.IsValid() || FVector::DistSquared2D(Item->GetActorLocation(),From)>Radius2;
        });
    }
    AActor* Walker=nullptr;
    int32 Count=0;
    while(Passed.Num()<24 && WalkerInLane(S,From,To,Before,After,Car.Half,0.,&Walker,Rolling) && Walker){
        Passed.Add(Walker);
        const FVector Point=Walker->GetActorLocation();
        NotifyWalkerHit(Driver,Walker,Speed,Sim.Velocity.GetSafeNormal2D());
        RoadImpact(Car,Rolling?nullptr:Driver,FMath::Min(740.,Speed*.42),Point);
        ++Count;
    }
    if(Count)Sim.Kick(-FVector(Sim.Velocity.X,Sim.Velocity.Y,0)*FMath::Min(.16,.032*Count));
}

static void CoastCars(FSession& S,double Dt)
{
    for(int32 I=S.Runouts.Num()-1;I>=0;--I){
        auto& R=S.Runouts[I];
        auto& Car=S.Vehicles[R.Index];
        auto* A=Car.Object.Get();
        auto* Sim=R.Solver.Get();
        FTransform Pose;
        R.Age+=Dt;
        if(A && Sim && Sim->ReadPose(Pose)){
            const FTransform Old=A->GetActorTransform();
            A->SetActorTransform(Pose);
            BodyImpact(S,Car,*Sim,nullptr);
            CarWalkers(S,Car,*Sim,R.Driver.Get(),Old,Pose,&R.Passed);
            Sim->Control(CarTune(Car),0.,0.,StreetGrip(A->GetWorld()),R.Age>.46,false,false);
            if(R.Age<9. && (Sim->Velocity.Size()>18. || Sim->Grounded<2))continue;
            if(Sim->Grounded<2 || A->GetActorUpVector().Z<.5){
                Sim->Recover();
                if(Sim->ReadPose(Pose))A->SetActorTransform(Pose);
            }
        }
        ParkBody(Car,Sim);
        S.ParkingDirty=true;
        S.Runouts.RemoveAtSwap(I);
    }
}

static void DriveCar(FSession& S,FVehicle& Car,ASLRunner* P,double Dt,double Pedal,
                     double Turn,double Grip,bool Brake,bool Hand)
{
    auto& Sim=*S.Chaos.Get();
    auto* A=Car.Object.Get();
    FTransform Pose;
    if(!Sim.ReadPose(Pose)){
        UE_LOG(LogTemp,Warning,TEXT("SL_CHAOS lost simulation, restoring road mode"));
        StopCar(S,Car,false);
        if(Car.Block.IsValid())Car.Block->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        S.Speed=0.;
        return;
    }
    const FTransform Old=A->GetActorTransform();
    A->SetActorTransform(Pose);
    S.Speed=FMath::Abs(Sim.ForwardSpeed)<2.?0.:Sim.ForwardSpeed;
    S.Steer=Sim.Steering;
    BodyImpact(S,Car,Sim,P);
    CarWalkers(S,Car,Sim,P,Old,Pose);
    const double Speed=Sim.Velocity.Size2D();
    // Contact may have armed the fuse after the input sample above.
    if(Car.Wrecked()){Pedal=0.;Brake=true;}
    Sim.Control(CarTune(Car),Pedal,Turn,Grip,Brake,Hand,S.Manoeuvre);
    const bool Roof=A->GetActorUpVector().Z<.48 && Sim.Velocity.Size()<75.;
    const bool HighCentred=S.StopToExit && Sim.Grounded<2 && Sim.Velocity.Size()<75.;
    S.Overturned=(Roof || HighCentred)?S.Overturned+Dt:0.;
    if(S.Manoeuvre && Speed<8. && FMath::Abs(Pedal)>.4 && !Brake && !Hand && Sim.Grounded>=2){
        if(S.Obstacle.Blocked(Dt,false,true))
            P->ClientNotice(Pedal<0.?TEXT("Weg hinten blockiert · vorwärts versuchen"):
                TEXT("Weg vorne blockiert · zurücksetzen"));
    }else S.Obstacle.Clear(Dt);
    if((S.Overturned>2.4 || (Sim.Grounded==0 && Sim.Velocity.Z < -2750.)) && Sim.Recover()){
        if(Sim.ReadPose(Pose))A->SetActorTransform(Pose);
        S.Overturned=S.Speed=0.;
        P->ClientNotice(TEXT("Auto wieder auf die Räder gestellt"));
    }
}
