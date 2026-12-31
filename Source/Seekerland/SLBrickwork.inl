// Low freestanding construction walls in the Schützenmatte yard. A solid
// wall is one solid box. Only a real vehicle strike creates rigid bodies.
static AActor* MasonryPiece(UWorld* W,FVector At,FRotator Facing,FVector Half,bool Intact)
{
    auto* Master=FindObject<UMaterialInterface>(nullptr,TEXT("/Engine/TemplateResources/M_Template_Master.M_Template_Master"));
    auto* Piece=Master?W->SpawnActor<AActor>():nullptr;
    if(!Piece)return nullptr;
    auto* Hull=NewObject<UBoxComponent>(Piece);
    Piece->AddInstanceComponent(Hull);Piece->SetRootComponent(Hull);
    Hull->InitBoxExtent(Half);Hull->SetMobility(EComponentMobility::Movable);
    Hull->SetGenerateOverlapEvents(false);
    Hull->SetCollisionProfileName(Intact?TEXT("BlockAllDynamic"):TEXT("PhysicsActor"));
    Hull->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Hull->SetCanEverAffectNavigation(false);
    Hull->RegisterComponent();
    SLBernStreet::FBuilder Wall;
    Wall.Host=Piece;
    const int Rows=Intact?3:1,Cols=Intact?5:1;
    for(int I=0;I<Rows;++I)for(int J=0;J<Cols;++J){
        const double L=J*66.-Half.Y,Z=I*32.-Half.Z;
        Wall.Box((I+J)%3?SLBernStreet::KilnRed:SLBernStreet::OchreBrick,-Half.X,Half.X,L+.7,L+65.3,Z+.5,Z+31.5);
    }
    if(Intact){
        Piece->Tags.Add(TEXT("SL.LooseBrick"));
        Wall.Box(SLBernStreet::GraniteBase,-Half.X+1.,Half.X-1.,-Half.Y,Half.Y,-Half.Z,Half.Z);
    }
    Wall.Commit(Master,Master,13200.f);
    Piece->SetActorLocationAndRotation(At,Facing,false,nullptr,ETeleportType::TeleportPhysics);
    if(Intact){
        YardWear(Piece);
        SLRegion::ApplyPatina(Piece,TEXT("WallScuffs_02"),
            Piece->GetActorTransform().TransformPosition(FVector(-Half.X,47,-21)),
            Facing,119.,34.,2.,1,.37f);
    }
    return Piece;
}

static void YardWalls(UWorld* W)
{
    if(!FApp::CanEverRender() || W->GetNetMode()!=NM_Standalone)return;
    int Count=0;
    for(const FVector& Place:{FVector(-77300,-61750,3438),FVector(-79200,-58700,3438),FVector(-86550,-62350,3438)}){
        const FRotator Facing(0,Place.Y<-62000.?14.:47.,0);
        if(W->OverlapBlockingTestByChannel(Place,Facing.Quaternion(),ECC_Pawn,FCollisionShape::MakeBox(FVector(60,235,45))))continue;
        if(MasonryPiece(W,Place,Facing,FVector(15.,165.,48.),true))++Count;
    }
    UE_LOG(LogTemp,Display,TEXT("SL_YARD walls=%d"),Count);
}

static bool SplitWall(AActor* Wall,const FVector& Direction,double Speed)
{
    if(!Wall || Speed<730. || !Wall->ActorHasTag(TEXT("SL.LooseBrick")))return false;
    UWorld* W=Wall->GetWorld();
    const FTransform Frame=Wall->GetActorTransform();
    const FRotator Facing=Wall->GetActorRotation();
    Wall->SetActorEnableCollision(false);
    Wall->Destroy();
    for(int I=0;I<3;++I)for(int J=-2;J<=2;++J){
        const FVector At=Frame.TransformPosition(FVector(0,66.*J,(I-1)*32.));
        auto* Piece=MasonryPiece(W,At,Facing,FVector(14.8,32.7,15.7),false);
        if(!Piece)continue;
        Piece->SetLifeSpan(9.f+.35f*I);
        auto* Block=CastChecked<UBoxComponent>(Piece->GetRootComponent());
        Block->SetCollisionResponseToChannel(ECC_Pawn,ECR_Ignore);
        Block->SetCollisionResponseToChannel(ECC_Camera,ECR_Ignore);
        Block->SetSimulatePhysics(true);
        const FVector Kick=Direction*FMath::Min(1120.,Speed*(.32+I*.06-.04*FMath::Abs(J)))+
            Facing.RotateVector(FVector(0,J*(63.+I*11.),148.+I*95.));
        Block->AddImpulse(Kick,NAME_None,true);
        Block->AddAngularImpulseInRadians(FVector(J*2.,6.+I,J*3.),NAME_None,true);
    }
    UE_LOG(LogTemp,Display,TEXT("SL_BREAK pieces=15 kmh=%.2f"),Speed*.036);
    return true;
}
