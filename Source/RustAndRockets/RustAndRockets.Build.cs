// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class RustAndRockets : ModuleRules
{
	public RustAndRockets(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { "AIModule", "AnimGraphRuntime", "Core", "CoreUObject", "Engine", "EnhancedInput", "InputCore", "NavigationSystem", "Niagara", "UMG"});

		// Uncomment if you are using Slate UI
		PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
