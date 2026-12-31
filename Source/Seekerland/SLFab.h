#pragma once

#include "CoreMinimal.h"
#include "Components/RectLightComponent.h"
#include "Components/SpotLightComponent.h"
#include "GameFramework/Actor.h"
#include "Misc/App.h"
#include "Misc/PackageName.h"
#include "UObject/UObjectGlobals.h"

// These are optional assets installed locally through Fab. Use package names
// for the cook and full object paths for the runtime import.
namespace SLFab
{
    inline constexpr TCHAR BonnetFire[] = TEXT("/Game/Fire_EXP_Vol01_Free/Niagara/Fire/Loop/NS_Sub_FireSmall_Loop_001.NS_Sub_FireSmall_Loop_001");

    inline constexpr TCHAR Stoneware[] = TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_MugStoneware.SM_TerrazzoCafeCounterStarter_MugStoneware");
    inline constexpr TCHAR Napkin[] = TEXT("/Game/ParisianStreet/Meshes/SM_SeatingKit_Napkin_C.SM_SeatingKit_Napkin_C");
    inline constexpr TCHAR Leather[] = TEXT("/Game/ParisianStreet/Meshes/SM_BookKit_Leather_B.SM_BookKit_Leather_B");
    inline constexpr TCHAR Paperback[] = TEXT("/Game/ParisianStreet/Meshes/SM_BookKit_Paperback_D.SM_BookKit_Paperback_D");
    inline constexpr TCHAR Recycling[] = TEXT("/Game/Seekerland/CityProps/SM_RecyclingStation.SM_RecyclingStation");

    // Local fixtures follow the scene owner's lifetime. No actors, ticking or
    // rescanning the streamed world. A key uses one short-range shadow frustum.
    inline void Mount(ULocalLightComponent* Light,AActor* Owner,FVector Source,FQuat Aim,
                      float Lumens,float Reach,float Kelvin,float Distance,bool Key)
    {
        Owner->AddInstanceComponent(Light);
        Light->SetupAttachment(Owner->GetRootComponent());
        Light->SetMobility(EComponentMobility::Movable);
        const FTransform Frame=Owner->GetActorTransform();
        Light->SetRelativeLocationAndRotation(Frame.InverseTransformPosition(Source),Frame.InverseTransformRotation(Aim));
        Light->SetIntensityUnits(ELightUnits::Lumens);
        Light->SetIntensity(Lumens);
        Light->SetAttenuationRadius(Reach);
        Light->SetUseTemperature(true);
        Light->SetTemperature(Kelvin);
        Light->SetIndirectLightingIntensity(.34f);
        Light->SetVolumetricScatteringIntensity(.06f);
        Light->SetMaxDrawDistance(Distance);
        Light->SetMaxDistanceFadeRange(FMath::Min(Distance*.32f,620.f));
        Light->SetCastShadows(Key);
        if(Key){
            Light->ShadowResolutionScale=.55f;
            Light->SetShadowBias(.37f);
            Light->ContactShadowLengthInWS=true;
            Light->ContactShadowLength=15.f;
            Light->ContactShadowCastingIntensity=.68f;
        }
        Light->RegisterComponent();
    }

    inline void Spot(AActor* Owner,FVector Source,FVector Target,float Lumens,float Reach,
                     float Kelvin,float Distance,bool Key=false)
    {
        if(!FApp::CanEverRender() || !Owner || Owner->GetNetMode()==NM_DedicatedServer)return;
        auto* Light=NewObject<USpotLightComponent>(Owner);
        Light->SetUseInverseSquaredFalloff(true);
        Light->SetOuterConeAngle(Key?49.f:61.f);
        Light->SetInnerConeAngle(Key?23.f:27.f);
        Light->SetSourceRadius(Key?11.f:7.f);
        Light->SetSoftSourceRadius(5.f);
        Mount(Light,Owner,Source,(Target-Source).ToOrientationQuat(),Lumens,Reach,Kelvin,Distance,Key);
    }

    // The local Y axis follows the long edge of the actual diffuser.
    inline void Strip(AActor* Owner,FVector Source,FVector Edge,float Width,float Height,
                      float Lumens,float Reach,float Kelvin,float Distance)
    {
        if(!FApp::CanEverRender() || !Owner || Owner->GetNetMode()==NM_DedicatedServer)return;
        auto* Light=NewObject<URectLightComponent>(Owner);
        Light->SetSourceWidth(Width);
        Light->SetSourceHeight(Height);
        Light->SetBarnDoorAngle(55.f);
        Light->SetBarnDoorLength(18.f);
        Mount(Light,Owner,Source,FRotationMatrix::MakeFromXY(-FVector::UpVector,Edge).ToQuat(),
              Lumens,Reach,Kelvin,Distance,false);
    }

    inline bool Exists(const TCHAR* ObjectPath)
    {
        return FPackageName::DoesPackageExist(FPackageName::ObjectPathToPackageName(FString(ObjectPath)));
    }

    template<class T> T* Load(const TCHAR* ObjectPath)
    {
        return Exists(ObjectPath) ? LoadObject<T>(nullptr, ObjectPath) : nullptr;
    }

#if WITH_EDITOR
    // Keep the entry points narrow. Unreal discovers their dependencies.
    // In particular never cook whole demo levels or the Fab cache.
    inline constexpr const TCHAR* OptionalPackages[] = {
        TEXT("/Game/Fire_EXP_Vol01_Free/Niagara/Fire/Loop/NS_Sub_FireSmall_Loop_001"),
        TEXT("/Game/WaterPlane/Lake/Materials/M_LakeWater_01"),
        TEXT("/Game/AutomotiveMaterials/Materials/Exterior/CarPaint/MI_CarPaint_Silver"),
        TEXT("/Game/AutomotiveMaterials/Materials/Exterior/Glass/MI_Glass_Tinted"),
        TEXT("/Game/AutomotiveMaterials/Materials/Exterior/Metal/MI_Metal_Chrome_01"),
        TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_CakeDomeStnd"),
        TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_CroissantTray"),
        TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_CupSaucerPair"),
        TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_GooseneckKtl"),
        TEXT("/Game/PatioGardenCafe8/Meshes/SM_A_05_Terracotta_Planter_Olive_Tree"),
        TEXT("/Game/PatioGardenCafe8/Meshes/SM_A_02_Round_Patio_Bistro_Table"),
        TEXT("/Game/TwinmotionMaterials/Materials/Concrete/MI_FineConcrete01"),
        TEXT("/Game/TwinmotionMaterials/Materials/Metal/MI_BrushedAluminium01"),
        TEXT("/Game/TwinmotionMaterials/Materials/Wood/MI_Paneling01"),
        TEXT("/Game/ChaosDrift/Audio/Tires/SW_TireSqueak"),
        TEXT("/Game/ChaosDrift/Audio/Collision/SW_Impact_1"),
        TEXT("/Game/ChaosDrift/Audio/Collision/SW_Impact_2"),
        TEXT("/Game/ChaosDrift/Audio/Collision/SW_Impact_3"),
        TEXT("/Game/ChaosDrift/Effects/FXS_TireSmoke"),
        TEXT("/Game/ChaosDrift/Blueprints/ChaosDriftVehicles/Exotic/Physics/CT_TorqueCurve_Exotic"),
        TEXT("/Game/ParisianStreet/Meshes/SM_WindowKit_Window_3m_A"),
        TEXT("/Game/ParisianStreet/Meshes/SM_WindowKit_Window_3m_B"),
        TEXT("/Game/ParisianStreet/Meshes/SM_WindowKit_Window_3m_C"),
        TEXT("/Game/ParisianStreet/Meshes/SM_WindowKit_Window_3m_D"),
        TEXT("/Game/ParisianStreet/Meshes/SM_WindowKit_Window_3m_E"),
        TEXT("/Game/ParisianStreet/Meshes/SM_PlanterKit_Box_A"),
        TEXT("/Game/ParisianStreet/Meshes/SM_PlanterKit_Pot_A"),
        TEXT("/Game/ParisianStreet/Meshes/SM_Fern_clump_A"),
        TEXT("/Game/ParisianStreet/Meshes/SM_BookKit_Leather_A"),
        TEXT("/Game/ParisianStreet/Meshes/SM_BookKit_Paperback_C"),
        TEXT("/Game/ParisianStreet/Meshes/SM_SeatingKit_GlassPicardie_A"),
        TEXT("/Game/ParisianStreet/Meshes/SM_BookKit_Milkcrate"),
        TEXT("/Game/PatioGardenCafe8/Meshes/SM_A_03_Woven_Cafe_Bistro_Chair"),
        TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_EspressoDual"),
        TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_TartPlatterSt"),
        TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_MugStoneware"),
        TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_CarafePourSet"),
        TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_PourOverRack"),
        TEXT("/Game/VehicleVarietyPack/Skeletons/SK_Pickup"),
        TEXT("/Game/VehicleVarietyPack/Skeletons/SK_SUV"),
        TEXT("/Game/VehicleVarietyPack/Skeletons/SK_SportsCar"),
        TEXT("/Game/VehicleVarietyPack/Skeletons/SK_Hatchback"),
        TEXT("/Game/ChaosDrift/Blueprints/ChaosDriftVehicles/Interceptor/Physics/CT_TorqueCurve_Interceptor"),
        TEXT("/Game/ChaosDrift/Blueprints/ChaosDriftVehicles/Tuner/Physics/CT_TorqueCurve_TunerCar"),
        TEXT("/Game/PatioGardenCafe8/Meshes/SM_A_04_Striped_Canvas_Market_Umbrella"),
        TEXT("/Game/ParisianStreet/Meshes/SM_BookKit_Leather_B"),
        TEXT("/Game/ParisianStreet/Meshes/SM_BookKit_Paperback_D"),
        TEXT("/Game/ParisianStreet/Meshes/SM_SeatingKit_Napkin_C"),
        TEXT("/Game/PatioGardenCafe8/Meshes/SM_A_01_Slatted_Teak_Garden_Bench"),
        TEXT("/Game/PatioGardenCafe8/Meshes/SM_A_06_Hanging_Lantern_Bollard_Post"),
        TEXT("/Game/PatioGardenCafe8/Meshes/SM_A_07_Stone_Garden_Water_Fountain"),
        TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_TblRoundTrav"),
        TEXT("/Game/TerrazzoCafeCounterStarter/Meshes/SM_TerrazzoCafeCounterStarter_ChairSculptWd"),
    };
#endif
}
