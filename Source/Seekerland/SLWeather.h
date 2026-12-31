#pragma once

#include "BernPreview.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/DirectionalLight.h"
#include "Components/VolumetricCloudComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Engine/ExponentialHeightFog.h"
#include "HAL/IConsoleManager.h"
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
    TWeakObjectPtr<UExponentialHeightFogComponent> Haze;
    TWeakObjectPtr<UMaterialInstanceDynamic> CloudMaterial;
    float BaseCoverage=0.f;

    // Generated levels contain the atmosphere, sun and skylight. Reuse any
    // authored cloud/fog actor if present. Never attach these to a terrain tile.
    void BuildSky(AGameStateBase* Clock)
    {
        UWorld* World=Clock->GetWorld();
        FActorSpawnParameters Spawn;
        Spawn.Owner=Clock;
        Spawn.ObjectFlags|=RF_Transient;
        for(TActorIterator<ASkyAtmosphere> It(World);It;++It){
            // Lift the clear sky relative to the sunlit limestone. The
            // skylight captures this once rather than recapturing per tick.
            It->GetComponent()->SetSkyLuminanceFactor(FLinearColor(1.84f,1.66f,1.47f));
            break;
        }
        AVolumetricCloud* Bank=nullptr;
        for(TActorIterator<AVolumetricCloud> It(World);It;++It){Bank=*It;break;}
        if(!Bank)Bank=World->SpawnActor<AVolumetricCloud>(Spawn);
        if(auto* C=Bank?Bank->FindComponentByClass<UVolumetricCloudComponent>():nullptr){
            C->SetLayerBottomAltitude(1.85f);
            C->SetLayerHeight(3.55f);
            C->SetTracingStartMaxDistance(110.f);
            C->SetTracingMaxDistance(45.f);
            C->SetViewSampleCountScale(.58f);
            C->SetReflectionViewSampleCountScale(.20f);
            C->SetShadowViewSampleCountScale(.32f);
            C->SetShadowReflectionViewSampleCountScale(.12f);
            C->SetShadowTracingDistance(6.f);
            if(auto* Source=C->GetMaterial()){
                const FName Coverage(TEXT("Cloud_GlobalCoverage"));
                if(Source->GetScalarParameterValue(Coverage,BaseCoverage)){
                    if(auto* Clouds=UMaterialInstanceDynamic::Create(Source,C)){
                        C->SetMaterial(Clouds);
                        CloudMaterial=Clouds;
                        UE_LOG(LogTemp,Verbose,TEXT("SL_CLOUD material=%s base=%.3f"),*Source->GetName(),BaseCoverage);
                    }
                }
            }
        }
        AExponentialHeightFog* Fog=nullptr;
        for(TActorIterator<AExponentialHeightFog> It(World);It;++It){Fog=*It;break;}
        if(!Fog)Fog=World->SpawnActor<AExponentialHeightFog>(FVector(0,0,3600),FRotator::ZeroRotator,Spawn);
        if(Fog){
            auto* F=Fog->GetComponent();
            F->SetFogHeightFalloff(.145f);
            F->SetStartDistance(4200.f);
            F->SetFogMaxOpacity(.32f);
            F->SetDirectionalInscatteringStartDistance(10500.f);
            F->SetDirectionalInscatteringExponent(7.f);
            F->SetVolumetricFog(false);
            Haze=F;
        }
        auto CVar=[](const TCHAR* Key){
            const auto* Var=IConsoleManager::Get().FindConsoleVariable(Key);
            return Var?Var->GetInt():-1;
        };
        UE_LOG(LogTemp,Display,TEXT("SL_LOOK clouds=%d fog=%d gi=%d diffuse=%d reflections=%d vsm=%d"),
            int(Bank!=nullptr && CVar(TEXT("r.VolumetricCloud"))>0),int(Haze.IsValid()),
            CVar(TEXT("r.DynamicGlobalIlluminationMethod")),CVar(TEXT("r.Lumen.DiffuseIndirect.Allow")),
            CVar(TEXT("r.ReflectionMethod")),CVar(TEXT("r.Shadow.Virtual.Enable")));
    }

    void Apply(double ServerSeconds, bool bDusk) const
    {
        if (!std::isfinite(ServerSeconds)) return;
        // Start as the light returns after the shower.
        const float Phase = static_cast<float>(std::fmod(std::max(0.0, ServerSeconds) + 232.0, 420.0));
        const auto S = AtPhase(Phase);
        if(auto* Clouds=CloudMaterial.Get()){
            // The engine's coverage is a signed noise offset (default -0.2).
            // Preserve its negative clear-sky range between showers.
            Clouds->SetScalarParameterValue(TEXT("Cloud_GlobalCoverage"),
                FMath::Clamp(BaseCoverage+.048f+.17f*S.CloudCover,-1.f,1.f));
        }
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
        if(auto* F=Haze.Get()){
            // Light is metered in EV100. Scale the distant veil with the sun,
            // otherwise a fixed RGB fog becomes a black band on a bright day.
            const float Air=bDusk?3.1f:S.SunLux*.032f;
            F->SetFogDensity(S.HazeDensity);
            F->SetFogInscatteringColor(FLinearColor(.54f*Air,.70f*Air,.91f*Air));
            // Unlike the ambient term, the renderer already multiplies this
            // coefficient by the sun's luminance, including in sky captures.
            F->SetDirectionalInscatteringColor(FLinearColor(.018f,.014f,.010f));
        }
        if (auto* L = Sun.Get())
        {
            const FRotator Angle = bDusk ? FRotator(-5.5,7.,0.) : FRotator(-24.,-47.,0.);
            if(auto* Owner=L->GetOwner())
                if(!Owner->GetActorRotation().Equals(Angle,.05)) Owner->SetActorRotation(Angle);
            L->SetLightColor(bDusk ? FLinearColor(1.f,.55f,.32f) : FLinearColor(1.f,.902f+.043f*S.CloudCover,.787f+.082f*S.CloudCover));
            L->SetIntensity(bDusk ? 260.f : S.SunLux*.98f);
        }
        if (auto* L = Sky.Get())
        {
            L->SetLightColor(bDusk ? FLinearColor(.52f,.68f,1.f) : FLinearColor(.90f,.951f,1.f));
            L->SetIntensity(S.SkyScale*(bDusk ? .29f : 1.48f+.17f*S.CloudCover));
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

    B.BuildSky(Clock);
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
