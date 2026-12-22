using UnrealBuildTool;

public class JuiceJointCityTarget : TargetRules
{
    public JuiceJointCityTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        ExtraModuleNames.Add("JuiceJointCity");
    }
}