// DroneExplorer.Target.cs - Cible de build pour le jeu (standalone)

using UnrealBuildTool;
using System.Collections.Generic;

public class DroneExplorerTarget : TargetRules
{
	public DroneExplorerTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("DroneExplorer");
	}
}
