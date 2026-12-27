using UnrealBuildTool;

public class SeekerlandTarget : TargetRules
{
    public SeekerlandTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V6;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
        ExtraModuleNames.Add("Seekerland");
    }
}
