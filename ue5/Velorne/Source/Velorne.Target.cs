using UnrealBuildTool;
using System.Collections.Generic;

public class VelorneTarget : TargetRules
{
	public VelorneTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V2;
		ExtraModuleNames.Add("Velorne");
		// Compilateur Visual Studio 2019 (14.29) : le compilateur le plus récent installé n'est pas pris en charge par Unreal 5.0.
		WindowsPlatform.Compiler = WindowsCompiler.VisualStudio2019;
		WindowsPlatform.CompilerVersion = "14.29.30133";
	}
}
