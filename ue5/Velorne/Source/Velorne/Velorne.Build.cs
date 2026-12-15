using UnrealBuildTool;

public class Velorne : ModuleRules
{
	public Velorne(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		PublicIncludePaths.Add(ModuleDirectory + "/Public");
		PublicIncludePaths.Add(ModuleDirectory + "/Core");
		PublicDependencyModuleNames.AddRange(new string[] {
			"Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput",
			"Json", "JsonUtilities", "ProceduralMeshComponent", "GameplayAbilities", "GameplayTags", "GameplayTasks",
			"SlateCore"
		});
	}
}
