// DroneExplorer.Build.cs - Regles de compilation du module DroneExplorer

using UnrealBuildTool;

public class DroneExplorer : ModuleRules
{
	public DroneExplorer(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput"
		});
	}
}
