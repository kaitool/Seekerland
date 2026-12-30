// Included in SLLanes::Ride. Route timers still move the NPC actors. Only a
// nearby Chaos car needs rigid contacts with them, independently of the
// stopped-vehicle pawn guard and the camera's query hull.
static int32 TrafficHullIndex(const FSession& S,const AActor* Unit)
{
    return S.ChaosHulls.IndexOfByPredicate([Unit](const TWeakObjectPtr<UBoxComponent>& Ref){
        const auto* Box=Ref.Get();
        return Box && Box->GetOwner()==Unit;
    });
}

static void ClearChaosTraffic(FSession& S)
{
    for(const auto& Ref:S.ChaosHulls)if(auto* Box=Ref.Get())Box->DestroyComponent();
    S.ChaosHulls.Reset();
    S.ChaosVelocities.Reset();
}

// Lane recycling can teleport a hidden car across the entire bridge between
// two physics steps. Remove the attached solid before the route jumps.
static void RetireTrafficHull(AActor* Unit)
{
    auto* W=Unit->GetWorld();
    if(!W || W->GetNetMode()!=NM_Standalone)return;
    auto& S=Session(W);
    const int32 Slot=TrafficHullIndex(S,Unit);
    if(Slot==INDEX_NONE)return;
    if(auto* Box=S.ChaosHulls[Slot].Get())Box->DestroyComponent();
    S.ChaosHulls.RemoveAtSwap(Slot,1,EAllowShrinking::No);
}

static void UpdateChaosTraffic(FSession& S)
{
    // Snapshot all pre-impact velocities before CoastCars or DriveCar reads
    // a new pose. Processing one side first must not change the other side.
    S.ChaosVelocities.Reset();
    TArray<FVector,TInlineAllocator<2>> Origins;
    auto Capture=[&](ASLChaosCar* Sim){
        if(!Sim)return;
        Origins.Add(Sim->GetActorLocation());
        S.ChaosVelocities.Emplace(TWeakObjectPtr<ASLChaosCar>(Sim),Sim->Velocity);
    };
    const auto* Mounted=S.Vehicles.IsValidIndex(S.Active)?&S.Vehicles[S.Active]:nullptr;
    if(Mounted && !Mounted->Bike)Capture(S.Chaos.Get());
    for(const auto& Rolling:S.Runouts)Capture(Rolling.Solver.Get());
    if(Origins.IsEmpty()){
        if(!S.ChaosHulls.IsEmpty())ClearChaosTraffic(S);
        return;
    }
    const auto* Mount=Mounted?Mounted->Object.Get():nullptr;
    // More than two worst-case 120 ms frames at 300 km/h plus oncoming
    // traffic. Include the long bus nose and use hysteresis at the boundary.
    constexpr double EnterRange=3400.,LeaveRange=4400.;
    int32 Kept=0;
    for(const auto& T:S.Traffic){
        auto* Unit=T.Unit.Get();
        if(!T.Tracked || !Unit || Unit==Mount || Unit->IsHidden() || T.Half.X<=140.)continue;
        double Distance2=TNumericLimits<double>::Max();
        const FVector Position=Unit->GetActorLocation();
        for(const FVector& Origin:Origins){
            const FVector Gap=Position-Origin;
            if(FMath::Abs(Gap.Z)<=850.)Distance2=FMath::Min(Distance2,Gap.SizeSquared2D());
        }
        if(Distance2>FMath::Square(LeaveRange+T.Half.X))continue;
        int32 Slot=TrafficHullIndex(S,Unit);
        if(Slot==INDEX_NONE){
            if(Distance2>FMath::Square(EnterRange+T.Half.X) || !Unit->GetRootComponent())continue;
            auto* Box=NewObject<UBoxComponent>(Unit);
            Unit->AddInstanceComponent(Box);
            Box->SetMobility(EComponentMobility::Movable);
            Box->SetupAttachment(Unit->GetRootComponent());
            Box->SetBoxExtent(T.Half-FVector(3.,3.,5.));
            Box->SetRelativeLocation(FVector(0.,0.,T.Half.Z+4.));
            Box->SetCanEverAffectNavigation(false);
            Box->SetGenerateOverlapEvents(false);
            Box->SetCollisionObjectType(ECC_WorldDynamic);
            Box->SetCollisionResponseToAllChannels(ECR_Ignore);
            Box->SetCollisionResponseToChannel(ECC_Vehicle,ECR_Block);
            Box->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
            Box->RegisterComponent();
            Slot=S.ChaosHulls.Add(Box);
        }
        if(Slot<Kept)continue;
        S.ChaosHulls.Swap(Kept,Slot);
        ++Kept;
    }
    // Entries not visited above are out of range, hidden, invalid or taken.
    for(int32 I=Kept;I<S.ChaosHulls.Num();++I)
        if(auto* Box=S.ChaosHulls[I].Get())Box->DestroyComponent();
    S.ChaosHulls.SetNum(Kept,EAllowShrinking::No);
}

static FVector TrafficVelocity(const FSession& S,const AActor* Actor)
{
    if(!Actor)return FVector::ZeroVector;
    for(const auto& Body:S.ChaosVelocities)if(Body.Key.Get()==Actor)return Body.Value;
    // These kinematic roots have no MovementComponent. Contact samples the
    // actual world displacement over the route interval and rejects warps.
    if(!Actor->IsHidden())for(const auto& T:S.Traffic)
        if(T.Tracked && T.Unit.Get()==Actor)return T.Velocity;
    return FVector::ZeroVector;
}

static int32 TrafficVehicleIndex(const FSession& S,const AActor* Actor)
{
    return S.Vehicles.IndexOfByPredicate([Actor](const FVehicle& Car){return Car.Object.Get()==Actor;});
}

static void HitTraffic(FSession& S,AActor* Actor,double ClosingSpeed,const FVector& Point)
{
    if(!Actor || Actor->IsHidden() || ClosingSpeed<175.)return;
    const int32 Index=TrafficVehicleIndex(S,Actor);
    if(Index==INDEX_NONE || Index==S.Active)return; // Transit has no damage model.
    auto& Other=S.Vehicles[Index];
    if(!Other.Bike)RoadImpact(Other,nullptr,ClosingSpeed,Point);
}

// Vehicle slots are stable across route callbacks, pointers into the array
// are not. Hold the NPC for the same short interval as its damage cooldown.
static bool TrafficImpactHold(const FSession& S,int32 Index,double Now)
{
    return S.Vehicles.IsValidIndex(Index) && S.Vehicles[Index].ImpactAfter>Now;
}
