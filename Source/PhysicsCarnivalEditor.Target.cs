using UnrealBuildTool;
using System.Collections.Generic;

public class PhysicsCarnivalEditorTarget : TargetRules
{
	public PhysicsCarnivalEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V7;

		ExtraModuleNames.AddRange( new string[] { "PhysicsCarnival" } );
	}
}
