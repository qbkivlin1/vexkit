// Tool: vexkit_list_implemented_nodes
#include "MCPToolCommon.h"

FVexKitMCP_ListImplementedNodesResponse Handle_ListImplementedNodes()
{
    FVexKitMCP_ListImplementedNodesResponse R;
    auto* S = GEngine->GetEngineSubsystem<UVexKitAssetSubsystem>();
    if (!S) { R.SetError(TEXT("Subsystem unavailable")); return R; }
    
    for (const auto& T : S->GetTemplateDataNodes()) if (T.IsValid()) R.TotalCount++;
    R.SetSuccess();
    return R;
}

void Register_ListImplementedNodes(FVexKitMCPServer& Server)
{
    REGISTER_MCP_TOOL_NO_PARAMS(Server, vexkit_list_implemented_nodes, "List all implemented VexKit nodes grouped by category", FVexKitMCP_ListImplementedNodesResponse, Handle_ListImplementedNodes);
}
