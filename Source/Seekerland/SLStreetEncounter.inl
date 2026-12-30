// Included in FTownAction. Active only in standalone exploration. Keep the
// route clock suspended until the resident physically walks back to the pause.
enum class EResponse : uint8 { Flee, Pursue, Return };
struct FResponse
{
    TWeakObjectPtr<AActor> Actor;
    TWeakObjectPtr<USkeletalMeshComponent> Body;
    TWeakObjectPtr<UAnimationAsset> Original;
    FDelegateHandle Running;
    FVector Home=FVector::ZeroVector, LastSeen=FVector::ZeroVector;
    FRotator Facing=FRotator::ZeroRotator;
    TArray<FVector> Trail;
    EResponse Mode=EResponse::Flee;
    double Height=0., Stop=0., Until=0., Saw=0., LookAt=0., StepAt=0., Blocked=-1.;
    double Contact=-1., AttackAt=0.;
    double RecoilTime=-1., RecoilDone=0., RecoilLength=24.;
    double SearchYaw=0., SprintUntil=0., Speed=0.;
    FVector RecoilDir=FVector::ZeroVector;
    float Position=0.f, Rate=1.f;
    bool Loop=false, Playing=false, Visible=false;
    int32 Lead=0;
};
TArray<FResponse> Responses;
TMap<TWeakObjectPtr<AActor>,TWeakObjectPtr<AActor>> Companions;
TWeakObjectPtr<ASLRunner> Opponent;
double NextCounter=0., NextSlip=0., Evading=-1., LastBlow=-20.;
int32 SlipSide=1;
double ChainUntil=-1., SwingEnd=-1., ParryAt=-1., NextParry=0.;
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

// The visual child has collision disabled. Use a body volume in addition to
// floor support, with separate checks for other visual actors and live traffic.
static bool LaneFree(const FResidentMotion& Crowd,AActor* Self,ASLRunner* Player,
                     FVector A,FVector B,double Radius)
{
    auto Crowded=[&](FVector Other,double Sum){
        if(Other.Z<A.Z-85. || Other.Z>A.Z+163.)return false;
        const FVector Segment(B.X-A.X,B.Y-A.Y,0);
        const FVector Initial(A.X-Other.X,A.Y-Other.Y,0);
        if((Initial|Segment)>0.)return false; // already overlapping and moving apart
        const double U=FMath::Clamp(-(Initial|Segment)/FMath::Max(.001,Segment.SizeSquared()),0.,1.);
        return (Initial+Segment*U).SizeSquared()<Sum*Sum;
    };
    if(Player && Player!=Self && Crowded(Player->GetActorLocation(),Radius+40.))return false;
    for(const auto& Item:Crowd.Pedestrians){
        const AActor* Other=Item.Get();
        if(Other && Other!=Self && !Other->IsHidden() && Crowded(Other->GetActorLocation(),Radius+35.))return false;
    }
    const auto& Roads=SLLanes::Ride::Session(Self->GetWorld());
    for(const auto& Car:Roads.Traffic)
        if(SLLanes::Ride::Touch(Car,A,FVector::ForwardVector,FVector(Radius+5.,Radius+5.,88.),
                               Car.Velocity*.18-(B-A)))return false;
    return true;
}

static bool GroundStep(const FResidentMotion& Crowd,AActor* Self,ASLRunner* Player,
                       FVector A,FVector& B,double Radius=32.)
{
    if(!LaneFree(Crowd,Self,Player,A,B,Radius))return false;
    UWorld* W=Self->GetWorld();
    FCollisionQueryParams Params(NAME_None,false,Self);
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
    auto FindMesh=[](AActor* A)->USkeletalMeshComponent*{
        TInlineComponentArray<USkeletalMeshComponent*> Parts(A);
        for(auto* M:Parts)if(M->GetSkeletalMeshAsset() && M->GetName().StartsWith(TEXT("VisualMesh")))return M;
        return nullptr;
    };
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

void Respond(USkeletalMeshComponent* Mesh,ASLRunner* Player,bool Group,bool Down,double Now,double Recovery)
{
    AActor* Person=Mesh->GetOwner();
    FResponse* R=FindResponse(Person);
    if(!R){
        if(Responses.Num()>=4)return;
        auto* Node=Mesh->GetSingleNodeInstance();
        if(!Node || !Node->GetCurrentAsset())return;
        R=&Responses.AddDefaulted_GetRef();
        R->Actor=Person; R->Body=Mesh; R->Home=Person->GetActorLocation();
        R->Facing=Person->GetActorRotation();
        R->Height=FMath::Clamp(R->Home.Z-Mesh->GetComponentLocation().Z,0.,135.);
        R->Original=Node->GetCurrentAsset();
        R->Loop=Node->IsLooping(); R->Playing=Node->IsPlaying();
        R->Position=Node->GetCurrentTime(); R->Rate=Node->GetPlayRate();
        R->Trail.Reserve(96);
        R->Lead=Responses.Num()&1;
    }else{
        // A contact during the wind-up interrupts the counter, including its pose.
        for(int32 I=Layers.Num()-1;I>=0;--I){
            if(Layers[I].Move!=EMove::Swing || Layers[I].Subject.Get()!=Person)continue;
            Mesh->UnregisterOnBoneTransformsFinalizedDelegate(Layers[I].Handle);
            Layers.RemoveAtSwap(I);
        }
    }
    if(Opponent.Get()!=Player){Opponent=Player;LastBlow=-20.;}
    R->Mode=Down?EResponse::Return:Group?EResponse::Pursue:EResponse::Flee;
    R->LastSeen=Player->GetActorLocation();
    R->SearchYaw=Person->GetActorRotation().Yaw;
    StopRunning(*R);
    R->RecoilLength=24.;R->Speed=0.;
    R->Visible=true; R->Saw=Now; R->LookAt=Now;
    R->Stop=R->StepAt=Now+Recovery; R->Until=R->Stop+(Group?18.:4.4);
    R->SprintUntil=R->Stop+3.2;
    R->RecoilTime=-1.; R->Contact=-1.; R->Blocked=-1.; R->AttackAt=R->Stop+.16;
    Person->Tags.AddUnique(FTownClock::Tag());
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
            if(A && !A->IsHidden() && A->ActorHasTag(FTownClock::Tag()))
                Pose(Mesh,EMove::Sprint,FVector::ZeroVector,0.);
        });
        R.Running=Mesh->RegisterOnBoneTransformsFinalizedDelegate(Stride);
    }
    UAnimSequence* Source=Speed>1.?Crowd.Walk.Get():Crowd.Idle.Get();
    const float Rate=Speed>1.?float(FMath::Clamp(Speed/142.,.7,1.8)+FMath::Max(0.,Speed-256.)*.0016):1.f;
    if(Node->GetCurrentAsset()!=Source){
        Node->SetAnimationAsset(Source,true,Rate);
        Node->SetRootMotionMode(ERootMotionMode::IgnoreRootMotion);
    }else Node->SetPlayRate(Rate);
    Node->SetPlaying(true);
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
    const double Age=Now-ParryAt;
    if(!Active || !PC || Player->bMap || Player->bPhone || Player->bJoinAddress || Player->Pocket.bOut ||
       Player->bIsCrouched || !Player->GetCharacterMovement()->IsMovingOnGround() ||
       Player->GetVelocity().Size2D()>385.){
        LowerGuard();return;
    }
    if(Age>1.04 || (Age>.30 && !PC->IsInputKeyDown(EKeys::N))){
        ReleaseGuard(Player,Now);return;
    }
    // Idle movement normally leaves the torso facing the last walking
    // direction. Let the camera steer the guard, without snapping to a rival.
    if(Player->GetVelocity().SizeSquared2D()<25.*25.){
        const FRotator View(0,PC->GetControlRotation().Yaw,0);
        const float Dt=FMath::Min(.05f,Player->GetWorld()->GetDeltaSeconds());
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
    if(Now<Next || Player->bInRiver || Player->bSeated || Player->bPhone ||
       Player->bMap || Player->bJoinAddress || Player->bIsCrouched || Player->Pocket.bOut ||
       !Player->GetCharacterMovement()->IsMovingOnGround() ||
       (!PC->WasInputKeyJustPressed(EKeys::U) && !PC->WasInputKeyJustPressed(EKeys::MiddleMouseButton) &&
        !PC->WasInputKeyJustPressed(EKeys::N)))return;
    const bool Threat=Responses.ContainsByPredicate([Now](const FResponse& R){
        return R.Mode==EResponse::Pursue && R.Visible && Now-R.Saw<.35;
    });
    if(!Threat)return;
    if(PC->WasInputKeyJustPressed(EKeys::N)){
        if(Now<NextParry || Player->GetVelocity().Size2D()>385.)return;
        Start(Player->GetMesh(),EMove::Parry,FVector::ZeroVector,Now,Player);
        ParryAt=Now; NextParry=Now+.92; Next=Now+.46;
        ChainUntil=SwingEnd=-1.;
        return;
    }
    if(Now<NextSlip)return;
    const int32 Chosen=PC->IsInputKeyDown(EKeys::A)?-1:PC->IsInputKeyDown(EKeys::D)?1:0;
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

void TakeBlow(ASLRunner* Player,FVector Away,double Now,const FResidentMotion& Crowd)
{
    // The hospital grace period also covers the hit animation and the
    // two-hit timer. CounterHit alone would only suppress displacement.
    if(IncidentState.Victim.Get()==Player && Now<IncidentState.Grace)return;
    LowerGuard();
    for(int32 I=Layers.Num()-1;I>=0;--I){
        if(Layers[I].Subject.Get()!=Player)continue;
        if(auto* Mesh=Layers[I].Mesh.Get())Mesh->UnregisterOnBoneTransformsFinalizedDelegate(Layers[I].Handle);
        Layers.RemoveAtSwap(I);
    }
    const bool Knockout=Now-LastBlow<5.;
    LastBlow=Knockout?-20.:Now;
    RiposteOpen=-1.; Impact=ChainUntil=SwingEnd=ParryAt=-1.; Next=Now+(Knockout?2.25:.62);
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

void Encounter(UWorld* W,APlayerController* PC,ASLRunner* Player,FResidentMotion& Crowd,double Now,bool Explore)
{
    if(Responses.IsEmpty()){LowerGuard();return;}
    auto Active=[&](){
        return Explore && Player && Player==Opponent.Get() && !Player->IsHidden() &&
               !Player->ActorHasTag(TEXT("SLMounted")) && !Player->ActorHasTag(TEXT("SLKnockedOut")) &&
               !Player->ActorHasTag(TEXT("SL.TramPassenger")) && !Player->bInRiver && !Player->bSeated;
    };
    UpdateGuard(PC,Player,Now,Active());
    if(Active())TrySlip(PC,Player,Crowd,Now);
    else {LastBlow=-20.; ParryAt=-1.;}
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
        const FVector ToPlayer=Player?Player->GetActorLocation()-Here:FVector::ZeroVector;
        const double Range=ToPlayer.Size2D();
        const bool ActiveNow=Active() && Range<2950. && FMath::Abs(ToPlayer.Z)<220.;
        const bool Chasing=R.Mode==EResponse::Pursue;
        if(!ActiveNow || Now>=R.Until || R.Trail.Num()>=448){
            R.Mode=EResponse::Return; R.Contact=-1.;
        }else if(Chasing){
            if(Now>=R.LookAt){
                R.LookAt=Now+.12;
                const bool InView=Range<95. || (A->GetActorForwardVector()|ToPlayer)>.17*Range;
                const bool Seen=InView && ClearSight(W,A,Player,Eyes);
                if(R.Visible && !Seen)R.SearchYaw=A->GetActorRotation().Yaw;
                R.Visible=Seen;
                if(R.Visible){R.Saw=Now; R.LastSeen=Player->GetActorLocation();}
            }
            if(Now-R.Saw>2.25){R.Mode=EResponse::Return; R.Contact=-1.;}
        }
        if(R.Contact>=0. && Now>=R.Contact){
            // Strike towards the old aim, never snap onto a sidestepping player.
            const double Late=Now-R.Contact;
            R.Contact=-1.;
            const FVector Face=A->GetActorForwardVector();
            const double Miss=Face.X*ToPlayer.Y-Face.Y*ToPlayer.X;
            if(ActiveNow && Late<=.15 && Now>=Evading && Range<132. && (ToPlayer|Face)>.76*Range &&
               FMath::Abs(Miss)<46. && FMath::Abs(Feet.Z+90.-Player->GetActorLocation().Z)<62. &&
               ClearSight(W,A,Player,Eyes)){
                const double GuardAge=Now-ParryAt;
                const bool Frontal=(Player->GetActorForwardVector() | -ToPlayer.GetSafeNormal2D())>.55;
                const bool Timed=GuardAge>=.065 && GuardAge<=.30;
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
                    const FVector Deflect=(FVector::UpVector^Face)*(R.Lead?-1.:1.);
                    Start(Body,EMove::Slip,Deflect,Now,Player);
                    R.Stop=R.StepAt=Now+.42;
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
        if(Now<R.Stop || Now<R.StepAt+.016)continue;
        const double Dt=FMath::Min(.054,Now-R.StepAt);
        R.StepAt=Now;
        const bool Pursue=R.Mode==EResponse::Pursue;
        const bool Return=R.Mode==EResponse::Return;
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
        else if(!Pursue)Goal=Here+(Here-R.LastSeen).GetSafeNormal2D()*440.;
        // Lead only a visible target. Never lead an actual punch.
        if(Pursue && R.Visible && Range>125.){
            const double Blend=FMath::Clamp((Range-125.)/155.,0.,1.);
            const FVector LeadMotion=Player->GetVelocity().GetClampedToMaxSize2D(540.);
            Goal+=FVector(LeadMotion.X,LeadMotion.Y,0.)*(.16*Blend);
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
        const FVector Dir=(Goal-Here).GetSafeNormal2D();
        const FVector LookDir=Spreading?Forward:Dir;
        const FRotator Aim=LookDir.IsNearlyZero()?A->GetActorRotation():LookDir.Rotation();
        const FRotator Turn=FMath::RInterpConstantTo(A->GetActorRotation(),Aim,float(Dt),Pursue?485.f:385.f);
        if(Pursue && R.Visible && Range<=109. && !Spreading){
            A->SetActorRotation(Turn); Pace(R,Crowd,0.);
            if(Now>=NextCounter && Now>=R.AttackAt && (Turn.Vector()|Dir)>.97 && ClearSight(W,A,Player,Eyes)){
                R.Lead=1-R.Lead;
                const double WindUp=R.Lead?.33:.38;
                Start(Body,EMove::Swing,Dir,Now,Player,R.Lead,WindUp);
                R.Contact=Now+WindUp; R.Stop=R.StepAt=Now+.64;
                NextCounter=Now+1.09; R.AttackAt=Now+1.94;
            }
            continue;
        }
        if(Pursue && !R.Visible && FVector::DistSquared2D(Here,Goal)<68.*68.){
            // Search around the previous bearing without tracking through walls.
            const double ScanPhase=FMath::Clamp((Now-R.Saw)/2.25,0.,1.);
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
        R.Speed=FMath::Min(TargetSpeed,R.Speed+Dt*1470.);
        const double Speed=R.Speed;
        const double Step=FMath::Min(Speed*Dt,FVector::Dist2D(Goal,Here));
        const double Side=R.Lead?1.:-1.;
        bool Advanced=false;
        // Never simplify a return around a corner with an unchecked straight line.
        // On blockage the actor waits rather than cutting through a passing car.
        for(int32 Try=0;Try<(Return?1:3);++Try){
            FVector Along=Dir;
            if(Try && Spreading){
                if(Try==1)Along=(Flank-Forward*.38).GetSafeNormal2D();
                else if(CanSwap)Along=-Flank;
                else break;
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
        if(R.Blocked<0.)R.Blocked=Now;
        if(Now-R.Blocked>(Pursue?1.25:.65))R.Mode=EResponse::Return;
        if(Return && Now-R.Blocked>.85){
            // A blocked return should not re-run expensive sweeps every frame.
            R.StepAt=Now+.16;
            if(!Player || (Range>5200. && FVector::DistSquared2D(Player->GetActorLocation(),R.Home)>5200.*5200.)){
                Resume(R); Responses.RemoveAtSwap(I);
            }
        }
    }
}
