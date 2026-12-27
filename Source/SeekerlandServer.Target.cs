using UnrealBuildTool;

public class SeekerlandServerTarget : TargetRules
{
    public SeekerlandServerTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Server;
        DefaultBuildSettings = BuildSettingsVersion.V6;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
        ExtraModuleNames.Add("Seekerland");
    }
}
