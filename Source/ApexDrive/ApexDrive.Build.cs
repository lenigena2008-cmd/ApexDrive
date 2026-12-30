using UnrealBuildTool;

public class ApexDrive : ModuleRules
{
public ApexDrive(ReadOnlyTargetRules Target) : base(Target)
{
PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

PublicIncludePaths.Add(ModuleDirectory);

PublicDependencyModuleNames.AddRange(new string[]
{
"Core",
"CoreUObject",
"Engine",
"InputCore",
"EnhancedInput",
"ChaosVehicles",
"PhysicsCore",
"Niagara",
"UMG",
"AudioExtensions"
});

PrivateDependencyModuleNames.AddRange(new string[]
{
"Slate",
"SlateCore",
"RenderCore",
"RHI"
});
}
}