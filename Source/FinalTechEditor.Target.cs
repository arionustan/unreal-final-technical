using UnrealBuildTool;

public class FinalTechEditorTarget : TargetRules
{
	public FinalTechEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
		ExtraModuleNames.Add("FinalTech");
	}
}
