// Tool: vexkit_create_node
#include "MCPToolCommon.h"

FVexKitMCP_CreateNodeResponse Handle_CreateNode(const FVexKitMCP_CreateNodeParams& P)
{
    FVexKitMCP_CreateNodeResponse R;
    auto* Asset = VexKitMCPHelpers::LoadAsset(P.GraphPath);
    if (!Asset) { R.SetError(FString::Printf(TEXT("Failed to load: %s"), *P.GraphPath)); return R; }
    
    auto* S = GEngine->GetEngineSubsystem<UVexKitAssetSubsystem>();
    if (!S) { R.SetError(TEXT("Subsystem unavailable")); return R; }
    
    TSharedPtr<FVexKitDataNode> Found;
    for (const auto& T : S->GetTemplateDataNodes())
        if (T.IsValid() && T->DefaultName.ToString().Equals(P.NodeType, ESearchCase::IgnoreCase)) { Found = T; break; }
    if (!Found) { R.SetError(FString::Printf(TEXT("Node type not found: %s"), *P.NodeType)); return R; }
    
    FGuid NewGuid = FGuid::NewGuid();
    FVexKitDataNode Copy = *Found; Copy.Guid = NewGuid; Copy.bTemplate = false;
    Copy.Position.X = P.Position.X; Copy.Position.Y = P.Position.Y;
    Asset->AddDataNode(NewGuid, Copy); Asset->MarkPackageDirty();
    
    R.NodeId = NewGuid.ToString(); R.NodeType = P.NodeType; R.SetSuccess(TEXT("created"));
    return R;
}

void Register_CreateNode(FVexKitMCPServer& Server)
{
    REGISTER_MCP_TOOL(Server, vexkit_create_node, "Create a new node in a VexKit graph", FVexKitMCP_CreateNodeParams, FVexKitMCP_CreateNodeResponse, Handle_CreateNode);
}
