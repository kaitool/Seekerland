#pragma once

#include "BernPreview.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "EngineUtils.h"
#include "GameFramework/GameStateBase.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/App.h"
#include "TimerManager.h"
#include "SeekerAtmosphere.h"
#include <cmath>

namespace SLWeather
{
struct FSurveyBindings
{
    TWeakObjectPtr<UMaterialInstanceDynamic> Soil, Roof, Stone;
    TWeakObjectPtr<UDirectionalLightComponent> Sun;
    TWeakObjectPtr<USkyLightComponent> Sky;

    void Apply(double ServerSeconds) const
    {
        if (!std::isfinite(ServerSeconds)) return;
        const float Phase = static_cast<float>(std::fmod(std::max(0.0, ServerSeconds), 420.0));
        const auto S = AtPhase(Phase);
        static const FName Wetness(TEXT("Wetness"));
        if (auto* M = Soil.Get()) M->SetScalarParameterValue(Wetness, S.Soil);
        if (auto* M = Roof.Get()) M->SetScalarParameterValue(Wetness, S.Roof);
        if (auto* M = Stone.Get()) M->SetScalarParameterValue(Wetness, S.Stone);
        if (auto* L = Sun.Get()) L->SetIntensity(S.SunLux);
        if (auto* L = Sky.Get()) L->SetIntensity(S.SkyScale);
    }
};

// Called once per Bern game state on the game thread. No replicated weather data.
inline bool BuildSurvey(AGameStateBase* Clock, UMaterialInterface* Soil,
                        UMaterialInterface* Roof, UMaterialInterface* Stone)
{
    UWorld* World = Clock ? Clock->GetWorld() : nullptr;
    if (!World) return false;
    if (World->GetNetMode() == NM_DedicatedServer || !FApp::CanEverRender())
        return BuildBern(World, Soil, Roof, Stone);

    // The mesh sections keep the shared instances alive. Timer bindings are weak.
    FSurveyBindings B;
    if (Soil) B.Soil = UMaterialInstanceDynamic::Create(Soil, Clock);
    if (Roof) B.Roof = UMaterialInstanceDynamic::Create(Roof, Clock);
    if (Stone) B.Stone = UMaterialInstanceDynamic::Create(Stone, Clock);
    if (!BuildBern(World, B.Soil.Get(), B.Roof.Get(), B.Stone.Get())) return false;

    // Only the generated map's primary atmospheric sun and movable sky.
    for (TActorIterator<ADirectionalLight> It(World); It; ++It)
    {
        auto* L = Cast<UDirectionalLightComponent>(It->GetLightComponent());
        if (L && L->IsUsedAsAtmosphereSunLight() && L->GetAtmosphereSunLightIndex() == 0
            && L->GetMobility() == EComponentMobility::Movable)
        {
            B.Sun = L;
            break;
        }
    }
    for (TActorIterator<ASkyLight> It(World); It; ++It)
    {
        auto* L = It->GetLightComponent();
        if (L && L->GetMobility() == EComponentMobility::Movable)
        {
            B.Sky = L;
            break;
        }
    }

    if (!B.Sun.IsValid() || !B.Sky.IsValid())
        UE_LOG(LogTemp, Warning, TEXT("SL Bern weather is missing a movable sun or sky light."));
    if (!B.Soil.IsValid() || !B.Roof.IsValid() || !B.Stone.IsValid())
        UE_LOG(LogTemp, Warning, TEXT("SL Bern weather is missing one or more surface materials."));

    B.Apply(Clock->GetServerWorldTimeSeconds());
    FTimerHandle Handle;
    const auto Refresh = FTimerDelegate::CreateWeakLambda(Clock, [Clock, B]()
    {
        B.Apply(Clock->GetServerWorldTimeSeconds());
    });
    World->GetTimerManager().SetTimer(Handle, Refresh, .5f, true);
    return true;
}
}
