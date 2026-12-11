using UnrealBuildTool;
public class CreatureSandboxEditorTarget : TargetRules
{
    public CreatureSandboxEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V6;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
        ExtraModuleNames.Add("CreatureSandbox");
    }
}
