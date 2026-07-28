using UnrealBuildTool;

public class PhysicsCarnival : ModuleRules
{
	public PhysicsCarnival(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		// HeadMountedDisplay: UMotionControllerComponent. InputCore: EControllerHand.
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "HeadMountedDisplay" });

		PrivateDependencyModuleNames.AddRange(new string[] {  });
	}
}
