#pragma once

#include "CoreMinimal.h"
#include "Misc/PackageName.h"
#include "UObject/UObjectGlobals.h"

// These are optional assets installed locally through Fab. Use package names
// for the cook and full object paths for the runtime import.
namespace SLFab
{
    inline constexpr TCHAR BonnetFire[] = TEXT("/Game/Fire_EXP_Vol01_Free/Niagara/Fire/Loop/NS_Sub_FireSmall_Loop_001.NS_Sub_FireSmall_Loop_001");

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
    };
#endif
}
