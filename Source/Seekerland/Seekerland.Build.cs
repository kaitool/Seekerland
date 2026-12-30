using UnrealBuildTool;

public class Seekerland : ModuleRules
{
    public Seekerland(ReadOnlyTargetRules target) : base(target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] {
            "Core", "CoreUObject", "Engine", "PhysicsCore", "ChaosVehicles", "InputCore", "ProceduralMeshComponent"
        });
        PrivateDependencyModuleNames.AddRange(new[] { "RenderCore", "RHI", "ImageCore", "Niagara" });
        if (target.Type == TargetType.Editor && target.Platform == UnrealTargetPlatform.Mac)
        {
            PrivateDependencyModuleNames.AddRange(new[] { "UATHelper", "UnrealEd" });
        }
    }
}
