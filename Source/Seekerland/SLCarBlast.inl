// Included inside SLLanes::Ride. Time and damage belong to the car. Leaving
// the driver's seat, transferring to a tram or entering another car cannot
// change the fuse or move the blast to the new vehicle.
inline constexpr double BlastRadius=1100.,BlastDelay=6.;

struct FBlastWarning
{
    double Seconds=0.,Metres=0.;
    bool Inside=false,Danger=false;
};

static constexpr TCHAR BlastAtlasPath[]=TEXT("/Game/A_Surface_Footstep/Niagara_FX/Textures/T_Flame_00000_6x6.T_Flame_00000_6x6");
static constexpr TCHAR BlastFilmPath[]=TEXT("/Engine/EngineMaterials/Widget3DPassThrough_Translucent.Widget3DPassThrough_Translucent");

static void ArmBlast(FVehicle& Car)
{
    auto* A=Car.Object.Get();
    if(!A || !Car.Wrecked() || Car.Exploded || Car.BlastAt>0.)return;
    auto* W=A->GetWorld();
    auto& S=Session(W);
    const int32 Index=TrafficVehicleIndex(S,A);
    if(Index==INDEX_NONE)return;
    const double Now=W->GetTimeSeconds();
    Car.BlastAt=Now+BlastDelay;
    S.Fuses.Add(Index);
    // Keep both resources resident through the fuse even if the bonnet
    // effect uses Niagara instead of the flipbook material.
    if(FApp::CanEverRender() && UAssetManager::IsInitialized()){
        static TSharedPtr<FStreamableHandle> Sheets;
        if(!Sheets){
            TArray<FSoftObjectPath> Paths={FSoftObjectPath(BlastAtlasPath),FSoftObjectPath(BlastFilmPath)};
            Sheets=UAssetManager::GetStreamableManager().RequestAsyncLoad(MoveTemp(Paths),FStreamableDelegate());
        }
    }
    if(S.Nearby==Index)S.Nearby=INDEX_NONE;
    if(S.Guide==Index)S.Guide=INDEX_NONE;
    if(Car.Occupied){
        // Retire the lane clock before it can move or recycle the wreck.
        // Reuse the normal door sweep to let a civilian out if space allows.
        W->GetTimerManager().ClearTimer(Car.LaneTimer);
        RetireTrafficHull(A);
        auto* PC=W->GetFirstPlayerController();
        if(auto* Rider=PC?Cast<ASLRunner>(PC->GetPawn()):nullptr){
            FCollisionQueryParams Query(NAME_None,false,A);
            DisplaceDriver(S,Car,Rider,A,Query);
        }
        if(Car.Occupied){
            A->Tags.AddUnique(TEXT("SL.Taken"));
            for(auto& T:S.Traffic)if(T.Unit.Get()==A){
                if(T.Guard.IsValid())T.Guard->SetCollisionEnabled(ECollisionEnabled::NoCollision);
                T.Tracked=false;T.Unit.Reset();T.Velocity=FVector::ZeroVector;
            }
            if(Car.Driver.IsValid())Car.Driver->SetHiddenInGame(true,true);
            Car.Occupied=false;
        }
        if(Car.Block.IsValid())Car.Block->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
        S.ParkingDirty=true;
    }
    // The 82% warning fire can already be fading or long gone. Keep the
    // bonnet lit for the entire fuse without stacking emitters or lights.
    if(Car.Ignited && Now-Car.FireStarted>=10.-BlastDelay){
        for(auto* Part:A->GetComponentsByTag(USceneComponent::StaticClass(),TEXT("SL.EngineFire")))
            Part->DestroyComponent();
        Car.Ignited=false;
    }
    Ignite(Car,A);
    UE_LOG(LogTemp,Display,TEXT("SL_BLAST_ARM index=%d delay=%.1f radius=%.0f"),Index,BlastDelay,BlastRadius);
}

static FVector BlastCentre(const FVehicle& Car)
{
    return Car.Object->GetActorTransform().TransformPosition(FVector(0,0,Car.Half.Z));
}

static FBlastWarning Exposure(const FSession& S,int32 Index,const ASLRunner* P,double Now)
{
    const auto& Car=S.Vehicles[Index];
    const bool Inside=S.Active==Index && S.Pilot.Get()==P;
    const double Distance=Inside?0.:FVector::Dist(P->GetActorLocation(),BlastCentre(Car));
    return {FMath::Max(0.,Car.BlastAt-Now),Distance*.01,Inside,Inside || Distance<=BlastRadius};
}

static bool BlastWarning(const ASLRunner* P,FBlastWarning& Alarm)
{
    auto* W=P->GetWorld();
    const auto& S=Session(W);
    bool Found=false;
    for(int32 Index:S.Fuses){
        if(!S.Vehicles.IsValidIndex(Index) || !S.Vehicles[Index].Object.IsValid())continue;
        const auto Alert=Exposure(S,Index,P,W->GetTimeSeconds());
        if(Alert.Metres>24.)continue;
        // A farther, earlier detonation must never hide a lethal warning.
        if(!Found || (Alert.Danger!=Alarm.Danger?Alert.Danger:Alert.Seconds<Alarm.Seconds)){
            Alarm=Alert;
            Found=true;
        }
    }
    return Found;
}

// A short pressure crack followed by a falling bass note and low-pass
// rumble. Queue one mono buffer per nearby blast, no asset load on impact.
static void BlastSound(ASLRunner* P,const FVector& Origin,double Metres)
{
    if(!P->IsLocallyControlled() || Metres>=80.)return;
    constexpr int32 Rate=24000,Samples=Rate*3/2;
    auto* Wave=NewObject<USoundWaveProcedural>();
    Wave->SetSampleRate(Rate);
    Wave->NumChannels=1;
    Wave->Duration=float(Samples)/Rate;
    Wave->bLooping=false;
    TArray<int16> PCM;
    PCM.SetNumUninitialized(Samples);
    FRandomStream Noise(271);
    double Low=0.,Phase=0.,Crack=1.,Bass=1.,Tail=1.,Drop=1.;
    for(int32 I=0;I<Samples;++I){
        const double Sample=Noise.FRand()*2.-1.;
        Low+=.063*(Sample-Low);
        Phase+=(2.*UE_DOUBLE_PI/Rate)*(46.+97.*Drop);
        const double Amplitude=.51*Crack*Sample+.52*Bass*FMath::Sin(Phase)+1.46*Tail*Low;
        PCM[I]=int16(31500.*FMath::Clamp(Amplitude,-1.,1.));
        Crack*=.9981;Bass*=.99973;Tail*=.99987;Drop*=.9995;
    }
    Wave->QueueAudio(reinterpret_cast<const uint8*>(PCM.GetData()),Samples*sizeof(int16));
    const float Gain=float(1.-FMath::SmoothStep(6.,80.,Metres));
    if(auto* Voice=UGameplayStatics::SpawnSoundAtLocation(P,Wave,Origin,FRotator::ZeroRotator,Gain))
        Voice->StopDelayed(1.52f);
    DriftFx::Impact(P,Origin,2450.);
}

// Billboard the lobes independently. The fast radial front breaks into
// buoyant rotating pockets while incandescent fragments keep falling under
// gravity. All 44 quads share one draw call and one fixed topology.
static USLBernMesh* Fireball(AActor* A,const FVector& Origin)
{
    auto* Texture=FindObject<UTexture2D>(nullptr,BlastAtlasPath);
    auto* Film=FindObject<UMaterialInterface>(nullptr,BlastFilmPath);
    if(!Texture || !Film)return nullptr;
    auto* Mesh=NewObject<USLBernMesh>(A);
    A->AddInstanceComponent(Mesh);
    Mesh->SetupAttachment(A->GetRootComponent());
    Mesh->SetAbsolute(true,true,true);
    Mesh->SetRelativeLocation(Origin);
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Mesh->SetGenerateOverlapEvents(false);
    Mesh->SetCastShadow(false);
    Mesh->SetCanEverAffectNavigation(false);
    Mesh->SetCullDistance(9400.f);
    auto* Heat=UMaterialInstanceDynamic::Create(Film,Mesh);
    Heat->SetTextureParameterValue(TEXT("SlateUI"),Texture);
    Heat->SetScalarParameterValue(TEXT("OpacityFromTexture"),1.f);
    Mesh->SetMaterial(0,Heat);
    Mesh->RegisterComponent();
    return Mesh;
}

static void DrawFireball(USLBernMesh* Mesh,double T,TArray<FVector>& Points,TArray<FVector2D>& UV)
{
    const auto* PC=Mesh->GetWorld()->GetFirstPlayerController();
    const auto* Camera=PC?PC->PlayerCameraManager.Get():nullptr;
    if(!Camera)return;
    const FVector View=(Camera->GetCameraLocation()-Mesh->GetComponentLocation()).GetSafeNormal();
    const FVector Right=FVector::CrossProduct(FVector::UpVector,View).GetSafeNormal();
    const FVector Up=FVector::CrossProduct(View,Right);
    const double Front=1.-FMath::Exp(-19.*T);
    const double Cooling=FMath::SmoothStep(.08,.86,T);
    const double Fade=1.-FMath::SmoothStep(.64,1.14,T);
    auto* Heat=Cast<UMaterialInstanceDynamic>(Mesh->GetMaterial(0));
    if(Heat)Heat->SetVectorParameterValue(TEXT("TintColorAndOpacity"),
        FLinearColor(float(26400.-19200.*Cooling),float(5900.-5340.*Cooling),
            float(570.-545.*Cooling),float(.91*Fade)));
    const bool Build=Points.IsEmpty();
    constexpr int32 Lobes=16,Count=Lobes+28;
    Points.Reset(4*Count);
    UV.Reset(4*Count);
    TArray<int32> Triangles;
    if(Build)Triangles.Reserve(6*Count);
    for(int32 J=0;J<Count;++J){
        const double Angle=J*2.39996323;
        const FVector Radial(FMath::Cos(Angle),FMath::Sin(Angle),0.);
        FVector Centre,X,Y;
        if(J<Lobes){
            const double Ring=J<10?1.:J<15?.52:0.;
            const double Width=(.25+.75*Front)*(135.-28.*Ring)*
                (1.-.69*FMath::SmoothStep(.33+.02*(J%5),1.13,T));
            Centre=Radial*(134.*Ring*Front)+FVector(0,0,33.+Front*(100.-39.*Ring)+
                T*(134.+17.*(J%6))+26.*FMath::Sin(Angle+T*5.));
            const double Spin=.50*FMath::Sin(Angle)+T*(J%2?1.14:-1.14);
            X=(Right*FMath::Cos(Spin)+Up*FMath::Sin(Spin))*Width;
            Y=(Up*FMath::Cos(Spin)-Right*FMath::Sin(Spin))*Width*1.21;
        }else{
            const FVector Initial=Radial*(250.+61.*(J%7))+FVector(0,0,358.+49.*(J%9));
            Centre=FVector(0,0,115.)+Initial*T-FVector(0,0,490.5*T*T);
            const FVector Motion=Initial-FVector(0,0,981.*T);
            Y=(Motion-View*(Motion|View))*.042;
            X=FVector::CrossProduct(Y,View).GetSafeNormal()*(2.6+1.7*(J%3));
        }
        const int Frame=(J*13+int(T*33.))%36;
        const double U=(Frame%6)/6.+.002,V=(Frame/6)/6.+.002,D=1./6.-.004;
        Points.Append({Centre-X-Y,Centre+X-Y,Centre+X+Y,Centre-X+Y});
        UV.Append({FVector2D(U,V+D),FVector2D(U+D,V+D),FVector2D(U+D,V),FVector2D(U,V)});
        if(Build){const int I=4*J;Triangles.Append({I,I+2,I+1,I,I+3,I+2});}
    }
    if(Build)Mesh->CreateMeshSection(0,Points,Triangles,{},UV,{},{},false);
    else Mesh->UpdateMeshSection(0,Points,{},UV,{},{});
}

static void BlastEffects(FVehicle& Car,ASLRunner* P,const FVector& Origin,double Metres)
{
    auto* A=Car.Object.Get();
    if(A->GetNetMode()==NM_DedicatedServer)return;
    BlastSound(P,Origin,Metres);
    if(!FApp::CanEverRender())return;
    // Dark, rough body panels identify the wreck once the flames are gone.
    if(auto* Body=A->FindComponentByClass<UStaticMeshComponent>()){
        auto* Base=FindObject<UMaterialInterface>(nullptr,TEXT("/Engine/TemplateResources/M_Template_Master.M_Template_Master"));
        if(Base){
            auto* Soot=UMaterialInstanceDynamic::Create(Base,Body);
            const FLinearColor Coal(.026f,.021f,.018f);
            Soot->SetVectorParameterValue(TEXT("DiffuseColor"),Coal);
            Soot->SetVectorParameterValue(TEXT("Color"),Coal);
            Soot->SetScalarParameterValue(TEXT("Roughness"),.94f);
            for(int Slot=0;Slot<Body->GetNumMaterials();++Slot){
                const auto* Mat=Body->GetMaterial(Slot);
                if(Mat && Mat->GetBlendMode()==BLEND_Opaque)Body->SetMaterial(Slot,Soot);
            }
            if(Car.Accent.IsValid())Car.Accent->SetMaterial(0,Soot);
        }
    }
    if(Metres>85.)return;
    P->Burst(6,Origin+FVector(0,0,105),2.6);
    for(double Side:{-1.,1.})P->Burst(6,Origin+A->GetActorRightVector()*Side*Car.Half.Y,1.65);

    auto* Flash=NewObject<UPointLightComponent>(A);
    A->AddInstanceComponent(Flash);
    Flash->SetupAttachment(A->GetRootComponent());
    Flash->SetRelativeLocation(FVector(0,0,Car.Half.Z*2.+104.));
    Flash->SetLightColor(FLinearColor(1.f,.39f,.063f));
    Flash->SetCastShadows(false);
    Flash->SetAttenuationRadius(float(BlastRadius));
    Flash->SetIntensity(3600000.f);
    Flash->RegisterComponent();
    TWeakObjectPtr<UNiagaraComponent> Fire;
    TWeakObjectPtr<USLBernMesh> Atlas;
    for(auto* Part:A->GetComponentsByTag(USceneComponent::StaticClass(),TEXT("SL.EngineFire"))){
        if(auto* FX=Cast<UNiagaraComponent>(Part))Fire=FX;
        if(auto* Mesh=Cast<USLBernMesh>(Part))Atlas=Mesh;
    }
    auto* W=A->GetWorld();
    const double Start=W->GetTimeSeconds();
    auto* Ball=Fireball(A,Origin);
    UE_LOG(LogTemp,Display,TEXT("SL_BLAST_FX ball=%d niagara=%d"),int(Ball!=nullptr),int(Fire.IsValid()));
    const float Size=float(FMath::Clamp(Car.Half.Y*1.52,110.,164.));
    auto Timer=MakeShared<FTimerHandle>();
    W->GetTimerManager().SetTimer(*Timer,FTimerDelegate::CreateWeakLambda(A,
        [W,Start,Timer,Fire,Atlas,Size,Lamp=TWeakObjectPtr<UPointLightComponent>(Flash),
         Cloud=TWeakObjectPtr<USLBernMesh>(Ball),Points=TArray<FVector>(),UV=TArray<FVector2D>()]()mutable{
            const double T=W->GetTimeSeconds()-Start;
            const double Pulse=FMath::SmoothStep(0.,.10,T)*(1.-FMath::SmoothStep(.13,.89,T));
            if(auto* FX=Fire.Get()){
                FX->SetVariableFloat(TEXT("User.Flame_Size"),Size*float(1.+3.6*Pulse));
                FX->SetVariableFloat(TEXT("User.Spark_Rate"),float(10.+215.*Pulse));
            }
            if(auto* Mesh=Atlas.Get())Mesh->SetRelativeScale3D(FVector(1.+3.6*Pulse));
            auto* Light=Lamp.Get();
            auto* BallMesh=Cloud.Get();
            if(T>=1.14 || !Light){
                FTimerHandle Expired=*Timer;
                W->GetTimerManager().ClearTimer(Expired);
                if(BallMesh)BallMesh->DestroyComponent();
                if(Light)Light->DestroyComponent();
                return;
            }
            if(BallMesh)DrawFireball(BallMesh,T,Points,UV);
            Light->SetIntensity(float(3600000.*FMath::Exp(-5.8*T)));
        }),1.f/30.f,FTimerManagerTimerParameters{true,true,.01f});
}

// Called even when walking, on public transport or in recovery. Only visit
// armed vehicles and compare absolute deadlines so hitches cannot extend them.
static bool UpdateBlasts(ASLRunner* P,APlayerController* PC,UWorld* W)
{
    auto& S=Session(W);
    const double Now=W->GetTimeSeconds();
    bool Fatal=false;
    for(int32 Slot=S.Fuses.Num()-1;Slot>=0;--Slot){
        const int32 Index=S.Fuses[Slot];
        if(!S.Vehicles.IsValidIndex(Index) || !S.Vehicles[Index].Object.IsValid()){
            S.Fuses.RemoveAtSwap(Slot);continue;
        }
        auto& Car=S.Vehicles[Index];
        if(Now<Car.BlastAt)continue;
        S.Fuses.RemoveAtSwap(Slot);
        if(Car.Exploded)continue;
        const auto Alert=Exposure(S,Index,P,Now);
        const FVector Origin=BlastCentre(Car);
        Car.Exploded=true;Car.BlastAt=0.;
        if(Alert.Danger){
            Fatal=true;
            if(S.Pilot.Get()==P && S.Vehicles.IsValidIndex(S.Active))
                Leave(S,P,PC,P->GetActorLocation());
        }
        // A fast exit leaves a live Chaos body. Park only this particular
        // wreck, even if another car has since become the player's mount.
        for(int32 I=S.Runouts.Num()-1;I>=0;--I){
            if(S.Runouts[I].Index!=Index)continue;
            ParkBody(Car,S.Runouts[I].Solver.Get());
            S.Runouts.RemoveAtSwap(I);
            S.ParkingDirty=true;
        }
        if(S.Runouts.IsEmpty() && !S.Chaos.IsValid())ClearChaosTraffic(S);
        BlastEffects(Car,P,Origin,Alert.Metres);
        UE_LOG(LogTemp,Display,TEXT("SL_BLAST index=%d metres=%.2f inside=%d lethal=%d"),
            Index,Alert.Metres,int(Alert.Inside),int(Alert.Danger));
    }
    return Fatal;
}
