// Called on the game thread at spawn or when changing a tuning package.
// Keep the factory UV atlases: Body also includes lamps and Under includes tyres.
static void AutomotiveGlass(UStaticMeshComponent* Model)
{
    static const TStrongObjectPtr<UMaterialInterface> Glass(SLFab::Load<UMaterialInterface>(
        TEXT("/Game/AutomotiveMaterials/Materials/Exterior/Glass/MI_Glass_Tinted.MI_Glass_Tinted")));
    if(!Glass.IsValid() || !IsTranslucentBlendMode(Glass->GetBlendMode()))return;
    for(int32 Slot=0;Slot<Model->GetNumMaterials();++Slot){
        auto* Original=Model->GetMaterial(Slot);
        if(Original && Original->GetName().Contains(TEXT("Glass"))){
            Model->SetMaterial(Slot,Glass.Get());
            static bool Reported=false;
            if(!Reported){
                UE_LOG(LogTemp,Display,TEXT("SL_FAB_AUTO glass=%s"),*Glass->GetName());
                Reported=true;
            }
        }
    }
}

static void AutomotivePaint(USLBernMesh* Part,int Setting)
{
    static const TStrongObjectPtr<UMaterialInterface> Silver(SLFab::Load<UMaterialInterface>(
        TEXT("/Game/AutomotiveMaterials/Materials/Exterior/CarPaint/MI_CarPaint_Silver.MI_CarPaint_Silver")));
    static const FLinearColor Tones[]={{.68f,.055f,.02f},{.02f,.27f,.36f},{.74f,.51f,.12f},
        {.14f,.41f,.21f},{.56f,.64f,.72f}};
    // The same five colourways recur across all four chassis and all ranks.
    static TStrongObjectPtr<UMaterialInstanceDynamic> Finishes[UE_ARRAY_COUNT(Tones)];
    auto& Finish=Finishes[Setting];
    if(!Finish.IsValid()){
        FLinearColor Existing;
        const bool MetallicPaint=Silver.IsValid() && Silver->GetBlendMode()==BLEND_Opaque &&
            Silver->GetVectorParameterValue(TEXT("BaseColor"),Existing);
        auto* Base=MetallicPaint?Silver.Get():FindObject<UMaterialInterface>(nullptr,
            TEXT("/Engine/TemplateResources/M_Template_Master.M_Template_Master"));
        if(!Base)return;
        Finish.Reset(UMaterialInstanceDynamic::Create(Base,GetTransientPackage()));
        if(!Finish.IsValid())return;
        if(MetallicPaint){
            Finish->SetVectorParameterValue(TEXT("BaseColor"),Tones[Setting]);
            UE_LOG(LogTemp,Display,TEXT("SL_FAB_AUTO paint=%s tone=%d"),*Silver->GetName(),Setting);
        }else{
            Finish->SetVectorParameterValue(TEXT("DiffuseColor"),Tones[Setting]);
            Finish->SetVectorParameterValue(TEXT("Color"),Tones[Setting]);
            Finish->SetScalarParameterValue(TEXT("Metallic"),.54f);
            Finish->SetScalarParameterValue(TEXT("Roughness"),.24f);
        }
    }
    Part->SetMaterial(0,Finish.Get());
}

static void AutomotiveRims(USLBernMesh* Part,UStaticMeshComponent* Body,const FString& Type)
{
    using namespace SLBernStreet;
    if(Part->GetProcMeshSection(1))return;
    static const TStrongObjectPtr<UMaterialInterface> Chrome(SLFab::Load<UMaterialInterface>(
        TEXT("/Game/AutomotiveMaterials/Materials/Exterior/Metal/MI_Metal_Chrome_01.MI_Metal_Chrome_01")));
    if(!Chrome.IsValid() || Chrome->GetBlendMode()!=BLEND_Opaque)return;

    // Rim seats measured on VehicleVarietyPack static meshes, in source cm.
    // The pickup pivot is off-centre, and the sports car has a wider rear axle.
    struct FAxle { double X,Z,Left,Right,Radius; };
    struct FFit { const TCHAR* Name; FAxle Axles[2]; };
    static constexpr FFit Fitments[]={
        {TEXT("SM_Pickup"),{{139.56,30.16,-70.3,80.4,20.5},{-115.72,30.16,-70.3,80.4,20.5}}},
        {TEXT("SM_Hatchback"),{{118.47,26.81,-77.7,79.4,18.0},{-120.04,26.81,-77.5,79.4,18.0}}},
        {TEXT("SM_SUV"),{{150.42,37.61,-88.3,88.3,21.8},{-114.14,37.61,-88.3,88.3,21.8}}},
        {TEXT("SM_SportsCar"),{{119.25,30.22,-96.4,94.7,24.4},{-135.11,34.09,-104.5,102.8,24.4}}}
    };
    constexpr int Steps=32;
    for(const auto& Fit:Fitments){
        if(Type!=Fit.Name)continue;
        FBatch Ring;
        constexpr int Vertices=4*(Steps+1)*3;
        Ring.P.Reserve(Vertices);Ring.N.Reserve(Vertices);Ring.UV.Reserve(Vertices);
        Ring.T.Reserve(Vertices);Ring.I.Reserve(4*Steps*12);
        for(const auto& Axle:Fit.Axles)for(double Y:{Axle.Left,Axle.Right}){
            const V Hub=Body->GetRelativeTransform().TransformPosition(V(Axle.X,Y,Axle.Z));
            const V Side(0,Y>0.?1.:-1.,0);
            // Shared vertices across the rolled lip keep highlights continuous.
            // Reverse the angular direction on the left to preserve winding.
            for(int Step=0;Step<=Steps;++Step){
                const double U=double(Step)/Steps;
                const double Angle=Step==Steps?0.:2.*UE_DOUBLE_PI*U;
                const V Radial(FMath::Cos(Angle),0.,Side.Y*FMath::Sin(Angle));
                const V Tangent=V::CrossProduct(Radial,Side);
                const int32 Base=Ring.P.Num();
                for(int Edge=-1;Edge<=1;++Edge){
                    const double Radius=Axle.Radius+(Edge<0?-1.15:Edge*.56);
                    Ring.P.Add(Hub+Radial*Radius+Side*(Edge==0?.88:-.16));
                    Ring.N.Add((Side+Radial*(Edge*1.35)).GetSafeNormal());
                    Ring.T.Emplace(Tangent,false);
                    Ring.UV.Emplace(U,(Radius-Axle.Radius+1.15)/(2.*UE_DOUBLE_PI*Axle.Radius));
                }
                if(Step>0)for(int32 J=Base;J<Base+2;++J)
                    Ring.I.Append({J-3,J-2,J+1,J+1,J,J-3});
            }
        }
        // One extra section on the existing non-colliding, distance-culled kit.
        Part->CreateMeshSection(1,Ring.P,Ring.I,Ring.N,Ring.UV,{},{},{},{},Ring.T,false);
        Part->SetMaterial(1,Chrome.Get());
        static bool Reported=false;
        if(!Reported){
            UE_LOG(LogTemp,Display,TEXT("SL_FAB_AUTO rims=%s"),*Chrome->GetName());
            Reported=true;
        }
        break;
    }
}
