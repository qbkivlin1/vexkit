using UnrealBuildTool;

public class VexKitEditor : ModuleRules
{
    public VexKitEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(
            new string[]
            {
                "Core", 
                "UnrealEd"
            }
        );

        PrivateDependencyModuleNames.AddRange(
            new string[]
            {
                "CoreUObject",
                "Engine",
                "AssetTools",
                "AssetDefinition",
                "GraphEditor", 
                "KismetWidgets",
                "Projects",
                "StructUtils",
                "AdvancedPreviewScene",
                "SlateCore",
                "Slate",
                "VexKit",
                "InputCore",
                "StaticMeshDescription",
                "MeshDescription",
                "RenderCore",
                "Eigen",
                "ApplicationCore"
            }
        );
    }
}