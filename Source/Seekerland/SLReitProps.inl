// Props in local centimetres. Use the mesh footprint centre even for offset
// pivots. The local FBX add-on is optional and has no effect on route collision.
void ReitDressing()
{
    if(!FApp::CanEverRender() || Host->GetNetMode()==NM_DedicatedServer)return;
    HallFrame();
    struct FLocation{ V Foot; double Yaw,Size; };
    auto Group=[&](const TCHAR* Package,std::initializer_list<FLocation> Points){
        const FString Base(Package);
        const FSoftObjectPath Path(Base+TEXT(".")+FPackageName::GetShortName(Base));
        if(!FPackageName::DoesPackageExist(Base))return;
        TArray<FTransform> Spots;
        for(const auto& Item:Points){
            const FRotator Rot(0,Along.Rotation().Yaw+Item.Yaw,0);
            Spots.Emplace(Rot,At(Item.Foot),V(Item.Size));
        }
        const TWeakObjectPtr<AActor> Owner(Host);
        auto Attach=[Owner,Path,Spots](){
            auto* Actor=Owner.Get();
            auto* Model=Cast<UStaticMesh>(Path.ResolveObject());
            if(!Actor || !Actor->GetRootComponent() || !Model)return;
            const FBox B=Model->GetBoundingBox();
            const V Extent=B.GetSize();
            const double SpanXY=FMath::Max(Extent.X,Extent.Y);
            if(SpanXY<.01 || Extent.Z>SpanXY*9.)return;
            // Cooked materials cannot acquire an ISM permutation at runtime.
            // Preserve the original Fab surface on each incompatible prop.
            bool CanBatch=Spots.Num()>1 && !Model->GetStaticMaterials().IsEmpty();
            if(CanBatch)for(const FStaticMaterial& Slot:Model->GetStaticMaterials()){
                if(!Slot.MaterialInterface || !Slot.MaterialInterface->GetUsageByFlag(MATUSAGE_InstancedStaticMeshes)){
                    CanBatch=false;
                    break;
                }
            }
            auto Setup=[Actor,Model](UStaticMeshComponent* Part){
                Actor->AddInstanceComponent(Part);
                Part->SetupAttachment(Actor->GetRootComponent());
                Part->SetMobility(EComponentMobility::Static);
                Part->SetStaticMesh(Model);
                Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
                Part->SetCanEverAffectNavigation(false);
                Part->SetGenerateOverlapEvents(false);
            };
            auto* Batch=CanBatch?NewObject<UInstancedStaticMeshComponent>(Actor):nullptr;
            if(Batch){ Setup(Batch); Batch->SetCullDistances(4770,7900); }
            const V Pivot(B.GetCenter().X,B.GetCenter().Y,B.Min.Z);
            for(const auto& Site:Spots){
                const double K=Site.GetScale3D().X/SpanXY;
                const FQuat R=Site.GetRotation();
                const V Center=Site.GetLocation()-Actor->GetActorLocation()-R.RotateVector(Pivot*K);
                const FTransform Relative(R,Center,V(K));
                if(Batch)Batch->AddInstance(Relative);
                else{
                    auto* Part=NewObject<UStaticMeshComponent>(Actor);
                    Setup(Part);
                    Part->SetRelativeTransform(Relative);
                    Part->SetCullDistance(7900.f);
                    Part->RegisterComponent();
                }
            }
            if(Batch)Batch->RegisterComponent();
            UE_LOG(LogTemp,Display,TEXT("SL_REIT_PROP %s x%d instanced=%d"),*Model->GetName(),Spots.Num(),Batch?1:0);
        };
        if(Path.ResolveObject())Attach();
        else if(UAssetManager::IsInitialized())UAssetManager::GetStreamableManager().RequestAsyncLoad(
            Path,FStreamableDelegate::CreateLambda(Attach));
    };
    Group(TEXT("/Game/Seekerland/CityProps/SM_Bike_Rack"),{{{-3670,2434,1},3,211},{{625,2619,1},0,251}});
    Group(TEXT("/Game/Seekerland/CityProps/SM_Bench"),{{{-2680,2771,1},2,121},{{-2175,2771,1},-4,121}});
    Group(TEXT("/Game/Seekerland/CityProps/SM_Wooden_Pallet_Double_Deck"),{{{1294,-2270,1.6},91,120}});
    Group(TEXT("/Game/Seekerland/CityProps/SM_Wooden_Pallet_Single_Deck"),{{{-1294,-2282,1.6},2,120}});
    Group(TEXT("/Game/Seekerland/CityProps/SM_Wooden_Pallet_Short_Double_Deck"),{{{1293,-2271,17.85},87,115}});
    Group(TEXT("/Game/RestaurantScene/Meshes/SM_NewsPaper"),{{{-1652,-1398,76.6},21,35},{{-1649,-2385,76.4},-12,31},{{1178,16,104.6},5,37}});
    Group(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_2"),{{{-1653,-1879,76.1},9,8},{{-1627,-2902,76.2},11,8}});
    Group(TEXT("/Game/RestaurantScene/Meshes/SM_PlantPot"),{{{-1516,-1034,1.2},12,51},{{-1513,-3186,1.2},-4,54}});
}
