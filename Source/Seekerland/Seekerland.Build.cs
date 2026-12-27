using UnrealBuildTool;

public class Seekerland : ModuleRules
{
    public Seekerland(ReadOnlyTargetRules target) : base(target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] {
            "Core", "CoreUObject", "Engine", "InputCore", "ProceduralMeshComponent"
        });
        PrivateDependencyModuleNames.AddRange(new[] { "RenderCore", "RHI", "ImageCore" });
    }
}
