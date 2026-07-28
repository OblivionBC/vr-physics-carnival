using UnrealBuildTool;
using System.Collections.Generic;

public class PhysicsCarnivalTarget : TargetRules
{
	public PhysicsCarnivalTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V7;

		ExtraModuleNames.AddRange( new string[] { "PhysicsCarnival" } );
	}
}
