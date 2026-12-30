// Inside FTownAction, standalone exploration only. The same residents and
// saved clocks drive ordinary walks, street encounters and avoiding traffic.
double RoadPollAt=0.;
struct FApproach
{
    AActor* Vehicle;
    FVector Origin,Along,Across;
    double Speed,Rise,Nose,Width;
};

// Relative longitudinal closing time and the lateral separation AT that
// time. A walker already crossing clear must not stop in front of the car.
static bool Intercept(const FApproach& Car,FVector Foot,FVector Walk,double& Time,double& Side)
{
    const FVector Delta=Foot-Car.Origin;
    const double Front=(Delta|Car.Along)-Car.Nose;
    const double Closing=Car.Speed-(Walk|Car.Along);
    if(Front<0. || Closing<140. || Front>Closing*.88)return false;
    Time=Front/Closing;
    Side=Delta|Car.Across;
    if(FMath::Abs(Side+(Walk|Car.Across)*Time)>Car.Width)return false;
    // Separate bridges and arcades. A final check uses the actual feet.
    return FMath::Abs(Delta.Z-Car.Rise*Time)<220.;
}

void WatchRoad(UWorld* W,ASLRunner* Player,FResidentMotion& Crowd,double Now)
{
    if(Now<RoadPollAt || Responses.Num()>=4)return;
    const auto& Roads=SLLanes::Ride::Session(W);
    const bool Driving=Roads.Vehicles.IsValidIndex(Roads.Active);
    RoadPollAt=Now+(Driving || !Roads.Runouts.IsEmpty()?.065:.12);
    if(Roads.Walkers.IsEmpty())return;
    const FVector Local=Player->GetActorLocation();
    TArray<FApproach,TInlineAllocator<12>> Cars;
    auto Add=[&](AActor* Unit,const FVector& Motion,const FVector& Half){
        if(!Unit || Unit->IsHidden() || Motion.SizeSquared2D()<240.*240.)return;
        const FVector Origin=Unit->GetActorLocation();
        const double Speed=Motion.Size2D();
        if(FVector::DistSquared2D(Local,Origin)>FMath::Square(3550.+Speed*.88+Half.X))return;
        const FVector Along=Motion.GetSafeNormal2D(),Across(-Along.Y,Along.X,0);
        const FVector Body=Unit->GetActorForwardVector().GetSafeNormal2D();
        const double C=FMath::Abs(Body|Along),S=FMath::Abs(Body|Across);
        // Reverse gear, a drifting rear axle and an angled tram all sweep
        // different widths. Include both body axes and a pedestrian radius.
        Cars.Add({Unit,Origin,Along,Across,Speed,Motion.Z,
                  C*Half.X+S*Half.Y+35.,S*Half.X+C*Half.Y+45.});
    };
    if(Driving){
        const auto& V=Roads.Vehicles[Roads.Active];
        if(auto* A=V.Object.Get())
            Add(A,Roads.Chaos.IsValid()?Roads.Chaos->Velocity:A->GetActorForwardVector()*Roads.Speed,V.Half);
    }
    for(const auto& Roll:Roads.Runouts){
        if(!Roll.Solver.IsValid() || !Roads.Vehicles.IsValidIndex(Roll.Index))continue;
        const auto& V=Roads.Vehicles[Roll.Index];
        Add(V.Object.Get(),Roll.Solver->Velocity,V.Half);
    }
    for(const auto& T:Roads.Traffic)if(T.Tracked)Add(T.Unit.Get(),T.Velocity,T.Half);
    if(Cars.IsEmpty())return;

    struct FCandidate { AActor* Person; const FApproach* Car; double Time,Side; };
    TArray<FCandidate,TInlineAllocator<8>> Candidates;
    for(const auto& Walker:Roads.Walkers){
        auto* A=Walker.Body.Get();
        if(Walker.Stamp<0. || Now-Walker.Stamp>.25 || !A || A->IsHidden() ||
           A->ActorHasTag(FTownClock::Tag()))continue;
        const FVector Here=A->GetActorLocation();
        FCandidate Best{A,nullptr,1.,0.};
        for(const auto& Car:Cars){
            if(Car.Vehicle==A)continue;
            double T,Side;
            if(!Intercept(Car,Here,Walker.Velocity,T,Side) || T>=Best.Time)continue;
            Best={A,&Car,T,Side};
        }
        if(Best.Car)Candidates.Add(Best);
    }
    Candidates.Sort([](const FCandidate& L,const FCandidate& R){return L.Time<R.Time;});
    int32 Started=0,Probes=0;
    for(const auto& Danger:Candidates){
        if(Started>=2 || Responses.Num()>=4 || ++Probes>4)break;
        auto* A=Danger.Person;
        const auto& Car=*Danger.Car;
        TInlineComponentArray<USkeletalMeshComponent*> Parts(A);
        USkeletalMeshComponent* Mesh=nullptr;
        for(auto* Part:Parts)
            if(Part->GetSkeletalMeshAsset() && Part->GetName().StartsWith(TEXT("VisualMesh"))){Mesh=Part;break;}
        if(!Mesh || !Mesh->GetSingleNodeInstance())continue;
        const FVector Feet=Mesh->GetComponentLocation();
        if(FMath::Abs(Feet.Z-Car.Origin.Z-Car.Rise*Danger.Time)>82.)continue;
        FCollisionQueryParams Q(NAME_None,false,A);
        Q.AddIgnoredActor(Car.Vehicle);
        Q.AddIgnoredActor(Player);
        const FVector Eye=Feet+FVector(0,0,149);
        if(W->LineTraceTestByChannel(Eye,Car.Origin+FVector(0,0,97),ECC_Visibility,Q))continue;

        // If waiting at the kerb suffices, leave the feet planted. Otherwise
        // favour the nearest edge. Only switch sides near the lane centre.
        const double Sign=FMath::Abs(Danger.Side)>3.?FMath::Sign(Danger.Side):
                          (A->GetUniqueID()&1?1.:-1.);
        FVector Exit=Feet;
        if(FMath::Abs(Danger.Side)<Car.Width){
            for(double Side:{Sign,-Sign}){
                if(Side!=Sign && FMath::Abs(Danger.Side)>22.)break;
                const FVector Step=Car.Across*(Side*(Car.Width+31.)-Danger.Side);
                if(Step.SizeSquared2D()>FMath::Square(220.))continue;
                FVector End=Feet+Step;
                if(!GroundStep(Crowd,A,Driving?nullptr:Player,Feet,End,32.,Car.Vehicle))continue;
                Exit=End;break;
            }
        }
        auto* R=SaveRoute(Mesh);
        if(!R)continue;
        R->Mode=EResponse::ClearLane;
        R->Hazard=Car.Vehicle;
        R->Refuge=Exit;
        R->ReactionAt=Now;
        R->Stop=R->StepAt=Now+.12+.10*R->Nerve;
        R->Until=Now+FMath::Clamp(Danger.Time+2.*Car.Nose/Car.Speed+.24,.66,2.4);
        R->LastSeen=Car.Origin;
        A->Tags.AddUnique(FTownClock::Tag());
        Start(Mesh,EMove::Flinch,(Car.Origin-Feet).GetSafeNormal2D(),Now);
        UE_LOG(LogTemp,Verbose,TEXT("SL_LANE watch=%u ttc=%.2f delay=%.2f refuge_cm=%.1f speed_kmh=%.1f"),
            A->GetUniqueID(),Danger.Time,R->Stop-Now,FVector::Dist2D(Exit,Feet),Car.Speed*.036);
        ++Started;
    }
}

// Commit at most one short, tested step per frame. A late sighting may
// still end in an impact. VehicleHit then takes over the same saved route.
static bool StepAside(FResponse& R,FResidentMotion& Crowd,ASLRunner* Player,AActor* A,
                      double Now,FVector Here,FVector Feet)
{
    auto* Vehicle=R.Hazard.Get();
    if(!Vehicle || Vehicle->IsHidden() || Now>=R.Until)return false;
    if(Now<R.StepAt+.016)return true;
    const double Dt=FMath::Min(.055,Now-R.StepAt);
    R.StepAt=Now;
    const FVector To=R.Refuge-Feet;
    const double Remaining=To.Size2D();
    const FVector Watch=Vehicle->GetActorLocation()-Feet;
    const FVector Face=Remaining>1.?To:Watch;
    const FRotator Turn=FMath::RInterpConstantTo(A->GetActorRotation(),
        FRotator(0,Face.Rotation().Yaw,0),float(Dt),615.f);
    if(Remaining<=1. || (Turn.Vector()|Face.GetSafeNormal2D())<.42){
        A->SetActorRotation(Turn);Pace(R,Crowd,0.);
        return true;
    }
    const double Speed=FMath::Min3(396.+R.Nerve*45.,R.Speed+Dt*2400.,FMath::Sqrt(4800.*Remaining));
    const double Advance=FMath::Min(Remaining,Speed*Dt);
    const int32 N=FMath::Max(1,FMath::CeilToInt(Advance/14.));
    const FVector Stride=To.GetSafeNormal2D()*(Advance/N);
    FVector Landing=Feet;
    auto* Visitor=Player && !Player->ActorHasTag(TEXT("SLMounted"))?Player:nullptr;
    for(int32 J=0;J<N;++J){
        FVector NextFoot=Landing+Stride;
        if(!GroundStep(Crowd,A,Visitor,Landing,NextFoot,32.,Vehicle)){
            R.Refuge=Feet;
            Pace(R,Crowd,0.);
            return true;
        }
        Landing=NextFoot;
    }
    if(R.Trail.IsEmpty() || FVector::DistSquared2D(Here,R.Trail.Last())>28.*28.)R.Trail.Add(Here);
    R.Speed=Speed;
    A->SetActorLocationAndRotation(Landing+FVector(0,0,R.Height),Turn,false);
    Pace(R,Crowd,Speed);
    return true;
}
