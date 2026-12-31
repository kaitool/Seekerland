// Included in FTownAction. Active only in standalone exploration. Keep the
// route clock suspended until the resident physically walks back to the pause.
enum class EResponse : uint8 { Flee, Pursue, Return, ClearLane };
struct FResponse
{
    TWeakObjectPtr<AActor> Actor;
    TWeakObjectPtr<USkeletalMeshComponent> Body;
    TWeakObjectPtr<UAnimationAsset> Original;
    FDelegateHandle Running;
    FVector Home=FVector::ZeroVector, LastSeen=FVector::ZeroVector;
    FVector LastMotion=FVector::ZeroVector, Bypass=FVector::ZeroVector;
    FRotator Facing=FRotator::ZeroRotator;
    TArray<FVector> Trail;
    EResponse Mode=EResponse::Flee;
    double Height=0., Stop=0., Until=0., Saw=0., LookAt=0., StepAt=0., Blocked=-1.;
    double Contact=-1., AttackAt=0.;
    double RecoilTime=-1., RecoilDone=0., RecoilLength=24.;
    double SearchYaw=0., SprintUntil=0., Speed=0.;
    FVector Escape=FVector::ZeroVector;
    FVector Refuge=FVector::ZeroVector;
    TWeakObjectPtr<AActor> Hazard;
    double PlanAt=0., ReactionAt=0., PivotUntil=0., Nerve=0., RestUntil=0.;
    double BypassUntil=0., CheckHandAt=0.;
    double LastDetour=-1., DetourStart=0., BestGap=0.;
    FVector DetourGoal=FVector::ZeroVector;
    double ClosestSighting=0., SearchUntil=0.;
    FVector RecoilDir=FVector::ZeroVector;
    float Position=0.f, Rate=1.f;
    bool Loop=false, Playing=false, Visible=false, ReachedSighting=false;
    int32 Lead=0;
};
TArray<FResponse> Responses;
TMap<TWeakObjectPtr<AActor>,TWeakObjectPtr<AActor>> Companions;
TWeakObjectPtr<ASLRunner> Opponent;
double NextCounter=0., NextSlip=0., Evading=-1., LastBlow=-20.;
int32 SlipSide=1;
double ChainUntil=-1., SwingEnd=-1., ParryAt=-1., NextParry=0.;
double DefenceUntil=-1.;
int32 DefenceSide=0;
bool DefenceGuard=false;
double RiposteOpen=-1.;
bool Braced=false;

FResponse* FindResponse(const AActor* Person)
{
    return Responses.FindByPredicate([Person](const FResponse& R){return R.Actor.Get()==Person;});
}

static bool ClearSight(UWorld* W,AActor* Observer,ASLRunner* Player,const FVector& Eyes)
{
    const FVector Target=Player->GetActorLocation()+FVector(0,0,38);
    FCollisionQueryParams Params(NAME_None,false,Observer);
    Params.AddIgnoredActor(Player);
    return FMath::Abs(Target.Z-Eyes.Z)<110. &&
           !W->LineTraceTestByChannel(Eyes,Target,ECC_Visibility,Params);
}

static USkeletalMeshComponent* FindMesh(AActor* A)
{
    TInlineComponentArray<USkeletalMeshComponent*> Parts(A);
    for(auto* M:Parts)
        if(M->GetSkeletalMeshAsset() && M->GetName().StartsWith(TEXT("VisualMesh")))return M;
    return nullptr;
}

// Use the evaluated spine of the visible rig. Keep a neutral torso on the
// first frame after pooling, missing bones or an unevaluated distant LOD.
static FVector PunchTorso(USkeletalMeshComponent* Body)
{
    const FVector Neutral=Body->GetComponentLocation()+FVector(0,0,123);
    static const FName Spine(TEXT("spine_03"));
    if(Body->DoesSocketExist(Spine)){
        const FVector Joint=Body->GetSocketLocation(Spine);
        if(FVector::DistSquared(Joint,Neutral)<34.*34.)return Joint;
    }
    return Neutral;
}

// Sight can pass over a low railing. A fist needs an open chest-height
// corridor, including the crowd bodies whose cosmetic meshes have no collision.
bool ClearPunch(const FResidentMotion& Crowd,AActor* Source,AActor* Target,
                const FVector& A,const FVector& B) const
{
    const FVector Line(B.X-A.X,B.Y-A.Y,0.);
    const double Length2=Line.SizeSquared();
    if(Length2<1.)return false;
    for(const auto& Item:Crowd.Pedestrians){
        auto* Other=Item.Get();
        if(!Other || Other==Source || Other==Target || Other->IsHidden())continue;
        // Avoid component lookups for residents beyond the segment and
        // torso radii. The cheap bound follows (a+b)^2 <= 2a^2+2b^2.
        if(FVector::DistSquared2D(Other->GetActorLocation(),A)>2.*Length2+2.*68.*68.)continue;
        auto* Body=FindMesh(Other);
        const FVector D=(Body?PunchTorso(Body):Other->GetActorLocation())-A;
        const double T=(D|Line)/Length2;
        if(T<=0. || T>=1. || (D-Line*T).SizeSquared2D()>34.*34.)continue;
        const double Height=(B.Z-A.Z)*T-D.Z;
        if(Body?FMath::Abs(Height)>62.:(Height < -42. || Height>173.))continue;
        if(Layers.ContainsByPredicate([Other](const FLayer& L){
            return L.Move==EMove::Down && L.Subject.Get()==Other;
        }))continue;
        return false;
    }
    FCollisionQueryParams Q(NAME_None,false,Source);
    Q.AddIgnoredActor(Target);
    UWorld* W=Source->GetWorld();
    const FCollisionShape Fist=FCollisionShape::MakeSphere(9.f);
    return !W->SweepTestByChannel(A,B,FQuat::Identity,ECC_Pawn,Fist,Q) &&
           !W->SweepTestByChannel(A,B,FQuat::Identity,ECC_Visibility,Fist,Q);
}

// The visual child has collision disabled. Use a body volume in addition to
// floor support, with separate checks for other visual actors and live traffic.
static bool LaneFree(const FResidentMotion& Crowd,AActor* Self,ASLRunner* Player,
                     FVector A,FVector B,double Radius,const AActor* Leaving=nullptr)
{
    const FVector Segment(B.X-A.X,B.Y-A.Y,0);
    const double Segment2=Segment.SizeSquared();
    const double MinX=FMath::Min(A.X,B.X), MaxX=FMath::Max(A.X,B.X);
    const double MinY=FMath::Min(A.Y,B.Y), MaxY=FMath::Max(A.Y,B.Y);
    auto Crowded=[&](FVector Other,double Sum){
        if(Other.X<MinX-Sum || Other.X>MaxX+Sum || Other.Y<MinY-Sum ||
           Other.Y>MaxY+Sum || Other.Z<A.Z-85. || Other.Z>A.Z+163.)return false;
        const FVector Initial(A.X-Other.X,A.Y-Other.Y,0);
        const double Approach=-(Initial|Segment);
        if(!Segment.IsNearlyZero() && Approach<=0.)return false; // separation never decreases
        const double U=FMath::Clamp(Approach/FMath::Max(.001,Segment2),0.,1.);
        return (Initial+Segment*U).SizeSquared()<Sum*Sum;
    };
    if(Player && Player!=Self &&
       Crowded(Player->GetActorLocation(),Radius+Player->GetCapsuleComponent()->GetScaledCapsuleRadius()))return false;
    for(const auto& Item:Crowd.Pedestrians){
        const AActor* Other=Item.Get();
        if(Other && Other!=Self && !Other->IsHidden() && Crowded(Other->GetActorLocation(),Radius+35.))return false;
    }
    const auto& Roads=SLLanes::Ride::Session(Self->GetWorld());
    const FVector Hull(Radius+5.,Radius+5.,88.);
    auto ClearOf=[&](const SLLanes::Ride::FTraffic& Car){
        const auto* Unit=Car.Unit.Get();
        if(!Unit || Unit==Leaving || Unit->IsHidden())return true;
        // Project the whole path, including the traffic look-ahead, into a
        // world-axis box before asking for the oriented sweep. Keep even the
        // corner of a long articulated segment in the candidate set.
        const FVector Centre=Unit->GetActorLocation();
        const double Reach=Car.Half.X+Car.Half.Y+Hull.X;
        if(Centre.X<MinX-Reach-FMath::Max(0.,Car.Velocity.X*.18) ||
           Centre.X>MaxX+Reach-FMath::Min(0.,Car.Velocity.X*.18) ||
           Centre.Y<MinY-Reach-FMath::Max(0.,Car.Velocity.Y*.18) ||
           Centre.Y>MaxY+Reach-FMath::Min(0.,Car.Velocity.Y*.18))return true;
        return !SLLanes::Ride::Touch(Car,A,FVector::ForwardVector,Hull,Car.Velocity*.18-(B-A));
    };
    for(const auto& Car:Roads.Traffic)if(!ClearOf(Car))return false;
    // The active vehicle leaves its lane timer on takeover. A driver and
    // a rolling car after a bail-out still occupy more space than a capsule.
    auto ClearOfRide=[&](int32 I,FVector Motion){
        if(!Roads.Vehicles.IsValidIndex(I))return true;
        const auto& V=Roads.Vehicles[I];
        SLLanes::Ride::FTraffic Car;
        Car.Unit=V.Object;Car.Half=V.Half;Car.Velocity=Motion;
        return ClearOf(Car);
    };
    // For a fall, the impacting car already intersects the actor. Exclude
    // that one sweep only. Other lanes, cars and footpaths remain solid.
    const bool ContactProbe=!Player && !Leaving;
    if(Roads.Vehicles.IsValidIndex(Roads.Active) &&
       !(ContactProbe && Roads.PassedWalkers.Contains(TWeakObjectPtr<AActor>(Self)))){
        const auto* Mount=Roads.Vehicles[Roads.Active].Object.Get();
        if(Mount && !ClearOfRide(Roads.Active,Roads.Chaos.IsValid()?Roads.Chaos->Velocity:
                                  Mount->GetActorForwardVector()*Roads.Speed))return false;
    }
    for(const auto& Roll:Roads.Runouts)
        if(Roll.Solver.IsValid() && !(ContactProbe && Roll.Passed.Contains(TWeakObjectPtr<AActor>(Self))) &&
           !ClearOfRide(Roll.Index,Roll.Solver->Velocity))return false;
    return true;
}

static bool GroundStep(const FResidentMotion& Crowd,AActor* Self,ASLRunner* Player,
                       FVector A,FVector& B,double Radius=32.,const AActor* Leaving=nullptr)
{
    if(!LaneFree(Crowd,Self,Player,A,B,Radius,Leaving))return false;
    UWorld* W=Self->GetWorld();
    FCollisionQueryParams Params(NAME_None,false,Self);
    // LaneFree already tests the player's capsule in the horizontal plane.
    // A strike can start with the two capsules overlapping. A second physics
    // sweep from inside the player also rejects steps that separate them.
    if(Player && Player!=Self)Params.AddIgnoredActor(Player);
    FHitResult Ground;
    if(!W->LineTraceSingleByChannel(Ground,B+FVector(0,0,35),B-FVector(0,0,40),ECC_Visibility,Params) ||
       Ground.ImpactNormal.Z<.82 || FMath::Abs(Ground.ImpactPoint.Z-A.Z)>16.)return false;
    B.Z=Ground.ImpactPoint.Z;
    double Water=0.;
    if(SLRegion::Aare::Surface(B,false,Water))return false;
    const FVector Lift(0,0,95);
    return !W->SweepTestByChannel(A+Lift,B+Lift,FQuat::Identity,ECC_Pawn,
                                  FCollisionShape::MakeCapsule(float(Radius),79.f),Params);
}

static void StopRunning(FResponse& R)
{
    if(!R.Running.IsValid())return;
    if(auto* Body=R.Body.Get())Body->UnregisterOnBoneTransformsFinalizedDelegate(R.Running);
    R.Running.Reset();
}

bool VehicleHit(FResidentMotion& Crowd,AActor* Walker,ASLRunner* Driver,FVector Travel,double Speed)
{
    if(!IsValid(Walker) || !IsValid(Driver) || Walker->IsHidden() || Walker==Driver ||
       Walker->GetWorld()!=Driver->GetWorld() || !FMath::IsFinite(Speed) || Speed<85.)return false;
    Travel=Travel.GetSafeNormal2D();
    if(Travel.IsNearlyZero() || Travel.ContainsNaN())return false;
    UWorld* W=Walker->GetWorld();
    const double Now=W->GetTimeSeconds();
    for(const FLayer& L:Layers){
        if(L.Subject.Get()==Walker && L.End>Now && (L.Move==EMove::Down || L.Move==EMove::Hurt))return false;
    }
    auto* Mesh=FindMesh(Walker);
    if(!Mesh || !Mesh->GetSingleNodeInstance())return false;
    const FVector Feet=Mesh->GetComponentLocation();
    bool Fall=Speed>=305.;
    // Test the full fall, including changes in height, other pedestrians,
    // bollards and the river. A constrained fall becomes a standing flinch.
    FVector From=Feet;
    for(int J=1;Fall && J<=5;++J){
        FVector Target=Feet+Travel*(32.*J);
        Fall=GroundStep(Crowd,Walker,nullptr,From,Target,35.) && FMath::Abs(Target.Z-Feet.Z)<16.;
        From=Target;
    }
    for(int I=Layers.Num()-1;I>=0;--I){
        if(Layers[I].Subject.Get()!=Walker)continue;
        if(auto* Old=Layers[I].Mesh.Get())Old->UnregisterOnBoneTransformsFinalizedDelegate(Layers[I].Handle);
        Layers.RemoveAtSwap(I);
    }
    if(auto* R=FindResponse(Walker)){
        StopRunning(*R);
        R->Mode=EResponse::Return;
        R->Stop=R->StepAt=Now+(Fall?5.3:3.25);
        R->RecoilTime=R->Contact=-1.; R->Speed=0.;
    }
    Start(Mesh,Fall?EMove::Down:EMove::Hurt,Travel,Now,Driver);
    if(Now>=StartleAt){
        const FVector Target=Feet+FVector(0,0,122);
        FCollisionQueryParams Params(NAME_None,false,Walker);
        Params.AddIgnoredActor(Driver);
        double Best=510.*510.;
        USkeletalMeshComponent* Witness=nullptr;
        FVector Look=FVector::ZeroVector;
        for(const auto& Person:Crowd.Pedestrians){
            auto* A=Person.Get();
            if(!A || A==Walker || A->IsHidden() || A->ActorHasTag(FTownClock::Tag()))continue;
            const FVector Diff=Target-A->GetActorLocation();
            const double D=Diff.SizeSquared2D();
            if(D>=Best || D<75.*75. || (A->GetActorForwardVector()|Diff)<0.)continue;
            auto* Other=FindMesh(A);
            if(!Other)continue;
            const FVector Eyes=Other->GetComponentLocation()+FVector(0,0,151);
            if(FMath::Abs(Eyes.Z-Target.Z)>102. || W->LineTraceTestByChannel(Eyes,Target,ECC_Visibility,Params))continue;
            Best=D; Witness=Other; Look=Diff.GetSafeNormal2D();
        }
        if(Witness){Start(Witness,EMove::Flinch,Look,Now);StartleAt=Now+2.4;}
    }
    return true;
}

FResponse* SaveRoute(USkeletalMeshComponent* Mesh)
{
    auto* Person=Mesh->GetOwner();
    auto* Node=Mesh->GetSingleNodeInstance();
    if(!Node || !Node->GetCurrentAsset())return nullptr;
    auto* R=&Responses.AddDefaulted_GetRef();
    R->Actor=Person; R->Body=Mesh; R->Home=Person->GetActorLocation();
    R->Facing=Person->GetActorRotation();
    R->Height=FMath::Clamp(R->Home.Z-Mesh->GetComponentLocation().Z,0.,135.);
    R->Original=Node->GetCurrentAsset();
    R->Loop=Node->IsLooping(); R->Playing=Node->IsPlaying();
    R->Position=Node->GetCurrentTime(); R->Rate=Node->GetPlayRate();
    R->Trail.Reserve(96);
    R->Lead=Responses.Num()&1;
    R->Nerve=double((Person->GetUniqueID()*2654435761u)>>24)/255.;
    return R;
}

void Respond(USkeletalMeshComponent* Mesh,ASLRunner* Player,bool Group,bool Down,double Now,double Recovery,
             bool Witness=false)
{
    AActor* Person=Mesh->GetOwner();
    FResponse* R=FindResponse(Person);
    if(!R){
        // The nearest observers may run, but cannot occupy the four slots
        // reserved for a later direct hit and the victim's partner.
        if(Responses.Num()>=4 && (Witness || Responses.Num()>=8))return;
        R=SaveRoute(Mesh);
        if(!R)return;
    }else{
        // A hit interrupts both a wind-up and the open arm after a parry.
        for(int32 I=Layers.Num()-1;I>=0;--I){
            if(Layers[I].Subject.Get()!=Person ||
               (Layers[I].Move!=EMove::Swing && Layers[I].Move!=EMove::Deflect &&
                Layers[I].Move!=EMove::Flinch))continue;
            if(auto* Part=Layers[I].Mesh.Get())Part->UnregisterOnBoneTransformsFinalizedDelegate(Layers[I].Handle);
            Layers.RemoveAtSwap(I);
        }
    }
    if(Opponent.Get()!=Player){Opponent=Player;LastBlow=-20.;Evading=DefenceUntil=-1.;}
    R->Hazard.Reset();
    R->Mode=Down?EResponse::Return:Group?EResponse::Pursue:EResponse::Flee;
    R->LastSeen=Player->GetActorLocation();
    R->ReactionAt=R->PlanAt=Now;
    R->PivotUntil=Down?0.:Now+Recovery;
    R->RestUntil=0.;
    R->Escape=FVector::ZeroVector;
    R->LastMotion=R->Bypass=FVector::ZeroVector;
    R->BypassUntil=R->CheckHandAt=0.;
    R->LastDetour=-1.;
    R->SearchYaw=Person->GetActorRotation().Yaw;
    StopRunning(*R);
    R->RecoilLength=24.;R->Speed=0.;
    R->Visible=true; R->Saw=Now; R->LookAt=Now;
    R->Stop=R->StepAt=Now+Recovery; R->Until=R->Stop+(Group?18.:4.4+1.6*R->Nerve);
    R->SprintUntil=R->Stop+3.2;
    R->RecoilTime=-1.; R->Contact=-1.; R->Blocked=-1.; R->AttackAt=R->Stop+.16;
    Person->Tags.AddUnique(FTownClock::Tag());
}

// Resolve a threat at the actual strike beat, including a narrow miss.
// Hearing a hit can turn a nearby witness, but never through a closed wall.
// The two closest bystanders flee. Only the actual partner intervenes.
void AlertWitnesses(UWorld* W,ASLRunner* Player,const FResidentMotion& Crowd,double Now,
                    FVector Origin,FVector Facing,AActor* Victim,AActor* Partner)
{
    if(Now<StartleAt || Responses.Num()>=4)return;
    struct FNearby { AActor* Person; double Distance; };
    TArray<FNearby,TInlineAllocator<8>> Near;
    const double Radius=Victim?640.:230.;
    for(const auto& Candidate:Crowd.Pedestrians){
        auto* A=Candidate.Get();
        if(!A || A==Victim || A==Partner || A->IsHidden() || A->ActorHasTag(FTownClock::Tag()))continue;
        const FVector Delta=A->GetActorLocation()-Origin;
        if(FMath::Abs(Delta.Z)>198. || Delta.SizeSquared2D()>Radius*Radius)continue;
        const double Range=Delta.Size2D();
        // An empty swing is only threatening inside the forward arc.
        if(!Victim && (Delta|Facing)<.62*Range)continue;
        if((!Victim || Range>245.) && (Delta|A->GetActorForwardVector())>-.1*Range)continue;
        Near.Add({A,Range});
    }
    Near.Sort([](const FNearby& A,const FNearby& B){return A.Distance<B.Distance;});
    int Seen=0,Probes=0;
    for(const FNearby& Entry:Near){
        if(Seen>=2 || Responses.Num()>=4 || ++Probes>6)break;
        TInlineComponentArray<USkeletalMeshComponent*> Parts(Entry.Person);
        for(auto* M:Parts){
            if(!M->GetSkeletalMeshAsset() || !M->GetName().StartsWith(TEXT("VisualMesh")))continue;
            const FVector Eyes=M->GetComponentLocation()+FVector(0,0,151);
            if(!ClearSight(W,Entry.Person,Player,Eyes))break;
            const FVector Toward=(Origin-Eyes).GetSafeNormal2D();
            const double Wait=.22+.12*Entry.Distance/Radius;
            Respond(M,Player,false,false,Now,Wait,true);
            if(FindResponse(Entry.Person)){
                Start(M,EMove::Flinch,Toward,Now);
                ++Seen;
            }
            break;
        }
    }
    if(Seen)StartleAt=Now+1.25;
}

static void Resume(FResponse& R)
{
    StopRunning(R);
    auto* Person=R.Actor.Get();
    if(!Person)return;
    Person->Tags.Remove(FTownClock::Tag());
    Person->SetActorLocationAndRotation(R.Home,R.Facing,false);
    if(auto* Mesh=R.Body.Get()){
        if(auto* Node=Mesh->GetSingleNodeInstance()){
            if(R.Original.IsValid()){
                Node->SetAnimationAsset(R.Original.Get(),R.Loop,R.Rate);
                Node->SetRootMotionMode(ERootMotionMode::IgnoreRootMotion);
                Node->SetPosition(R.Position,false);
            }
            Node->SetPlaying(R.Playing);
        }
    }
}

static void Pace(FResponse& R,FResidentMotion& Crowd,double Speed)
{
    auto* Mesh=R.Body.Get();
    auto* Node=Mesh?Mesh->GetSingleNodeInstance():nullptr;
    if(!Node)return;
    if(Speed<1.)R.Speed=0.;
    if(Speed<302.)StopRunning(R);
    else if(!R.Running.IsValid()){
        const auto Stride=FOnBoneTransformsFinalizedMultiCast::FDelegate::CreateWeakLambda(Mesh,[Mesh](){
            auto* A=Mesh->GetOwner();
            if(A && !A->IsHidden() && A->ActorHasTag(FTownClock::Tag())){
                auto* Clip=Mesh->GetSingleNodeInstance();
                Pose(Mesh,EMove::Sprint,FVector::ZeroVector,Clip?Clip->GetPlayRate():1.);
            }
        });
        R.Running=Mesh->RegisterOnBoneTransformsFinalizedDelegate(Stride);
    }
    UAnimSequence* Source=Speed>1.?Crowd.Walk.Get():Crowd.Idle.Get();
    const float Rate=Speed>1.?float(FMath::Clamp(Speed/142.,.7,1.8)+FMath::Max(0.,Speed-256.)*.0016):1.f;
    if(Node->GetCurrentAsset()!=Source){
        Node->SetAnimationAsset(Source,true,Rate);
        Node->SetRootMotionMode(ERootMotionMode::IgnoreRootMotion);
    }else if(!FMath::IsNearlyEqual(Node->GetPlayRate(),Rate))Node->SetPlayRate(Rate);
    if(!Node->IsPlaying())Node->SetPlaying(true);
}

// Look roughly one third of a second ahead. Keep a clear heading instead of
// rediscovering a different side of the same bollard on each animation frame.
// The long probes only choose a bearing. The actual move is still swept in
// 14 cm substeps, including traffic, water and changes in floor height.
static FVector EscapeRoute(FResponse& R,const FResidentMotion& Crowd,AActor* A,ASLRunner* Player,
                           const FVector& Here,const FVector& Feet,double Now)
{
    FVector Away=(Here-R.LastSeen).GetSafeNormal2D();
    if(Away.IsNearlyZero())Away=R.Escape.IsNearlyZero()?A->GetActorForwardVector().GetSafeNormal2D():R.Escape;
    const bool Continuing=(Away|R.Escape)>.04;
    if(Continuing && Now<R.PlanAt)return R.Escape;
    R.PlanAt=Now+.23+.06*R.Nerve;
    const double Side=R.Nerve<.5?-1.:1.;
    const double Fan=R.Escape.IsNearlyZero()?(R.Nerve-.5)*34.:0.;
    auto Open=[&](FVector Bearing){
        FVector Ahead=Feet+Bearing*148.;
        return GroundStep(Crowd,A,Player,Feet,Ahead);
    };
    if(Continuing && Open(R.Escape))return R.Escape;
    for(double Angle:{Fan,Side*36.,-Side*36.,Side*64.,-Side*64.,Side*85.,-Side*85.}){
        const FVector Bearing=Away.RotateAngleAxis(Angle,FVector::UpVector);
        if(Continuing && (R.Escape|Bearing)>.999)continue;
        if(Open(Bearing))return R.Escape=Bearing;
    }
    // A stair or sloping pavement may exceed the long probe's height
    // tolerance even though its individual footfalls are all traversable.
    return R.Escape=Away;
}

// The tap has the original short riposte window. Holding N after that
// window absorbs one frontal blow, then requires a fresh press and recovery.
void ClearGuardPose()
{
    for(int32 I=Layers.Num()-1;I>=0;--I){
        if(Layers[I].Move!=EMove::Brace && Layers[I].Move!=EMove::Parry)continue;
        if(auto* M=Layers[I].Mesh.Get())M->UnregisterOnBoneTransformsFinalizedDelegate(Layers[I].Handle);
        Layers.RemoveAtSwap(I);
    }
}

void LowerGuard()
{
    ParryAt=-1.;
    if(Braced)ClearGuardPose();
    Braced=false;
}

void ReleaseGuard(ASLRunner* Player,double Now)
{
    const bool Held=Braced;
    LowerGuard();
    if(!Held)return;
    // Reuse the final 160 ms of the parry pose to lower both forearms.
    Start(Player->GetMesh(),EMove::Parry,FVector::ZeroVector,Now-.30,Player);
    Next=FMath::Max(Next,Now+.16);
}

void UpdateGuard(APlayerController* PC,ASLRunner* Player,double Now,bool Active)
{
    if(ParryAt<0.)return;
    if(!Active || !PC || Player->bMap || Player->bPhone || Player->bJoinAddress || Player->Pocket.bOut ||
       Player->bIsCrouched || !Player->GetCharacterMovement()->IsMovingOnGround() ||
       Player->GetVelocity().Size2D()>385.){
        LowerGuard();return;
    }
    // Shared counter cooldown exceeds the late-hit window. At most one
    // strike can be due. Resolve it before this frame ages out the guard.
    double GuardTime=Now;
    for(const FResponse& Other:Responses){
        if(Other.Contact>=0. && Other.Contact<=Now && Now-Other.Contact<=.15)
            GuardTime=FMath::Min(GuardTime,Other.Contact);
    }
    const double Age=GuardTime-ParryAt;
    const bool ReleasedAfter=GuardTime<Now && PC->WasInputKeyJustReleased(EKeys::N);
    if(Age>1.04 || (Age>.30 && !PC->IsInputKeyDown(EKeys::N) && !ReleasedAfter)){
        ReleaseGuard(Player,Now);return;
    }
    // Idle movement normally leaves the torso facing the last walking
    // direction. Let the camera steer the guard, without snapping to a rival.
    if(Player->GetVelocity().SizeSquared2D()<25.*25.){
        const FRotator View(0,PC->GetControlRotation().Yaw,0);
        const float Dt=float(FMath::Clamp(double(Player->GetWorld()->GetDeltaSeconds())-(Now-GuardTime),0.,.05));
        Player->SetActorRotation(FMath::RInterpConstantTo(Player->GetActorRotation(),View,Dt,305.f));
    }
    if(Age<=.30)return;
    if(!Braced){
        ClearGuardPose();
        Start(Player->GetMesh(),EMove::Brace,FVector::ZeroVector,Now,Player);
        Braced=true;
    }
    Next=FMath::Max(Next,Now+.17);
    NextParry=FMath::Max(NextParry,Now+.72);
}

void TrySlip(APlayerController* PC,ASLRunner* Player,const FResidentMotion& Crowd,double Now)
{
    if(Player->bInRiver || Player->bSeated || Player->bPhone ||
       Player->bMap || Player->bJoinAddress || Player->bIsCrouched || Player->Pocket.bOut ||
       !Player->GetCharacterMovement()->IsMovingOnGround()){
        DefenceUntil=-1.;return;
    }
    const bool GuardKey=PC->WasInputKeyJustPressed(EKeys::N);
    const bool Fresh=GuardKey || PC->WasInputKeyJustPressed(EKeys::U) ||
        PC->WasInputKeyJustPressed(EKeys::MiddleMouseButton);
    if(!Fresh){
        if(PC->WasInputKeyJustPressed(EKeys::LeftMouseButton))DefenceUntil=-1.;
        if(Now>DefenceUntil || Now<Next)return;
    }
    const bool Threat=Responses.ContainsByPredicate([Now](const FResponse& R){
        return R.Mode==EResponse::Pursue && R.Visible && Now-R.Saw<.35;
    });
    DefenceUntil=-1.;
    if(!Threat)return;
    if(Fresh){
        DefenceGuard=GuardKey;
        DefenceSide=PC->IsInputKeyDown(EKeys::A)?-1:PC->IsInputKeyDown(EKeys::D)?1:0;
        if(Now<Next){
            // Remember one intention during the last 120 ms of our own
            // swing. It grants no protection until it is actually executed.
            if(Attacker.Get()==Player && Next<=SwingEnd && Next-Now<=.12 &&
               Next>=(GuardKey?NextParry:NextSlip)){
                DefenceUntil=Next+.09;
                ChainUntil=-1.;
            }
            return;
        }
    }
    if(DefenceGuard){
        if(Now<NextParry || Player->GetVelocity().Size2D()>385.)return;
        Start(Player->GetMesh(),EMove::Parry,FVector::ZeroVector,Now,Player);
        ParryAt=Now; NextParry=Now+.92; Next=Now+.46;
        ChainUntil=SwingEnd=-1.;
        return;
    }
    if(Now<NextSlip)return;
    const int32 Chosen=DefenceSide;
    int32 Side=Chosen?Chosen:-SlipSide;
    FVector Across=FRotator(0,PC->GetControlRotation().Yaw+90.,0).Vector()*double(Side);
    const auto* Capsule=Player->GetCapsuleComponent();
    auto OpenSide=[&](){
        FVector A=Player->GetActorLocation()-FVector(0,0,Capsule->GetScaledCapsuleHalfHeight());
        for(int32 I=0;I<3;++I){
            FVector B=A+Across*31.;
            if(!GroundStep(Crowd,Player,Player,A,B,Capsule->GetScaledCapsuleRadius()))return false;
            A=B;
        }
        return true;
    };
    if(!OpenSide()){
        if(Chosen)return;
        Across=-Across;Side=-Side;
        if(!OpenSide())return;
    }
    // CharacterMovement resolves the real displacement against its own capsule.
    Player->GetCharacterMovement()->Velocity=Across*714.;
    Start(Player->GetMesh(),EMove::Slip,Across,Now);
    ChainUntil=SwingEnd=ParryAt=-1.;
    RiposteOpen=-1.;
    SlipSide=Side; Evading=Now+.28; NextSlip=Now+1.02; Next=Now+.42;
}

void ClearPlayerPose(ASLRunner* Player)
{
    LowerGuard();
    for(int32 I=Layers.Num()-1;I>=0;--I){
        if(Layers[I].Subject.Get()!=Player)continue;
        if(auto* Mesh=Layers[I].Mesh.Get())Mesh->UnregisterOnBoneTransformsFinalizedDelegate(Layers[I].Handle);
        Layers.RemoveAtSwap(I);
    }
}

void TakeBlow(ASLRunner* Player,FVector Away,double Now,const FResidentMotion& Crowd)
{
    // The hospital grace period also covers the hit animation and the
    // two-hit timer. CounterHit alone would only suppress displacement.
    if(IncidentState.Victim.Get()==Player && Now<IncidentState.Grace)return;
    ClearPlayerPose(Player);
    const bool Knockout=Now-LastBlow<5.;
    LastBlow=Knockout?-20.:Now;
    DefenceUntil=-1.;
    RiposteOpen=-1.; Impact=ChainUntil=SwingEnd=ParryAt=-1.; Next=Now+(Knockout?2.25:.54);
    Player->PlayContactSound(Player->GetActorLocation()+FVector(0,0,38),Knockout?2:0);
    EMove Reaction=EMove::Stagger;
    FVector Fall=Away;
    if(Knockout){
        // Face the impact normally. At a parapet fall along it, or fold in
        // place if neither side has floor and headroom for the full body.
        Reaction=EMove::Fold;
        for(double Angle:{0.,57.,-57.,98.,-98.}){
            const FVector Dir=Away.RotateAngleAxis(Angle,FVector::UpVector);
            FVector Feet=Player->GetActorLocation()-FVector(0,0,Player->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
            const double Z=Feet.Z;
            bool Clear=true;
            for(int32 K=0;K<5;++K){
                FVector At=Feet+Dir*29.;
                if(!GroundStep(Crowd,Player,Player,Feet,At) || FMath::Abs(At.Z-Z)>18.){Clear=false;break;}
                Feet=At;
            }
            if(Clear){Reaction=EMove::Down; Fall=Dir;break;}
        }
    }
    Start(Player->GetMesh(),Reaction,Fall,Now,Player);
    CounterHit(Player,Away,Knockout);
}

#include "SLStreetSafety.inl"

void Encounter(UWorld* W,APlayerController* PC,ASLRunner* Player,FResidentMotion& Crowd,double Now,bool Explore)
{
    if(Explore && Player)WatchRoad(W,Player,Crowd,Now);
    if(Responses.IsEmpty()){DefenceUntil=-1.;LowerGuard();return;}
    auto Active=[&](){
        return Explore && Player && Player==Opponent.Get() && !Player->IsHidden() &&
               !Player->ActorHasTag(TEXT("SLMounted")) && !Player->ActorHasTag(TEXT("SLKnockedOut")) &&
               !Player->ActorHasTag(TEXT("SL.TramPassenger")) && !Player->bInRiver && !Player->bSeated;
    };
    UpdateGuard(PC,Player,Now,Active());
    if(!Active()){LastBlow=-20.; ParryAt=Evading=DefenceUntil=-1.;}
    for(int32 I=Responses.Num()-1;I>=0;--I){
        FResponse& R=Responses[I];
        auto* A=R.Actor.Get();
        auto* Body=R.Body.Get();
        if(!A || !Body || A->IsHidden()){
            Resume(R); Responses.RemoveAtSwap(I); continue;
        }
        const FVector Here=A->GetActorLocation();
        const FVector Feet=Here-FVector(0,0,R.Height);
        const FVector Eyes=Feet+FVector(0,0,151);
        const FVector Chest=Feet+FVector(0,0,123);
        const FVector ToPlayer=Player?Player->GetActorLocation()-Here:FVector::ZeroVector;
        const double Range=ToPlayer.Size2D();
        if(R.Mode==EResponse::ClearLane){
            if(Explore && StepAside(R,Crowd,Player,A,Now,Here,Feet))continue;
            R.Mode=EResponse::Return;
            UE_LOG(LogTemp,Verbose,TEXT("SL_LANE return=%u moved_cm=%.1f seconds=%.2f"),
                A->GetUniqueID(),FVector::Dist2D(Here,R.Home),Now-R.ReactionAt);
            R.Hazard.Reset();
            R.StepAt=Now;
        }
        const bool ActiveNow=Active() && Range<2950. && FMath::Abs(ToPlayer.Z)<220.;
        const bool Chasing=R.Mode==EResponse::Pursue;
        if(!ActiveNow || Now>=R.Until || R.Trail.Num()>=448){
            if(ActiveNow && R.Mode==EResponse::Flee && Now>=R.Until && Range>525.)
                R.RestUntil=Now+1.35+1.4*R.Nerve;
            R.Mode=EResponse::Return; R.Contact=-1.;
        }else if(R.Mode==EResponse::Flee && Now>=R.LookAt){
            // A fleeing pedestrian can see the attacker cut across the
            // escape route. Do not track someone behind them through a wall.
            R.LookAt=Now+.26;
            if(Range<535. && (Range<120. || (A->GetActorForwardVector()|ToPlayer)>.14*Range) &&
               ClearSight(W,A,Player,Eyes)){
                R.LastSeen=Player->GetActorLocation();
                if((R.Escape|ToPlayer)>0.)R.PlanAt=R.BypassUntil=0.;
            }
        }else if(Chasing){
            if(Now>=R.LookAt){
                R.LookAt=Now+.12;
                const bool InView=Range<95. || (A->GetActorForwardVector()|ToPlayer)>.17*Range;
                const bool Seen=InView && ClearSight(W,A,Player,Eyes);
                if(R.Visible && !Seen){
                    R.SearchYaw=R.LastMotion.SizeSquared2D()>120.*120.?
                        R.LastMotion.Rotation().Yaw:(R.LastSeen-Here).Rotation().Yaw;
                    R.ClosestSighting=FVector::Dist2D(Here,R.LastSeen);
                    R.SearchUntil=R.Saw+2.25;
                    R.ReachedSighting=false;
                }else if(!Seen && !R.ReachedSighting){
                    // Reward progress towards the last observed position.
                    // Pacing along a wall cannot keep a pursuit alive.
                    const double Gap=FVector::Dist2D(Here,R.LastSeen);
                    if(Gap+28.<R.ClosestSighting){
                        R.ClosestSighting=Gap;
                        R.SearchUntil=FMath::Max(R.SearchUntil,Now+1.18);
                    }
                }
                if(Seen)R.LastMotion=Player->GetVelocity().GetClampedToMaxSize2D(540.);
                R.Visible=Seen;
                if(R.Visible){R.Saw=Now; R.LastSeen=Player->GetActorLocation();}
            }
            if(Now-R.Saw>2.25 && (Now>=R.SearchUntil || Now-R.Saw>4.25)){
                R.Mode=EResponse::Return; R.Contact=-1.;
            }
        }
        if(R.Contact>=0. && Now>=R.Contact){
            // Strike towards the old aim, never snap onto a sidestepping player.
            const double ContactTime=R.Contact, Late=Now-ContactTime;
            R.Contact=-1.;
            const FVector Face=A->GetActorForwardVector();
            const double Miss=Face.X*ToPlayer.Y-Face.Y*ToPlayer.X;
            if(ActiveNow && Late<=.15 && ContactTime>=Evading && Range<132. && (ToPlayer|Face)>.76*Range &&
               FMath::Abs(Miss)<46. && FMath::Abs(Feet.Z+90.-Player->GetActorLocation().Z)<62. &&
               ClearSight(W,A,Player,Eyes) &&
               ClearPunch(Crowd,A,Player,Chest,Player->GetActorLocation()+FVector(0,0,33))){
                const double GuardAge=ContactTime-ParryAt;
                const bool Frontal=(Player->GetActorForwardVector() | -ToPlayer.GetSafeNormal2D())>.55;
                const bool Timed=ParryAt>=0. && GuardAge>=.065 && GuardAge<=.30;
                const bool Defended=Frontal && (Timed || Braced) && !Player->bPhone && !Player->bMap &&
                    Player->GetCharacterMovement()->IsMovingOnGround();
#if UE_BUILD_DEVELOPMENT
                // Record the guard before release or recoil changes its state.
                // A miss, interrupted wind-up or late frame never enters this branch.
                const bool Grace=IncidentState.Victim.Get()==Player && Now<IncidentState.Grace;
                const TCHAR* Result=Defended?(Braced?TEXT("block"):TEXT("parry")):
                    Grace?TEXT("grace"):TEXT("hit");
                UE_LOG(LogTemp,Display,TEXT("SL_GUARD time=%.3f attacker=%u range_cm=%.1f late_ms=%.1f guard_ms=%.1f body_yaw=%.1f view_yaw=%.1f bearing_yaw=%.1f frontal=%d braced=%d result=%s"),
                    Now,A->GetUniqueID(),Range,Late*1000.,ParryAt<0.?-1.:GuardAge*1000.,
                    Player->GetActorRotation().Yaw,PC?PC->GetControlRotation().Yaw:Player->GetActorRotation().Yaw,
                    (-ToPlayer).Rotation().Yaw,int32(Frontal),int32(Braced),Result);
#endif
                if(Defended){
                    // A deflected arm must stop extending through the guard.
                    for(int32 J=Layers.Num()-1;J>=0;--J){
                        if(Layers[J].Move!=EMove::Swing || Layers[J].Subject.Get()!=A)continue;
                        if(auto* Part=Layers[J].Mesh.Get())Part->UnregisterOnBoneTransformsFinalizedDelegate(Layers[J].Handle);
                        Layers.RemoveAtSwap(J);
                    }
                    if(Braced){
                        ReleaseGuard(Player,Now);
                        R.AttackAt=Now+1.45;
                        R.RecoilLength=FMath::Clamp(114.-Range,0.,8.);
                        R.RecoilTime=Now; R.RecoilDone=0.; R.RecoilDir=-Face;
                        Next=FMath::Max(Next,Now+.35);
                        Player->PlayContactSound(Eyes,0);
                        Player->ClientNotice(TEXT("Geblockt   ·   Deckung gelöst"));
                        continue;
                    }
                    ParryAt=-1.; R.AttackAt=Now+2.15;
                    // A buffered counter needs the guard cooldown, one swing
                    // beat and frame rounding before the player's fist lands.
                    Start(Body,EMove::Deflect,FVector::ZeroVector,Now,Player,R.Lead);
                    R.Stop=R.StepAt=Now+DeflectSeconds;
                    R.RecoilLength=FMath::Clamp(123.-Range,0.,16.);
                    R.RecoilTime=Now; R.RecoilDone=0.; R.RecoilDir=-Face;
                    Next=FMath::Max(Next,Now+.29);
                    Attacker=Player; RiposteOpen=Next+.09;
                    NextCounter=FMath::Max(NextCounter,Now+1.08);
                    Player->PlayContactSound(Eyes,0);
                    Player->ClientNotice(TEXT("Pariert   ·   Linksklick für Konter"));
                }else TakeBlow(Player,ToPlayer.GetSafeNormal2D(),Now,Crowd);
            }
        }
        // Test the full body, street traffic and support at each recoil step.
        if(R.RecoilTime>=0. && Now<R.Stop && ActiveNow){
            const double U=FMath::Clamp((Now-R.RecoilTime)/.19,0.,1.);
            const double Desired=R.RecoilLength*U*(2.-U);
            FVector At=Feet;
            while(Desired-R.RecoilDone>.001){
                const double StepCm=FMath::Min(8.,Desired-R.RecoilDone);
                FVector Target=At+R.RecoilDir*StepCm;
                if(!GroundStep(Crowd,A,Player,At,Target)){R.RecoilTime=-1.; break;}
                if(R.RecoilDone==0. && (R.Trail.IsEmpty() || !R.Trail.Last().Equals(Here,.25)))
                    R.Trail.Add(Here);
                At=Target; R.RecoilDone+=StepCm;
            }
            if(!At.Equals(Feet,.001))A->SetActorLocation(At+FVector(0,0,R.Height),false);
            if(U>=1.)R.RecoilTime=-1.;
        }
        // Transfer weight and turn during recovery. Face the last observed
        // position, never the current position of an occluded attacker.
        if(Now<R.PivotUntil && Now>R.ReactionAt+.125 && R.Mode!=EResponse::Return){
            const FVector Heading=R.Mode==EResponse::Flee?
                EscapeRoute(R,Crowd,A,Player,Here,Feet,Now):(R.LastSeen-Here).GetSafeNormal2D();
            if(!Heading.IsNearlyZero())
                A->SetActorRotation(FMath::RInterpConstantTo(A->GetActorRotation(),Heading.Rotation(),
                                    FMath::Min(.065f,W->GetDeltaSeconds()),525.f));
        }
        if(Now<R.Stop || Now<R.StepAt+.016)continue;
        const double Dt=FMath::Min(.054,Now-R.StepAt);
        R.StepAt=Now;
        const bool Pursue=R.Mode==EResponse::Pursue;
        const bool Return=R.Mode==EResponse::Return;
        if(Return && ActiveNow && Now<R.RestUntil){
            Pace(R,Crowd,0.);
            A->SetActorRotation(FMath::RInterpConstantTo(A->GetActorRotation(),(R.LastSeen-Here).Rotation(),
                                                         float(Dt),175.f));
            continue;
        }
        if(Return && Range>6600. && Player && FVector::DistSquared2D(Player->GetActorLocation(),R.Home)>6600.*6600.){
            Resume(R); Responses.RemoveAtSwap(I); continue;
        }
        if(Return && R.Trail.IsEmpty() && FVector::DistSquared2D(Here,R.Home)<.25){
            const FRotator Turn=FMath::RInterpConstantTo(A->GetActorRotation(),R.Facing,float(Dt),315.f);
            if(!Turn.Equals(R.Facing,2.)){
                A->SetActorRotation(Turn); Pace(R,Crowd,0.);continue;
            }
            Resume(R); Responses.RemoveAtSwap(I); continue;
        }

        FVector Goal=R.LastSeen;
        if(Return)Goal=R.Trail.IsEmpty()?R.Home:R.Trail.Last();
        else if(!Pursue)Goal=Here+EscapeRoute(R,Crowd,A,Player,Here,Feet,Now)*440.;
        // A short continuation around a corner uses the last *observed*
        // velocity. It cannot follow a hidden player who turns or stops.
        else if(!R.Visible){
            // Going straight to the predicted point cuts across the inside
            // wall of a bend. Reach the known opening first, then look beyond.
            if(FVector::DistSquared2D(Here,R.LastSeen)<=82.*82.)R.ReachedSighting=true;
            if(R.ReachedSighting)
                Goal+=FVector(R.LastMotion.X,R.LastMotion.Y,0.)*FMath::Clamp(Now-R.Saw,0.,.24);
        }
        // Lead only a visible target. Never lead an actual punch.
        if(Pursue && R.Visible && Range>125.){
            const double Blend=FMath::Clamp((Range-125.)/155.,0.,1.);
            Goal+=FVector(R.LastMotion.X,R.LastMotion.Y,0.)*(.16*Blend);
        }
        // Keep the nearer partner on the direct line. The rear one sidesteps
        // until the player can see both wind-ups, including at striking range.
        // Stay on the existing side. Only break an exact tie by actor identity.
        const FVector Forward=ToPlayer.GetSafeNormal2D();
        FVector Flank=FVector::ZeroVector;
        bool CanSwap=false;
        if(Pursue && R.Visible && Range<360.){
            if(const auto* Mate=FindResponse(Companions.FindRef(A).Get());
               Mate && Mate->Mode==EResponse::Pursue && Mate->Visible && Mate->Actor.IsValid() &&
               !Mate->Actor->IsHidden() && Now<Mate->Until){
                const FVector Other=Player->GetActorLocation()-Mate->Actor->GetActorLocation();
                const double Gap=Range-Other.Size2D();
                const bool Second=A->GetUniqueID()>Mate->Actor->GetUniqueID();
                if((Gap>0. || (Gap==0. && Second)) && (Forward|Other.GetSafeNormal2D())>.54){
                    const FVector Across=FVector::UpVector^Forward;
                    const double Offset=Other|Across;
                    Flank=Across*(FMath::Abs(Offset)>.01?FMath::Sign(Offset):(Second?1.:-1.));
                    CanSwap=FMath::Abs(Offset)<12.;
                    // Approach diagonally from a distance. Beside the partner
                    // travel tangentially to avoid walking through their body.
                    Goal=Here+Flank*108.+Forward*FMath::Clamp(Gap-84.,0.,128.);
                }
            }
        }
        const bool Spreading=!Flank.IsNearlyZero();
        // When the two origins coincide there is no forward unit vector.
        // Take one separating step before aiming instead of waiting for
        // the player to move outside the resident's capsule.
        const bool Separate=Pursue && R.Visible && !Spreading && Range<72.;
        if(Separate)Goal=Here-(Forward.IsNearlyZero()?A->GetActorForwardVector():Forward)*(84.-Range);
        const bool Following=!Return && Now<R.BypassUntil;
        const FVector Dir=Pursue && R.Visible && Range<=125. && !Spreading && !Separate?
            Forward:(Goal-Here).GetSafeNormal2D();
        const FVector LookDir=Spreading || Separate?Forward:Following && !Pursue?R.Bypass:Dir;
        const FRotator Aim=LookDir.IsNearlyZero()?A->GetActorRotation():LookDir.Rotation();
        const FRotator Turn=FMath::RInterpConstantTo(A->GetActorRotation(),Aim,float(Dt),Pursue?485.f:385.f);
        bool BehindCover=false;
        if(Pursue && R.Visible && Range<=109. && !Spreading && !Separate){
            BehindCover=Now<R.CheckHandAt;
            if(!BehindCover && Now>=NextCounter && Now>=R.AttackAt && (Turn.Vector()|Dir)>.97){
                if(ClearSight(W,A,Player,Eyes) &&
                   ClearPunch(Crowd,A,Player,Chest,Player->GetActorLocation()+FVector(0,0,33))){
                    R.Lead=1-R.Lead;
                    R.LastDetour=-1.;
                    const double WindUp=R.Lead?.33:.38;
                    Start(Body,EMove::Swing,Dir,Now,Player,R.Lead,WindUp);
                    Player->FrameMelee(1.35);
                    R.Contact=Now+WindUp; R.Stop=R.StepAt=Now+ResidentSwingSeconds;
                    NextCounter=Now+1.01; R.AttackAt=Now+1.72;
                }else{
                    BehindCover=true;
                    R.CheckHandAt=Now+.16;
                }
            }
            if(!BehindCover){
                R.BypassUntil=0.; R.Blocked=-1.;
                A->SetActorRotation(Turn); Pace(R,Crowd,0.); continue;
            }
        }
        if(Pursue && !R.Visible && FVector::DistSquared2D(Here,Goal)<68.*68.){
            // Search around the previous bearing without tracking through walls.
            const double ScanPhase=FMath::Fmod(Now-R.Saw,1.2)/1.2;
            const double Sweep=(R.Lead?1.:-1.)*54.*FMath::Sin(2.*UE_DOUBLE_PI*ScanPhase);
            A->SetActorRotation(FMath::RInterpConstantTo(A->GetActorRotation(),
                FRotator(0,R.SearchYaw+Sweep,0),float(Dt),270.f));
            Pace(R,Crowd,0.); continue;
        }
        if((Turn.Vector()|LookDir)<.70 && !LookDir.IsNearlyZero()){
            A->SetActorRotation(Turn); Pace(R,Crowd,0.);continue;
        }
        // Burst out of a confrontation, settle into a run, brake before
        // striking. A lost target only warrants a jog to the last sighting.
        double TargetSpeed=Return?185.:Pursue?279.:435.;
        if(Pursue && R.Visible && !Spreading){
            const double Sprint=Now<R.SprintUntil?715.:560.;
            TargetSpeed=FMath::Lerp(205.,Sprint,FMath::SmoothStep(121.,392.,Range));
        }
        if(!Pursue && !Return){
            const double Settle=FMath::SmoothStep(R.Until-.92,R.Until,Now);
            TargetSpeed=(TargetSpeed+R.Nerve*108.)*(1.-.86*Settle);
        }
        if(Following || BehindCover)TargetSpeed=FMath::Min(TargetSpeed,240.);
        R.Speed=FMath::Min(TargetSpeed,R.Speed+Dt*1470.);
        const double Speed=R.Speed;
        const double Step=FMath::Min(Speed*Dt,FVector::Dist2D(Goal,Here));
        const double Side=R.Lead?1.:-1.;
        bool Advanced=false;
        // A head-on wall defeats both forward diagonals. Only then sample
        // its tangent and keep the chosen world direction for a few strides.
        // A moving obstruction without a surface normal uses the same fallback.
        const int32 Direct=Return?1:(Following || BehindCover?0:3);
        const int32 Trials=Return || Following?1:Direct+2;
        FVector Tangent=R.Bypass, Clearance=FVector::ZeroVector;
        for(int32 Try=0;Try<Trials;++Try){
            FVector Along=Dir;
            if(Try>=Direct){
                if(Try==Direct && !Following){
                    // A low fence can leave the target in sight indefinitely.
                    // Count real progress, not footsteps along the same rail.
                    if(Pursue && R.Visible && !Spreading){
                        if(R.LastDetour<0. || Now-R.LastDetour>1.1 || Range+42.<R.BestGap ||
                           FVector::DistSquared2D(R.LastSeen,R.DetourGoal)>150.*150.){
                            R.DetourStart=Now; R.BestGap=Range; R.DetourGoal=R.LastSeen;
                        }else if(Now-R.DetourStart>3.2){
                            R.Mode=EResponse::Return;
                            break;
                        }
                        R.LastDetour=Now;
                    }
                    Tangent=(FVector::UpVector^Dir)*Side;
                    FCollisionQueryParams Query(NAME_None,false,A);
                    Query.AddIgnoredActor(Player);
                    FHitResult Wall;
                    const FVector Lift(0,0,95);
                    if(W->SweepSingleByChannel(Wall,Feet+Lift,Feet+Lift+Dir*86.,FQuat::Identity,
                        ECC_Pawn,FCollisionShape::MakeCapsule(32.f,79.f),Query)){
                        const FVector Normal=Wall.ImpactNormal.GetSafeNormal2D();
                        if(!Normal.IsNearlyZero()){
                            FVector Slide=FVector::UpVector^Normal;
                            if((Slide|Tangent)<0.)Slide=-Slide;
                            Tangent=Slide;
                            Clearance=Normal*.055;
                        }
                    }
                    if(Now<R.BypassUntil+.85 && (Tangent|R.Bypass)<0.)Tangent=-Tangent;
                    // A clear first step can still lead straight into a post.
                    // Probe only on a new detour, and the far side only if
                    // blocked. Full foot, crowd and traffic checks follow.
                    auto OpenSide=[&](const FVector& Axis){
                        const FVector End=Feet+Lift+(Axis+Clearance).GetSafeNormal2D()*70.;
                        return !W->SweepTestByChannel(Feet+Lift,End,FQuat::Identity,
                            ECC_Pawn,FCollisionShape::MakeCapsule(32.f,79.f),Query);
                    };
                    if(!OpenSide(Tangent) && OpenSide(-Tangent))Tangent=-Tangent;
                }
                Along=((Try==Direct?Tangent:-Tangent)+Clearance).GetSafeNormal2D();
            }else if(Try && Spreading){
                if(Try==1)Along=(Flank-Forward*.38).GetSafeNormal2D();
                else if(CanSwap)Along=-Flank;
                else continue;
            }else if(Try)Along=Dir.RotateAngleAxis(Try==1?Side*42.:-Side*54.,FVector::UpVector);
            // Keep probes under one foot-width even in a low-FPS sprint.
            // Commit nothing until all substeps have valid support.
            FVector Landing=Feet;
            const int Samples=FMath::Max(1,FMath::CeilToInt(Step/14.));
            bool Safe=true;
            for(int K=1;K<=Samples;++K){
                FVector Candidate=Landing+Along*(Step/Samples);
                if(!GroundStep(Crowd,A,Player,Landing,Candidate)){Safe=false;break;}
                Landing=Candidate;
            }
            if(!Safe)continue;
            if(!Return && !Pursue && Try>0){
                R.Escape=Along;
                R.PlanAt=Now+.26;
            }
            if(Try>=Direct && !Following){
                R.Bypass=Along;
                R.BypassUntil=Now+.36;
            }
            if(!Return && (R.Trail.IsEmpty() || FVector::DistSquared2D(Here,R.Trail.Last())>28.*28. ||
                           ((Here-R.Trail.Last()).GetSafeNormal2D()|Along)<.985))
                R.Trail.Add(Here);
            if(Return && !R.Trail.IsEmpty() && FVector::DistSquared2D(Landing,Goal)<.25)R.Trail.Pop(EAllowShrinking::No);
            const FRotator Look=Try && !Spreading?FMath::RInterpConstantTo(Turn,Along.Rotation(),float(Dt),320.f):Turn;
            A->SetActorLocationAndRotation(Landing+FVector(0,0,R.Height),Look,false);
            Pace(R,Crowd,Speed); R.Blocked=-1.; Advanced=true; break;
        }
        if(Advanced)continue;
        Pace(R,Crowd,0.);
        R.BypassUntil=0.;
        R.StepAt=Now+.075;
        if(R.Blocked<0.)R.Blocked=Now;
        if(Now-R.Blocked>(Pursue?1.25:.65))R.Mode=EResponse::Return;
        if(Return && Now-R.Blocked>.85){
            // A blocked return should not re-run expensive sweeps every frame.
            R.StepAt=Now+.16;
            // A parked pedestrian may now occupy a breadcrumb. Only skip
            // it if every footfall up to the previous one is still legal.
            if(R.Trail.Num()>1){
                const FVector Back=R.Trail[R.Trail.Num()-2]-FVector(0,0,R.Height);
                const double Distance=FVector::Dist2D(Feet,Back);
                if(Distance>1. && Distance<=84.){
                    const int32 Count=FMath::CeilToInt(Distance/14.);
                    FVector At=Feet;
                    for(int32 J=1;J<=Count;++J){
                        FVector NextFoot=FMath::Lerp(Feet,Back,double(J)/Count);
                        if(!GroundStep(Crowd,A,Player,At,NextFoot))break;
                        At=NextFoot;
                        if(J==Count && FMath::Abs(At.Z-Back.Z)<2.)R.Trail.Pop(EAllowShrinking::No);
                    }
                }
            }
            if(!Player || (Range>5200. && FVector::DistSquared2D(Player->GetActorLocation(),R.Home)>5200.*5200.)){
                Resume(R); Responses.RemoveAtSwap(I);
            }
        }
    }
    // An input sampled now cannot undo an earlier impact in this frame.
    // A hit sets Next first. A missed swing still allows an immediate dodge.
    if(Active())TrySlip(PC,Player,Crowd,Now);
}
