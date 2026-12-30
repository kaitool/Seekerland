#include "CoreMinimal.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "BernPreview.h"
#include "SLField.h"
#include "SLRunner.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerStart.h"
#include "GameFramework/PlayerController.h"
#include "HAL/FileManager.h"
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBernSurveySmoke, "Seekerland.Bern.Survey",
    EAutomationTestFlags::ClientContext | EAutomationTestFlags::EngineFilter)

bool FBernSurveySmoke::RunTest(const FString& Parameters)
{
    UWorld* World = nullptr;
    for (const FWorldContext& Context : GEngine->GetWorldContexts())
    {
        UWorld* Candidate = Context.World();
        if (Candidate && Candidate->IsGameWorld() && Candidate->GetMapName().EndsWith(TEXT("Bern")))
        {
            World = Candidate;
            break;
        }
    }
    if (!TestNotNull(TEXT("Bern game world"),World)) return false;
    const auto* State = World->GetGameState<ASLFieldState>();
    if (!TestNotNull(TEXT("Replicated field state"),State)) return false;
    if (!TestTrue(TEXT("Survey package loaded"),State->bSurveyLoaded)) return false;

    // Read only the package header. The streamed grid owns the actual index.
    // In a static preview the game keeps weak references to its original owners.
    const FString Folder = FPaths::ProjectContentDir()/TEXT("Geo/Bern");
    const bool Regional = FPaths::FileExists(Folder/TEXT("region.bin"));
    const FString Path = Folder/(Regional ? TEXT("region.bin") : TEXT("preview.bin"));
    TUniquePtr<FArchive> Header(IFileManager::Get().CreateFileReader(*Path));
    if (!TestTrue(TEXT("Survey header readable"),Header && Header->TotalSize()>=8)) return false;
    uint8 Magic[4]{};
    int32 Declared = 0;
    Header->Serialize(Magic,4);
    *Header << Declared;
    if (!TestTrue(TEXT("Survey header valid"),!Header->IsError() && !FMemory::Memcmp(Magic,"SL01",4) && Declared>0))
        return false;

    const auto Grid = SLRegion::GridFor(World);
    const auto* Cells = Regional ? (Grid ? &Grid->Cells : nullptr)
                                 : SLRegion::PreviewCells.Find(TWeakObjectPtr<UWorld>(World));
    if (!TestNotNull(TEXT("Survey index for this world"),Cells)) return false;
    TestEqual(TEXT("Indexed survey cells"),Cells->Num(),Declared);

    // This is a fresh-start smoke test. Focus completes the collision apron
    // synchronously. More distant tiles may arrive at any point afterwards.
    TSet<AActor*> Owners;
    int32 Required = 0, Ready = 0, Loaded = 0, Registered = 0, Surfaces = 0, Blocking = 0;
    for (const auto& Cell : *Cells)
    {
        const bool Mandatory = SLRegion::FGrid::Required(Cell,SLRegion::FGrid::StartPoint,true);
        Required += int32(Mandatory);
        AActor* Owner = Cell.Owner.Get();
        if (!Owner && !Mandatory) continue;
        const FString Where = FString::Printf(TEXT("Survey cell (%.0f, %.0f)"),Cell.Centre.X,Cell.Centre.Y);
        if (!Owner)
        {
            AddError(Where+TEXT(" has no owner in the required start area"));
            continue;
        }
        ++Loaded;
        Owners.Add(Owner);
        auto* Mesh = Cast<USLBernMesh>(Owner->GetRootComponent());
        if (!TestNotNull(Where+TEXT(" terrain root"),Mesh)) continue;
        const auto* Ground = Mesh->GetProcMeshSection(0);
        const bool Bound = Owner->GetWorld()==World && Mesh->GetOwner()==Owner &&
            Mesh->IsRegistered() && Mesh->GetComponentLocation().Equals(Cell.Centre-FVector(6300,6300,0),.5);
        const bool Surface = IsValid(Mesh->GetMaterial(0));
        const bool Solid = Ground && Ground->bEnableCollision && Ground->ProcIndexBuffer.Num()>=3 &&
            Mesh->IsPhysicsStateCreated() && Mesh->IsQueryCollisionEnabled() &&
            Mesh->GetCollisionObjectType()==ECC_WorldStatic &&
            Mesh->GetCollisionResponseToChannel(ECC_Camera)==ECR_Block &&
            Mesh->GetCollisionResponseToChannel(ECC_Pawn)==ECR_Block;
        TestTrue(Where+TEXT(" registered at indexed origin"),Bound);
        TestTrue(Where+TEXT(" terrain material"),Surface);
        TestTrue(Where+TEXT(" terrain blocks pawn and camera"),Solid);
        Registered += int32(Bound);
        Surfaces += int32(Surface);
        Blocking += int32(Solid);
        if (Mandatory && Bound && Surface && Solid) ++Ready;
    }
    UE_LOG(LogTemp,Display,TEXT("SL_SURVEY declared=%d indexed=%d required=%d ready=%d loaded=%d owners=%d registered=%d surfaces=%d blocking=%d"),
        Declared,Cells->Num(),Required,Ready,Loaded,Owners.Num(),Registered,Surfaces,Blocking);
    TestTrue(TEXT("Start area present in the index"),Required>0);
    TestEqual(TEXT("Ready mandatory survey cells"),Ready,Required);
    TestEqual(TEXT("Unique loaded survey owners"),Owners.Num(),Loaded);
    int32 Starts = 0;
    for (TActorIterator<APlayerStart> It(World); It; ++It) ++Starts;
    TestEqual(TEXT("Two duel starts"),Starts,2);
    for (const FVector Ground : {FVector(3200,-8400,3365),FVector(3400,-8000,3379)})
    {
        FHitResult Hit;
        const FVector Up(0,0,60);
        FCollisionObjectQueryParams Objects(ECC_WorldStatic);
        const bool Found = World->LineTraceSingleByObjectType(Hit,Ground+Up,Ground-Up,Objects);
        TestTrue(TEXT("Walkable start elevation"),Found && FMath::Abs(Hit.ImpactPoint.Z-Ground.Z)<2.);
    }
    const auto* Controller = World->GetFirstPlayerController();
    TestTrue(TEXT("Possessed runner"),Controller && Cast<ASLRunner>(Controller->GetPawn())!=nullptr);
    return !HasAnyErrors();
}
#endif
