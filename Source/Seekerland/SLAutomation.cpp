#include "CoreMinimal.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "SLField.h"
#include "SLRunner.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerStart.h"
#include "GameFramework/PlayerController.h"
#include "Misc/AutomationTest.h"
#include "ProceduralMeshComponent.h"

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
    TestTrue(TEXT("Survey package loaded"),State->bSurveyLoaded);
    int32 Cells = 0, Starts = 0;
    for (TActorIterator<AActor> It(World); It; ++It)
    {
        if (auto* Mesh = Cast<UProceduralMeshComponent>(It->GetRootComponent()))
        {
            ++Cells;
            TestTrue(TEXT("Camera collision"),Mesh->GetCollisionResponseToChannel(ECC_Camera)==ECR_Block);
            TestNotNull(TEXT("Terrain surface"),Mesh->GetMaterial(0));
        }
        if (It->IsA<APlayerStart>()) ++Starts;
    }
    TestTrue(TEXT("Expected survey cells"),Cells==16 || Cells==128);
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
