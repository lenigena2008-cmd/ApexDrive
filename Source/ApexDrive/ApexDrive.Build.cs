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
"RHI",
"Projects"
});

// Note Phase 7 : apres installation locale et verification des plugins officiels
// NVIDIA UE 5.5 dans Plugins/NVIDIA/, ajouter ici uniquement les modules reels
// exposes par les .uplugin correspondants (ne pas activer avant installation).
}
}