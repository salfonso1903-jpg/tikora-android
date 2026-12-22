using UnrealBuildTool;

public class TIMESHIFT : ModuleRules
{
    public TIMESHIFT(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core", "CoreUObject", "Engine", "InputCore",
            "UMG", "Slate", "SlateCore", "AIModule", "NavigationSystem"
        });
    }
}