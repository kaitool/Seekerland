// Two old wheel tracks on the approach to the construction wall. The
// receiver belongs to the wall, so demolition releases these decals as well.
static void YardWear(AActor* Wall)
{
    if(!Wall || !FApp::CanEverRender())return;
    const auto Frame=Wall->GetActorTransform();
    const FRotator Angle=FRotationMatrix::MakeFromXZ(-Frame.GetUnitAxis(EAxis::Z),Frame.GetUnitAxis(EAxis::X)).Rotator();
    // Vary the old stopping point without changing the wheel gauge or using
    // the gameplay RNG. Keep each repair outside the pair of tyre marks.
    const int Site=FMath::Abs(FMath::RoundToInt(Frame.GetLocation().Y/100.));
    const double Offset=(Site%5-2)*13.;
    const double Side=Site%2?-1.:1.;
    SLRegion::ApplyPatina(Wall,TEXT("TyreTreadPair_02"),Frame.TransformPosition(FVector(-401+Offset,0,-48.)),
        Angle,317.+Site%83,161.,3.,1,.25f);
    SLRegion::ApplyPatina(Wall,TEXT("SeamRepair_01"),Frame.TransformPosition(FVector(-684,Side*138,-48.)),
        Angle,126.,48.,3.,2,.38f);
}

// Twenty-five upgrades for each of four road chassis. The unmodified
// car stays available at position zero. Never rescale the collision hull.
void TuneRide(FVehicle& Car,const FString& MeshName);
static void Trim(FVehicle& Car,int Index,ASLRunner* Rider=nullptr)
{
    auto* A=Car.Object.Get();
    if(!A || Car.Bike)return;
    auto* Body=A->FindComponentByClass<UStaticMeshComponent>();
    if(!Body || !Body->GetStaticMesh())return;
    const FString Type=Body->GetStaticMesh()->GetName();
    const int Kind=Type==TEXT("SM_Pickup")?0:Type==TEXT("SM_SUV")?1:Type==TEXT("SM_SportsCar")?3:2;
    constexpr int First[]={92,104,98,156},Step[]={3,4,5,6};
    constexpr double Launch[]={355.,405.,469.,623.},Stop[]={780.,865.,909.,1010.};
    constexpr double Wheel[]={38.,39.,43.,40.},Corner[]={668.,720.,790.,918.};
    Car.Package=(Index+26)%26;
    TuneRide(Car,Type);
    if(auto* Old=Car.Accent.Get())Old->SetHiddenInGame(Car.Package==0);
    if(Car.Package>0){
        const int Rank=Car.Package-1,Series=Rank/5,Setting=Rank%5;
        Car.TopSpeed=(First[Kind]+Step[Kind]*Rank)/.036;
        Car.Accel=Launch[Kind]+Series*51.+Setting*9.;
        Car.Decel=Stop[Kind]+Series*32.+Setting*7.;
        Car.SteerLock=Wheel[Kind]+(Setting-2)*1.3-Series*.56;
        Car.LateralGrip=Corner[Kind]+Series*36.+Setting*11.;
        if(FApp::CanEverRender()){
            using namespace SLBernStreet;
            // Coloured rocker rails and lower bumper lip. Local coordinates
            // keep the kit aligned when the car pitches, rolls or crashes.
            FBuilder Kit;
            const double X=Car.Half.X,Y=Car.Half.Y,Z=Car.Half.Z;
            for(double D:{-1.,1.}){
                const V Start(-X*.43,D*Y*.932,19),End(X*.43,D*Y*.932,19.);
                Kit.Rod(Alloy,Start,End,2.5+.34*Series,8);
                Kit.Rod(Alloy,Start,Start+V(9,-D*9.,8),2.5,6);
                Kit.Rod(Alloy,End,End+V(-9,-D*9.,8),2.5,6);
            }
            Kit.Box(Alloy,X-20.,X+1.,-Y*.76,Y*.76,14.,17.+Series);
            if(Kind==3){
                const double Top=Z*1.55+4.*Series;
                for(double D:{-1.,1.})Kit.Rod(Alloy,V(-X*.79,D*Y*.45,Z*.86),V(-X*.85,D*Y*.45,Top),2.3,8);
                Kit.Box(Alloy,-X*.9,-X*.8,-Y*.79,Y*.79,Top-2.,Top+2.);
            }
            auto* Part=Car.Accent.Get();
            if(!Part){
                Part=NewObject<USLBernMesh>(A);
                A->AddInstanceComponent(Part);Part->SetupAttachment(A->GetRootComponent());
                Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
                Part->SetCanEverAffectNavigation(false);Part->SetGenerateOverlapEvents(false);
                Part->SetCullDistance(6600.f);Part->RegisterComponent();
                Car.Accent=Part;
            }
            auto& B=Kit.Parts[Alloy];
            Part->CreateMeshSection(0,B.P,B.I,B.N,B.UV,{},{},{},{},B.T,false);
            AutomotivePaint(Part,Setting);
            AutomotiveRims(Part,Body,Type);
        }
    }
    if(Rider)Rider->ClientNotice(FString::Printf(TEXT("%s %02d · %.0f km/h"),Car.ModelName,Car.Package,Car.TopSpeed*.036));
}

static void EngineFire(FVehicle& Car,AActor* A)
{
    if(Car.Ignited || Car.Bike || Car.Damage<.82 || !FApp::CanEverRender())return;
    Car.Ignited=true;
    const FVector Position(Car.Half.X*.61,0,Car.Half.Z*1.25);
    auto* W=A->GetWorld();
    auto* Light=NewObject<UPointLightComponent>(A);
    Light->ComponentTags.Add(TEXT("SL.EngineFire"));
    A->AddInstanceComponent(Light);Light->SetupAttachment(A->GetRootComponent());
    Light->SetRelativeLocation(Position+FVector(0,0,46));
    Light->SetLightColor(FLinearColor(1.f,.17f,.013f));
    Light->SetCastShadows(false);Light->SetAttenuationRadius(430.f);
    Light->SetIntensity(3900.f);Light->RegisterComponent();
    auto* Fire=NewObject<USLBernMesh>(A);
    Fire->ComponentTags.Add(TEXT("SL.EngineFire"));
    A->AddInstanceComponent(Fire);Fire->SetupAttachment(A->GetRootComponent());
    Fire->SetRelativeLocation(Position);
    Fire->SetGenerateOverlapEvents(false);Fire->SetCanEverAffectNavigation(false);
    Fire->SetCollisionEnabled(ECollisionEnabled::NoCollision);Fire->SetCastShadow(false);
    Fire->SetCullDistance(9400.f);Fire->RegisterComponent();
    auto* Material=FindObject<UMaterialInterface>(nullptr,TEXT("/Game/A_Surface_Footstep/Niagara_FX/Materials/MI_Flame.MI_Flame"));
    // The stock Niagara material takes colour from the particle renderer.
    // With a mesh emitter, tint the same alpha atlas explicitly in HDR.
    auto* Atlas=FindObject<UTexture2D>(nullptr,TEXT("/Game/A_Surface_Footstep/Niagara_FX/Textures/T_Flame_00000_6x6.T_Flame_00000_6x6"));
    auto* Film=FindObject<UMaterialInterface>(nullptr,TEXT("/Engine/EngineMaterials/Widget3DPassThrough_Translucent.Widget3DPassThrough_Translucent"));
    if(Atlas && Film){
        auto* Hot=UMaterialInstanceDynamic::Create(Film,Fire);
        Hot->SetTextureParameterValue(TEXT("SlateUI"),Atlas);
        Hot->SetScalarParameterValue(TEXT("OpacityFromTexture"),1.f);
        Hot->SetVectorParameterValue(TEXT("TintColorAndOpacity"),FLinearColor(7200.f,1220.f,58.f,.94f));
        Fire->SetMaterial(0,Hot);
    }else if(Material)Fire->SetMaterial(0,Material);
    else Fire->SetHiddenInGame(true);
    // One animated six-by-six atlas for the entire bonnet. Each tongue of
    // flame has an independent phase. No particle actors or per-frame spawns.
    const double Start=W->GetTimeSeconds();
    auto Timer=MakeShared<FTimerHandle>();
    W->GetTimerManager().SetTimer(*Timer,FTimerDelegate::CreateWeakLambda(A,
        [Timer,A,W,Lamp=TWeakObjectPtr<UPointLightComponent>(Light),Flame=TWeakObjectPtr<USLBernMesh>(Fire),
         Start,Built=false,Vertices=TArray<FVector>(),UV=TArray<FVector2D>()]()mutable{
            const double T=W->GetTimeSeconds()-Start;
            auto* Mesh=Flame.Get();
            auto* Glow=Lamp.Get();
            if(T>=14. || !Mesh || !Glow){
                // ClearTimer can release this executing delegate and its last
                // reference to the handle. Only use stack locals afterwards.
                FTimerHandle Expired=*Timer;
                W->GetTimerManager().ClearTimer(Expired);
                if(Mesh)Mesh->DestroyComponent();
                if(Glow)Glow->DestroyComponent();
                UE_LOG(LogTemp,Display,TEXT("SL_FIRE_END seconds=%.2f"),T);
                return;
            }
            const double Fade=FMath::SmoothStep(0.,.55,T)*(1.-FMath::SmoothStep(10.,14.,T));
            Glow->SetIntensity(float((4450.+770.*FMath::Sin(15.*T)+650.*FMath::Sin(37.*T))*Fade));
            const auto* PC=W->GetFirstPlayerController();
            const APlayerCameraManager* Camera=PC?PC->PlayerCameraManager.Get():nullptr;
            if(!Camera || FVector::DistSquared(Camera->GetCameraLocation(),Mesh->GetComponentLocation())>9400.*9400.)return;
            const FVector View=Mesh->GetComponentTransform().InverseTransformPosition(Camera->GetCameraLocation()).GetSafeNormal2D();
            const FVector Right(-View.Y,View.X,0.);
            const double Wind=FMath::Clamp(FVector::DotProduct(A->GetVelocity(),A->GetActorForwardVector())*.051,-20.,118.);
            Vertices.Reset(28);UV.Reset(28);
            TArray<int32> Indices;
            for(int J=0;J<7;++J){
                const int Frame=(int(T*28.)+J*13)%36;
                const double U=(Frame%6)/6.,V=(Frame/6)/6.,Edge=1./6.-.002;
                const FVector Centre((J%3-1)*17.,(J-3)*15.,-19.);
                const FVector Width=Right*(27.+12.*Fade);
                const FVector Lift(-Wind+13.*FMath::Sin(T*5.+J),0,(158.+37.*FMath::Sin(T*7.+2.*J))*Fade+6.);
                Vertices.Append({Centre-Width,Centre+Width,Centre+Width+Lift,Centre-Width+Lift});
                UV.Append({FVector2D(U+.002,V+Edge),FVector2D(U+Edge,V+Edge),FVector2D(U+Edge,V+.002),FVector2D(U+.002,V+.002)});
                if(!Built){const int I=4*J;Indices.Append({I,I+2,I+1,I,I+3,I+2});}
            }
            if(Built)Mesh->UpdateMeshSection(0,Vertices,{},UV,{},{});
            else{Mesh->CreateMeshSection(0,Vertices,Indices,{},UV,{},{},false);Built=true;}
        }),1.f/28.f,FTimerManagerTimerParameters{true,true,.01f});
    UE_LOG(LogTemp,Display,TEXT("SL_ENGINE_FIRE damage=%.2f atlas=%d tint=%d"),Car.Damage,int(Material!=nullptr),int(Atlas && Film));
}
