using UnrealBuildTool;

public class JuiceJointCityEditorTarget : TargetRules
{
    public JuiceJointCityEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        ExtraModuleNames.Add("JuiceJointCity");
    }
}