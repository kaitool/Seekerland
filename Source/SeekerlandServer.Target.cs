using UnrealBuildTool;

public class SeekerlandServerTarget : TargetRules
{
    public SeekerlandServerTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Server;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("Seekerland");
    }
}
