using UnrealBuildTool;
using System.Collections.Generic;

public class VelorneEditorTarget : TargetRules
{
	public VelorneEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V2;
		ExtraModuleNames.Add("Velorne");
	}
}
