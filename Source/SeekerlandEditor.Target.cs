using UnrealBuildTool;

public class SeekerlandEditorTarget : TargetRules
{
    public SeekerlandEditorTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V6;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
        ExtraModuleNames.Add("Seekerland");
    }
}
