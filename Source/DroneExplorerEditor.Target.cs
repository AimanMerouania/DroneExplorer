// DroneExplorerEditor.Target.cs - Cible de build pour l'éditeur

using UnrealBuildTool;
using System.Collections.Generic;

public class DroneExplorerEditorTarget : TargetRules
{
	public DroneExplorerEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("DroneExplorer");
	}
}
