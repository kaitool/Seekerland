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
    Group(TEXT("/Game/RestaurantScene/Meshes/SM_NewsPaper"),{{{-1654,-1395,76.3},21,31},{{-1659,-2412,76.3},-12,27},{{1178,16,104.3},5,37}});
    Group(TEXT("/Game/RestaurantScene/Meshes/SM_Winebottle_2"),{{{-1653,-1879,76.1},9,8},{{-1660,-2897,76.1},11,8}});
    Group(TEXT("/Game/RestaurantScene/Meshes/SM_CoffeMug"),{{{-1666,-1889,76.1},-61,13},{{-1665,-2921,76.1},28,13},{{-1133,297,104.1},55,13}});
    Group(TEXT("/Game/RestaurantScene/Meshes/SM_Plate2"),{{{-1640,-1912,76.1},17,24},{{-1142,268,104.1},23,24}});
    Group(TEXT("/Game/RestaurantScene/Meshes/SM_PlantPot"),{{{-1516,-1034,1.2},12,51},{{-1513,-3186,1.2},-4,54}});
    // Each return crate surrounds four of the bottles already standing on the
    // bar. Their centres run along Y at 14 cm intervals, so turn the long side.
    if(SLFab::Exists(FCafeKit::Crate)){
        QuartierProp(FCafeKit::Crate,V(1219,87,104),21.6,90.,60.);
        QuartierProp(FCafeKit::Crate,V(-1219,-133,104),21.6,90.,60.);
    }
    if(SLFab::Exists(FCafeKit::Glass)){
        QuartierProp(FCafeKit::Glass,V(1113,89,104),9.,12.,9.);
        QuartierProp(FCafeKit::Glass,V(1128,98,104),9.,37.,9.);
        QuartierProp(FCafeKit::Glass,V(-1119,-136,104),9.,16.,9.);
        QuartierProp(FCafeKit::Glass,V(-1649,-1362,76),8.,8.,8.);
    }
    if(SLFab::Exists(FCafeKit::Jug))QuartierProp(FCafeKit::Jug,V(1149,94,104),20.,-95.,19.);
    // A few long fronds among the original planting, inside the timber edges.
    if(SLFab::Exists(FCafeKit::Fern)){
        QuartierProp(FCafeKit::Fern,V(-2401,-3092,51),49.,-37.,98.);
        QuartierProp(FCafeKit::Fern,V(-2447,-2101,51),43.,24.,85.);
        QuartierProp(FCafeKit::Fern,V(-2408,-1259,51),54.,11.,106.);
    }
    // Small optional props off the walking lines. Footprint size is in cm.
    Group(TEXT("/Game/Seekerland/CityProps/SM_BrokenBollard"),{{{-2990,3516,1},9,39},{{-4220,3836,1},-28,39}});
    // Fit the concourse props directly to its own lower level, under the tracks.
    Frame(V(-92110,-21346,3647),V(-86451,-22739,3647));
    Group(TEXT("/Game/Seekerland/CityProps/SM_Suitcase"),{{{1887,-2615,7.75},28,48},{{4405,-4505,7.75},-16,44}});
    Group(TEXT("/Game/Seekerland/CityProps/SM_RecyclingStation"),{{{4371,-2344,7.75},90,115}});
    Group(TEXT("/Game/Seekerland/CityProps/SM_SecurityBin"),{{{1915,-1508,7.75},-90,52}});
    HallFrame();

    // Layer small painted marks over the original masonry, keeping the older
    // wall art visible when the optional loose source ZIP was never imported.
    auto Print=[&](const TCHAR* Short,V P,double Width,double Height,int Stack){
        const FString Package=FString(TEXT("/Game/Seekerland/CityProps/M_Paint_"))+Short;
        if(!FPackageName::DoesPackageExist(Package))return;
        const FSoftObjectPath Material(Package+TEXT(".")+FPackageName::GetShortName(Package));
        const TWeakObjectPtr<AActor> Owner(Host);
        const V Location=At(P);
        const FRotator Angle=FRotationMatrix::MakeFromXY(-Out,-V::UpVector).Rotator();
        auto Apply=[Owner,Material,Location,Angle,Width,Height,Stack](){
            auto* Actor=Owner.Get();
            auto* Paint=Cast<UMaterialInterface>(Material.ResolveObject());
            if(!Actor || !Actor->GetRootComponent() || !Paint)return;
            auto* Mark=NewObject<UDecalComponent>(Actor);
            Actor->AddInstanceComponent(Mark);
            Mark->SetupAttachment(Actor->GetRootComponent());
            Mark->SetRelativeLocationAndRotation(Location-Actor->GetActorLocation(),Angle);
            Mark->DecalSize=V(4.,Height*.5,Width*.5);
            Mark->SetSortOrder(Stack);
            Mark->SetFadeScreenSize(.014f);
            Mark->SetDecalMaterial(Paint);
            Mark->RegisterComponent();
        };
        if(Material.ResolveObject())Apply();
        else if(UAssetManager::IsInitialized())UAssetManager::GetStreamableManager().RequestAsyncLoad(
            Material,FStreamableDelegate::CreateLambda(Apply));
    };
    Print(TEXT("ScratchTag_02"),V(-2249,-3515,215),151,54,6);
    Print(TEXT("Marker_02"),V(-1609,-3515,63),105,64,7);
    Print(TEXT("StencilFigure_01"),V(-2004,-3507,111),73,141,5);
    Print(TEXT("Throwup_01"),V(556,2542,147),461,170,4);
    // Neubrückstrasse. The two lower layers cross shutter joints.
    const V Start=At(V(-3840,-800,0)),Side=Out;
    Frame(Start,Start+Side);
    Print(TEXT("Drips_03"),V(620,15,161),217,116,5);
    Print(TEXT("TagCluster_03"),V(1824,15,206),260,122,6);
    // Skatepark, broad face of the brake pier beside the bowl.
    const V Pier(-81273,-66160,ReitGround),U=V(402,-916,0).GetSafeNormal2D(),W=V::UpVector^U;
    Frame(Pier-U*2423,Pier-U*2423-W);
    Print(TEXT("BuffedOver_02"),V(280,0,315),690,157,4);
    Print(TEXT("PieceWide_01"),V(240,0,321),605,148,5);
    Print(TEXT("TagCluster_03"),V(-594,0,315),374,190,5);
    HallFrame();
}
