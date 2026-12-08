using UnrealBuildTool;
using System.Collections.Generic;

public class VelorneTarget : TargetRules
{
	public VelorneTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V2;
		ExtraModuleNames.Add("Velorne");
	}
}
