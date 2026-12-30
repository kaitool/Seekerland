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
    TWeakObjectPtr<UMaterialInstanceDynamic> Soil, Roof, Stone, Street, Marking, Walk, Setts, Panes;
    TWeakObjectPtr<UDirectionalLightComponent> Sun;
    TWeakObjectPtr<USkyLightComponent> Sky;

    void Apply(double ServerSeconds, bool bDusk) const
    {
        if (!std::isfinite(ServerSeconds)) return;
        // Start as the light returns after the shower.
        const float Phase = static_cast<float>(std::fmod(std::max(0.0, ServerSeconds) + 232.0, 420.0));
        const auto S = AtPhase(Phase);
        static const FName Wetness(TEXT("Wetness"));
        if (auto* M = Soil.Get()) M->SetScalarParameterValue(Wetness, S.Soil);
        if (auto* M = Roof.Get()) M->SetScalarParameterValue(Wetness, S.Roof);
        if (auto* M = Stone.Get()) M->SetScalarParameterValue(Wetness, S.Stone);
        if (auto* M = Street.Get()) M->SetScalarParameterValue(Wetness, .62f*S.Soil+.38f*S.Roof);
        if (auto* M = Setts.Get()) M->SetScalarParameterValue(Wetness, .71f*S.Soil+.29f*S.Stone);
        if (auto* M = Walk.Get()) M->SetScalarParameterValue(Wetness, .43f*S.Soil+.57f*S.Stone);
        if (auto* M = Marking.Get()) M->SetScalarParameterValue(Wetness, .62f*S.Soil+.38f*S.Roof);
        if (auto* M = Panes.Get()){
            static const FName Twilight(TEXT("Twilight"));
            M->SetScalarParameterValue(Wetness, .74f*S.Roof+.26f*S.Stone);
            M->SetScalarParameterValue(Twilight,bDusk?1.f:0.f);
        }
        if (auto* L = Sun.Get())
        {
            const FRotator Angle = bDusk ? FRotator(-5.5,7.,0.) : FRotator(-24.,-47.,0.);
            if(auto* Owner=L->GetOwner())
                if(!Owner->GetActorRotation().Equals(Angle,.05)) Owner->SetActorRotation(Angle);
            L->SetLightColor(bDusk ? FLinearColor(1.f,.55f,.32f) : FLinearColor(1.f,.937f,.861f));
            L->SetIntensity(bDusk ? 260.f : S.SunLux*.86f);
        }
        if (auto* L = Sky.Get())
        {
            L->SetLightColor(bDusk ? FLinearColor(.52f,.68f,1.f) : FLinearColor(.972f,.991f,1.f));
            L->SetIntensity(S.SkyScale*(bDusk ? .26f : 2.05f));
        }
    }
};

// Called once per Bern game state on the game thread. No replicated weather data.
inline bool BuildSurvey(AGameStateBase* Clock, UMaterialInterface* Soil,
                        UMaterialInterface* Roof, UMaterialInterface* Stone,
                        UMaterialInterface* Street = nullptr, UMaterialInterface* Marking = nullptr,
                        UMaterialInterface* Walk = nullptr, UMaterialInterface* Setts = nullptr,
                        UMaterialInterface* Panes = nullptr)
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
    if (Street) B.Street = UMaterialInstanceDynamic::Create(Street, GetTransientPackage());
    if (Panes) B.Panes = UMaterialInstanceDynamic::Create(Panes, GetTransientPackage());
    if (Setts) B.Setts = UMaterialInstanceDynamic::Create(Setts, GetTransientPackage());
    if (Walk) B.Walk = UMaterialInstanceDynamic::Create(Walk, GetTransientPackage());
    if (Marking) B.Marking = UMaterialInstanceDynamic::Create(Marking, GetTransientPackage());
    if (!BuildBern(World, B.Soil.Get(), B.Roof.Get(), B.Stone.Get(), B.Street.Get(), B.Marking.Get(), B.Walk.Get(), B.Setts.Get(), B.Panes.Get())) return false;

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

    B.Apply(Clock->GetServerWorldTimeSeconds(),Clock->ActorHasTag(TEXT("SL_Dusk")));
    FTimerHandle Handle;
    const auto Refresh = FTimerDelegate::CreateWeakLambda(Clock, [Clock, B]()
    {
        B.Apply(Clock->GetServerWorldTimeSeconds(),Clock->ActorHasTag(TEXT("SL_Dusk")));
    });
    World->GetTimerManager().SetTimer(Handle, Refresh, .5f, true);
    return true;
}
}
