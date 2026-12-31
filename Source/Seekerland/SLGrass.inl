// Included inside SLRegion::FGrid. A 9 m square divides the 126 m survey tile
// exactly. The 5x5 window follows the local lens, including photo tripods.
#define SL_FLORA_GRASS
#include "SLFlora.inl"
#undef SL_FLORA_GRASS

static constexpr int32 GrassSpan=900,GrassSide=5,GrassSamples=7;
static_assert(12600%GrassSpan==0);
struct FGrassPatch {
    FIntPoint Key{MAX_int32,MAX_int32};
    TWeakObjectPtr<AActor> Tile;
    TWeakObjectPtr<UInstancedStaticMeshComponent> Instances;
    TWeakObjectPtr<UInstancedStaticMeshComponent> Herbs;
    void Reset(FIntPoint Next,AActor* Parent){
        if(auto* Old=Instances.Get())Old->DestroyComponent();
        if(auto* Old=Herbs.Get())Old->DestroyComponent();
        Instances.Reset();Herbs.Reset();Key=Next;Tile=Parent;
    }
};
FGrassPatch Meadow[GrassSide*GrassSide];

// Road paint and gravel intentionally have no physics. Cache conservative
// 1 m coverage from the actual clipped faces, including unlisted side alleys.
// One bit per square and only for painted cells. No extra world queries.
static constexpr int32 PavingSide=126;
TMap<FIntPoint,TBitArray<>> HardCover;
void ReservePaving(FIntPoint Origin,const FInk& Layer){
    auto& Mask=HardCover.FindOrAdd(Origin);
    if(Mask.Num()==0)Mask.Init(false,PavingSide*PavingSide);
    auto Bin=[](double V){return FMath::Clamp(FMath::FloorToInt32(V*.01),0,PavingSide-1);};
    for(int32 I=0;I+2<Layer.Triangles.Num();I+=3){
        const auto* T=Layer.Triangles.GetData()+I;
        const auto& A=Layer.Points[T[0]];
        const auto& B=Layer.Points[T[1]];
        const auto& C=Layer.Points[T[2]];
        constexpr double Verge=116.; // rotated 162 cm square, including the corners
        const int32 Left=Bin(FMath::Min3(A.X,B.X,C.X)-Verge);
        const int32 Right=Bin(FMath::Max3(A.X,B.X,C.X)+Verge);
        const int32 Bottom=Bin(FMath::Max3(A.Y,B.Y,C.Y)+Verge);
        for(int32 J=Bin(FMath::Min3(A.Y,B.Y,C.Y)-Verge);J<=Bottom;++J)
            Mask.SetRange(J*PavingSide+Left,Right-Left+1,true);
    }
}

static int32 GrassSlot(FIntPoint Key){
    auto Wrap=[](int32 V){return (V%GrassSide+GrassSide)%GrassSide;};
    return Wrap(Key.X)+GrassSide*Wrap(Key.Y);
}

void StreamGrass(UWorld* W){
    if(!FApp::CanEverRender() || W->GetNetMode()==NM_DedicatedServer || Cover.Num()<2250008)return;
    auto* PC=W->GetFirstPlayerController();
    if(!PC || !PC->IsLocalController() || !PC->GetPawn())return;
    FVector Eye;FRotator Look;
    PC->GetPlayerViewPoint(Eye,Look);
    const int32 GridX=FMath::FloorToInt32(Eye.X/GrassSpan),GridY=FMath::FloorToInt32(Eye.Y/GrassSpan);
    // No work between block crossings once the camera neighbourhood is full.
    FIntPoint Pick(0,0);
    double Best=1.e18;
    constexpr int32 Radius=GrassSide/2;
    for(int32 Y=GridY-Radius;Y<=GridY+Radius;++Y)for(int32 X=GridX-Radius;X<=GridX+Radius;++X){
        const FIntPoint Key(X,Y);
        const auto& Existing=Meadow[GrassSlot(Key)];
        if(Existing.Key==Key && Existing.Tile.IsValid())continue;
        const FVector Centre((X+.5)*GrassSpan,(Y+.5)*GrassSpan,0);
        const double Score=FVector::DistSquared2D(Eye,Centre);
        if(Score<Best){Pick=Key;Best=Score;}
    }
    if(Best>=1.e18)return;
    const double Before=FPlatformTime::Seconds();
    const FIntPoint Origin(FMath::FloorToInt32(Pick.X*GrassSpan/12600.)*12600,
                           FMath::FloorToInt32(Pick.Y*GrassSpan/12600.)*12600);
    const auto* Tile=Cells.FindByPredicate([Origin](const FCell& Cell){
        return Cell.Centre.X==Origin.X+6300 && Cell.Centre.Y==Origin.Y+6300;
    });
    auto& Patch=Meadow[GrassSlot(Pick)];
    if(!Tile){
        // Cache a missing survey key at the boundary, otherwise every
        // sweep would retry this one slot and starve the remaining grass.
        Patch.Reset(Pick,PC);
        return;
    }
    AActor* Owner=Tile->Owner.Get();
    auto* Mesh=Owner?Cast<UProceduralMeshComponent>(Owner->GetRootComponent()):nullptr;
    auto* Ground=Mesh?Mesh->GetProcMeshSection(0):nullptr;
    if(!Ground || !Mesh->IsRegistered())return;
    // Wait for this tile's paths, never an unrelated district. A pending
    // async street batch still owns the raw paint until its final slice.
    if((Decor && DecorBase.Get()==Mesh && Decor->Street) ||
       RoadQueue.ContainsByPredicate([Mesh](const FRoadWork& Job){return Job.Base.Get()==Mesh;}))return;
    Patch.Reset(Pick,Owner);
    auto* Source=DistrictAsset<UStaticMesh>(TreePaths[9]);
    if(!Source || !Source->GetRenderData())return;
    const auto Bounds=Source->GetBoundingBox();
    const FVector Span=Bounds.GetSize();
    const double Width=FMath::Max(Span.X,Span.Y);
    if(Span.Z<.1 || Width<.1)return;
    const FVector Base=Mesh->GetComponentLocation();
    const auto* Mask=HardCover.Find(Origin);
    FCollisionQueryParams Query(NAME_None,true);
    Query.bReturnFaceIndex=true;
    // One mixed plot per row. Flowers and broad leaves replace grass samples,
    // never add probes, and share a single extra batch in these five plots.
    const bool Flowers=(Pick.Y%2)==0;
    UStaticMesh* Herb=(Pick.X+2*Pick.Y)%GrassSide==0 ?
        DistrictAsset<UStaticMesh>(TreePaths[Flowers?10:8]):nullptr;
    const FBox HerbBox=Herb && Herb->GetRenderData()?Herb->GetBoundingBox():FBox(ForceInit);
    const FVector HerbSize=HerbBox.GetSize();
    const double HerbWidth=FMath::Max(HerbSize.X,HerbSize.Y);
    TArray<FTransform> Blades,Plants;
    Blades.Reserve(GrassSamples*GrassSamples);
    const FVector Up=FVector::UpVector;
    FVector Pivot=Bounds.GetCenter();Pivot.Z=Bounds.Min.Z;
    for(int32 I=0;I<GrassSamples*GrassSamples;++I){
        // Fixed seeds per sample, independent of visit order, FPS and occupancy.
        FRandomStream Random(int32(uint32(Pick.X)*73856093u ^ uint32(Pick.Y)*19349663u ^ uint32(I)*83492791u));
        const double U=Random.FRand();
        const double V=Random.FRand();
        const FVector Top((Pick.X+(I%GrassSamples+.24+.52*U)/GrassSamples)*GrassSpan,
                          (Pick.Y+(I/GrassSamples+.24+.52*V)/GrassSamples)*GrassSpan,21200.);
        const int32 GX=FMath::RoundToInt32(Top.X/200.)+1000,GY=FMath::RoundToInt32(Top.Y/200.)+250;
        if(GX<0 || GX>=1500 || GY<0 || GY>=1500 || (Cover[8+GX+GY*1500]<74 && Top.Y<=48000.))continue;
        const int32 X=FMath::FloorToInt32((Top.X-Origin.X)*.01);
        const int32 Y=FMath::FloorToInt32((Top.Y-Origin.Y)*.01);
        if((Mask && (*Mask)[X+PavingSide*Y]) || FloraPaving(Top) || InRoad(FVector(Top.X,Top.Y,0),116.))continue;
        // A roof, bridge, arcade or upper platform above the soil wins the ray.
        // Ignore moving vehicles and people so revisiting produces the same lawn.
        FHitResult Hit;
        if(!W->LineTraceSingleByObjectType(Hit,Top,Top-Up*24600.,FCollisionObjectQueryParams(ECC_WorldStatic),Query) ||
           Hit.GetComponent()!=Mesh || Hit.FaceIndex<0 || Hit.ImpactNormal.Z<.88 ||
           Hit.FaceIndex>=Ground->ProcIndexBuffer.Num()/3)continue;
        const FVector Foot=Hit.ImpactPoint;
        double Water=0.;
        if(Aare::Surface(Foot,false,Water) || NearestSeat(Foot+Up*92.)!=INDEX_NONE)continue;
        const auto* Face=Ground->ProcIndexBuffer.GetData()+Hit.FaceIndex*3;
        const auto& A=Ground->ProcVertexBuffer[Face[0]];
        const auto& B=Ground->ProcVertexBuffer[Face[1]];
        const auto& C=Ground->ProcVertexBuffer[Face[2]];
        const FVector Weights=FMath::ComputeBaryCentric2D(Foot-Base,A.Position,B.Position,C.Position);
        const double Leaf=Weights.X*A.UV1.X+Weights.Y*B.UV1.X+Weights.Z*C.UV1.X;
        if(Leaf<.52 || Leaf>1.01)continue;
        // Connected swathes of high and recently cut grass cross patch seams.
        const double Swell=.5+.5*FMath::Sin(Foot.X*.009+FMath::Sin(Foot.Y*.012))*FMath::Cos(Foot.Y*.007);
        const double Tuft=FMath::SmoothStep(.5,1.,Leaf)*(.15+.55*Swell+.30*Random.FRand());
        const double Scale=(113.+49.*Tuft)/Width;
        const FVector Size(Scale,Scale,(12.+21.*Tuft)/Span.Z);
        const FQuat Rotate=FQuat::FindBetweenNormals(Up,Hit.ImpactNormal)*FQuat(Up,Random.FRand()*2.*PI);
        if(HerbWidth>.1 && HerbSize.Z>.1 && Tuft>.32 && Random.FRand()<.17f){
            FVector Root=HerbBox.GetCenter();Root.Z=HerbBox.Min.Z;
            const double Spread=(Flowers?58.:76.)/HerbWidth;
            const FVector H(Spread,Spread,((Flowers?29.:19.)+13.*Tuft)/HerbSize.Z);
            Plants.Emplace(Rotate,Foot-Base-Up*1.4-Rotate.RotateVector(Root*H),H);
        }else Blades.Emplace(Rotate,Foot-Base-Up*1.8-Rotate.RotateVector(Pivot*Size),Size);
    }
    auto Plant=[&](UStaticMesh* Model,const TArray<FTransform>& Batch){
        if(Batch.IsEmpty())return static_cast<UInstancedStaticMeshComponent*>(nullptr);
        auto* Group=NewObject<UInstancedStaticMeshComponent>(Owner);
        Owner->AddInstanceComponent(Group);
        Group->SetupAttachment(Mesh);
        Group->SetMobility(EComponentMobility::Static);
        Group->SetStaticMesh(Model);
        Group->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Group->SetGenerateOverlapEvents(false);
        Group->SetCanEverAffectNavigation(false);
        Group->SetCastShadow(false);
        Group->SetWorldPositionOffsetDisableDistance(840);
        Group->SetCullDistances(1230,1780);
        Group->AddInstances(Batch,false,false,false);
        Group->RegisterComponent();
        return Group;
    };
    Patch.Instances=Plant(Source,Blades);
    Patch.Herbs=Plant(Herb,Plants);
#if !UE_BUILD_SHIPPING
    if(!Blades.IsEmpty() || !Plants.IsEmpty())
        UE_LOG(LogTemp,Verbose,TEXT("SL_GRASS patch=%d,%d instances=%d herbs=%d"),Pick.X,Pick.Y,Blades.Num()+Plants.Num(),Plants.Num());
#endif
    // Preserve the tile scheduler's single-work-item budget on expensive frames.
    const double After=FPlatformTime::Seconds();
    if(After-Before>.0015)EndTileWork(Before,After);
}
