// Included once by SLRunner.cpp. Gameplay contacts are local cosmetic events.
#include "SLDriftEffects.inl"
void ASLRunner::PrepareSteps()
{
    if(!UAssetManager::IsInitialized() || !FApp::CanEverRender() || GetNetMode()==NM_DedicatedServer)return;
    if(GetNetMode()==NM_Standalone)SLLanes::Ride::DriftFx::Prepare();
    // Load the optional loop independently of the footsteps. Keep it out of
    // SurfaceFX, whose entries must release themselves after a single burst.
    if(SLFab::Exists(SLFab::BonnetFire)){
        const FSoftObjectPath Bonnet(SLFab::BonnetFire);
        UAssetManager::GetStreamableManager().RequestAsyncLoad(Bonnet,
            FStreamableDelegate::CreateWeakLambda(this,[this,Bonnet](){
                BonnetFlame=Cast<UNiagaraSystem>(Bonnet.ResolveObject());
            }));
    }
    TArray<FSoftObjectPath> Available;
    for(const auto& Source:StepSources)
        if(FPackageName::DoesPackageExist(Source.GetLongPackageName()))Available.Add(Source);
    if(Available.IsEmpty())return;
    UAssetManager::GetStreamableManager().RequestAsyncLoad(MoveTemp(Available),
        FStreamableDelegate::CreateWeakLambda(this,[this](){
            FlameAtlas=StepSources[19].ResolveObject();
            SurfaceFX.SetNum(7);
            for(int I=0;I<3;++I)SurfaceFX[4+I]=Cast<UNiagaraSystem>(StepSources[16+I].ResolveObject());
            for(int I=0;I<4;++I)SurfaceFX[I]=Cast<UNiagaraSystem>(StepSources[I].ResolveObject());
            ShoeBanks.Reset(3);
            for(int Set=0;Set<3;++Set){
                auto* Bank=NewObject<USLFootstepBank>(this);
                for(int Take=0;Take<4;++Take){
                    if(auto* Clip=Cast<USoundWave>(StepSources[4+4*Set+Take].ResolveObject()))
                        Bank->Takes.AddDefaulted_GetRef().Clip=Clip;
                }
                ShoeBanks.Add(Bank);
            }
            UE_LOG(LogTemp,Display,TEXT("SL_SHOES walk=%d run=%d land=%d fx=%d"),
                ShoeBanks[0]->Takes.Num(),ShoeBanks[1]->Takes.Num(),ShoeBanks[2]->Takes.Num(),
                int(!!SurfaceFX[0])+int(!!SurfaceFX[1])+int(!!SurfaceFX[2])+int(!!SurfaceFX[3]));
        }));
}

void ASLRunner::DetectStep(double Speed,bool MovingOnFloor,bool Touchdown,bool Cadence)
{
    if(!MovingOnFloor || !StreetLook || bSeated || IsSliding() || !AllowsMovement() ||
       GetCharacterMovement()->bJustTeleported || (!Touchdown && Speed<36.)){
        Lifted[0]=Lifted[1]=false;
        LastFoot=-1;
        return;
    }
    // Ankle height relative to the capsule bottom. Read the pose already evaluated
    // for retargeting, without forcing a second skeleton evaluation.
    const double Floor=GetActorLocation().Z-GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    static const FName Ankles[]={TEXT("foot_l"),TEXT("foot_r")};
    const double Height[]={GetMesh()->GetSocketLocation(Ankles[0]).Z-Floor,
                           GetMesh()->GetSocketLocation(Ankles[1]).Z-Floor};
    const double Now=GetWorld()->GetTimeSeconds();
    const int Low=Height[0]<=Height[1]?0:1;
    for(int I=0;I<2;++I)if(Height[I]>21.)Lifted[I]=true;
    const double Gap=Now-LastStepTime;
    const double MinGap=FMath::Lerp(.23,.115,FMath::SmoothStep(110.,630.,Speed));
    const bool Plant=Lifted[Low] && Height[Low]<16.5 && (LastFoot!=Low || Gap>.42);
    // Flat-footed clips and short stairs may never raise a heel above 21 cm.
    const bool Backup=Cadence && Gap>MinGap*1.8;
    if(!Touchdown && (Gap<MinGap || (!Plant && !Backup)))return;
    if(Touchdown)Lifted[0]=Lifted[1]=false;
    Lifted[Low]=false;
    LastFoot=Low;
    LastStepTime=Now;
#if !UE_BUILD_SHIPPING
    const double StepStart=FPlatformTime::Seconds();
#endif
    PlayContact(Low,Touchdown?float(.33+.4*Landing):float(bIsCrouched?.115:.2+.28*Speed/828.),Touchdown);
#if !UE_BUILD_SHIPPING
    const double StepMs=(FPlatformTime::Seconds()-StepStart)*1000.;
    if(StepMs>2.)UE_LOG(LogTemp,Display,TEXT("SL_CONTACT ms=%.2f foot=%d landing=%d"),StepMs,Low,int(Touchdown));
#endif
}

void ASLRunner::PlayContact(int32 Shoe,float Amount,bool bLanding)
{
    if(!IsLocallyControlled() || !FApp::CanEverRender() || GetNetMode()==NM_DedicatedServer)return;
    static const FName Ankles[]={TEXT("foot_l"),TEXT("foot_r")};
    const FName Joint=Ankles[Shoe];
    const FVector Foot=GetMesh()->GetSocketLocation(Joint);
    const double Speed=GetVelocity().Size2D();
    const int Bank=bLanding?2:Speed>210.?1:0;
    using Grid=SLRegion::FGrid;
    // Road skins have no collision. Classify using the same survey polylines
    // that generated them, not the physics material on the ground beneath.
    auto NearPath=[&](const auto& Route,double Radius,int First=1){
        for(int J=First;J<int(UE_ARRAY_COUNT(Route));++J){
            const FVector& A=Route[J-1];
            const FVector D=Route[J]-A;
            const double T=FMath::Clamp(((Foot.X-A.X)*D.X+(Foot.Y-A.Y)*D.Y)/FMath::Max(1.,D.SizeSquared2D()),0.,1.);
            if(FVector::DistSquared2D(Foot,A+D*T)<Radius*Radius)return true;
        }
        return false;
    };
    const bool Marzili=Foot.Y>66000. && Foot.Y<74200. && Foot.X> -60700. && Foot.X< -54300. && Foot.Z<560.;
    const FVector2D HG=Grid::HirschUV(Foot);
    const bool InPromenade=HG.X>205. && HG.X<FMath::Sqrt(118090000.)-265. &&
        HG.Y>=-735. && HG.Y<=643. && FMath::Abs(Foot.Z-(4146.-.028*HG.X))<65.;
    const bool Gravel=InPromenade || (Marzili && Foot.Y>=66600. && Foot.Y<=72300. && NearPath(Grid::MarziliUfer,127.)) ||
                      (Foot.X>42000. && NearPath(Grid::EichKies,122.));
    const FVector Delta=Foot-FVector(-58290.,67334.,0.);
    const double U=.9873*Delta.X+.1589*Delta.Y, V=-.1589*Delta.X+.9873*Delta.Y;
    const bool Meadow=Marzili && V>1050. && V<3890. && U> -2080. && U<2550. &&
                       !Gravel && !Grid::InRoad(Foot,24.);
    if(ShoeBanks.IsValidIndex(Bank)){
        if(auto* Steps=FindComponentByClass<USLFootstepComponent>())
            Steps->Footfall(GetMesh(),Joint,ShoeBanks[Bank].Get(),Amount*(Meadow?.48f:Gravel?.73f:1.f));
    }
    const double Now=GetWorld()->GetTimeSeconds();
    if(bIsCrouched || (!bLanding && (Speed<125. || Now-LastScuffTime<.20)))return;
    int Fx=Gravel?1:Meadow?0:-1;
    const double Speckle=FMath::PerlinNoise2D(FVector2D(Foot.X,Foot.Y)*.004);
    if((Meadow || (InPromenade && FMath::Abs(HG.Y)>370.)) && Speckle>.23 && Speed>255.)Fx=2;
    // Only wet outdoor patches can splash. Never scatter grit in the station hall.
    const bool Plaza=Foot.X> -91800. && Foot.X< -84500. && Foot.Y> -20700. &&
                     Foot.Y< -16100. && Foot.Z>4000. && Foot.Z<4500.;
    if((Plaza || Gravel) && Speckle>.16){
        const auto* Clock=GetWorld()->GetGameState<ASLFieldState>();
        const double Seconds=Clock?Clock->GetServerWorldTimeSeconds():Now;
        if(SLWeather::AtPhase(float(FMath::Fmod(Seconds+232.,420.))).Soil>.67f)Fx=3;
    }
    if(!SurfaceFX.IsValidIndex(Fx))return;
    auto* System=SurfaceFX[Fx].Get();
    if(!System || !System->IsReadyToRun())return;
    const FVector Up=FVector::UpVector;
    FCollisionQueryParams Ray(SCENE_QUERY_STAT(SLShoeFX),false,this);
    FHitResult Hit;
    if(!GetWorld()->LineTraceSingleByChannel(Hit,Foot+Up*12.,Foot-Up*40.,ECC_Visibility,Ray)
       || Hit.ImpactNormal.Z<.72)return;
    const double Size=bLanding?.57:FMath::Lerp(.21,.39,FMath::Clamp(Speed/828.,0.,1.));
    const FQuat Face=FQuat::FindBetweenNormals(Up,Hit.ImpactNormal)*GetActorQuat();
    if(UNiagaraFunctionLibrary::SpawnSystemAtLocation(this,System,Hit.ImpactPoint+Hit.ImpactNormal*2.,
        Face.Rotator(),FVector(Size),true,true,ENCPoolMethod::AutoRelease,true))
        LastScuffTime=Now;
}

// The ride solver can run several substeps. Sample the final contact once,
// in world space, so spray stays on the road when the rider turns away.
void ASLRunner::WheelContact(const AActor* Mount,double Rear,double Track,double Speed,double Grip,double Turn,bool Brake,double PhysicalSlip,const FVector* ContactPatch)
{
    if(!Mount || Speed<135. || !IsLocallyControlled() || !FApp::CanEverRender() ||
       GetNetMode()==NM_DedicatedServer)return;
    UWorld* W=GetWorld();
    const double Now=W->GetTimeSeconds();
    if(Now<NextWheelSample)return;
    const bool Cycle=Track==0.;
    const double Pace=FMath::SmoothStep(135.,Cycle?910.:1700.,Speed);
    const double Scrub=PhysicalSlip>=0.?PhysicalSlip:Brake?1.:FMath::Abs(Turn)*Pace;
    NextWheelSample=Now+FMath::Lerp(.34,.165,Pace)-.033*Scrub;
    const FVector Axle=Mount->GetActorLocation()-Rear*Mount->GetActorForwardVector();
    const FVector Point=ContactPatch?*ContactPatch:Axle+Mount->GetActorRightVector()*(WheelBursts%2?Track:-Track);
    const double Patch=FMath::PerlinNoise2D(FVector2D(Point.X,Point.Y)*.004);
    // StreetGrip follows the exact moisture curve used by the road material.
    const double Wet=FMath::Clamp((1.-Grip)/.24,0.,1.);
    const FVector2D Local=SLRegion::FGrid::HirschUV(Point);
    const bool Gravel=Local.X>205. && Local.X<10600. && FMath::Abs(Local.Y)<625. &&
        FMath::Abs(Point.Z-(4146.-.028*Local.X))<65.;
    const bool Splash=Wet>.32 && Wet+Patch*.6>.54;
    const bool Leaves=Gravel && FMath::Abs(Local.Y)>360. && Patch>.16;
    // Dry tyre scrub is independent of the optional footstep particles.
    const double ScrubLoad=Cycle || Gravel || Wet>.30?0.:
        FMath::SmoothStep(560.,1530.,Speed)*(PhysicalSlip>=0.?PhysicalSlip:Brake?.85:FMath::SmoothStep(.68,.98,Scrub));
    const bool Skidding=ScrubLoad>.09 && SLLanes::Ride::DriftFx::HasTyre();
    const bool Scatter=Splash || Gravel || (Scrub>=.63 && Patch>=.06 && Wet<=.35);
    const int32 Fx=Splash?3:Leaves?2:1;
    auto* System=Scatter && SurfaceFX.IsValidIndex(Fx)?SurfaceFX[Fx].Get():nullptr;
    if(!Skidding && !System)return;

    // Don't spray inside a hall, under a canopy or through an elevated deck.
    FCollisionQueryParams Query(SCENE_QUERY_STAT(SLWheelFX),false,this);
    Query.AddIgnoredActor(Mount);
    const FVector Up=FVector::UpVector;
    FHitResult Hit;
    if(!W->LineTraceSingleByChannel(Hit,Point+Up*21.,Point-Up*24.,ECC_Pawn,Query) ||
       Hit.bStartPenetrating || Hit.ImpactNormal.Z<.87 ||
       W->LineTraceTestByChannel(Hit.ImpactPoint+Up*26.,Hit.ImpactPoint+Up*1680.,ECC_Visibility,Query))return;
    if(Skidding){
        SLLanes::Ride::DriftFx::Tyre(Mount,Axle,Pace,ScrubLoad);
        if(SLLanes::Ride::DriftFx::SmokePuff(Mount,Hit,ScrubLoad)){
            ++WheelBursts;
            return;
        }
    }
    if(!System || !System->IsReadyToRun())return;
    const double Width=(Cycle?.23:.35)+.16*Pace+.09*Scrub;
    const double Size=Width*(Splash?(.6+.4*Wet):Gravel?.81:.55);
    const FQuat Aim=FQuat::FindBetweenNormals(Up,Hit.ImpactNormal)*FRotator(0,Mount->GetActorRotation().Yaw+180.,0).Quaternion();
    if(UNiagaraFunctionLibrary::SpawnSystemAtLocation(this,System,Hit.ImpactPoint+Hit.ImpactNormal*3.,
        Aim.Rotator(),FVector(Size*1.34,Size,Size*.87),true,true,ENCPoolMethod::AutoRelease,true)){
        ++WheelBursts;
#if !UE_BUILD_SHIPPING
        if(FParse::Param(FCommandLine::Get(),TEXT("SLDriveTrial")))
            UE_LOG(LogTemp,Display,TEXT("SL_WHEEL_FX cycle=%d fx=%d count=%d kmh=%.2f wet=%.2f"),
                int(Cycle),Fx,WheelBursts,Speed*.036,Wet);
#endif
    }
}
