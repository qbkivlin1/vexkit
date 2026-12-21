using UnrealBuildTool;

public class VexKitMCP : ModuleRules
{
    public VexKitMCP(ReadOnlyTargetRules Target) : base(Target)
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
                "Slate",
                "SlateCore",
                "InputCore",
                "Json",
                "JsonUtilities",
                "WebSockets",
                "HTTP",
                "Sockets",
                "Networking",
                "VexKit",
                "VexKitEditor",
                "AssetTools",
                "AssetRegistry",
                "RenderCore",
                "RHI",
                "Eigen",
                "LiveCoding"
            }
        );
    }
}
