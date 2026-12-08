using UnrealBuildTool;
using System.Collections.Generic;

public class VelorneEditorTarget : TargetRules
{
	public VelorneEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V2;
		ExtraModuleNames.Add("Velorne");
		// Compilateur Visual Studio 2019 (14.29) : le compilateur le plus récent installé n'est pas pris en charge par Unreal 5.0.
		WindowsPlatform.Compiler = WindowsCompiler.VisualStudio2019;
		WindowsPlatform.CompilerVersion = "14.29.30133";
	}
}
