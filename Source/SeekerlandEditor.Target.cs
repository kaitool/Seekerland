using UnrealBuildTool;

public class SeekerlandEditorTarget : TargetRules
{
    public SeekerlandEditorTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("Seekerland");
    }
}
