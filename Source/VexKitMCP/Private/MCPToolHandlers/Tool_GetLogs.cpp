// Tool: vexkit_get_logs
#include "MCPToolCommon.h"

FVexKitMCP_GetLogsResponse Handle_GetLogs(const FVexKitMCP_GetLogsParams& P)
{
    FVexKitMCP_GetLogsResponse R;
    auto* Asset = VexKitMCPHelpers::LoadAsset(P.GraphPath);
    if (!Asset) { R.SetError(FString::Printf(TEXT("Failed to load: %s"), *P.GraphPath)); return R; }
    
    if (!P.NodeId.IsEmpty())
    {
        auto* Node = VexKitMCPHelpers::FindNode(Asset, P.NodeId);
        if (!Node) { R.SetError(TEXT("Node not found")); return R; }
        R.NodeId = Node->Guid.ToString(); R.Log = Node->Log; R.ParameterLog = Node->LogParameterChanged;
    }
    else
    {
        for (const auto& Pair : Asset->DataNodeMap)
        {
            const auto& N = Pair.Value.Get<FVexKitDataNode>();
            if (N.Log.IsEmpty()) continue;
            FVexKitMCP_NodeLogInfo L; L.NodeId = N.Guid.ToString(); L.NodeType = N.DefaultName.ToString(); L.Log = N.Log;
            R.Logs.Add(L);
        }
    }
    R.SetSuccess();
    return R;
}

void Register_GetLogs(FVexKitMCPServer& Server)
{
    REGISTER_MCP_TOOL(Server, vexkit_get_logs, "Get logs from node execution", FVexKitMCP_GetLogsParams, FVexKitMCP_GetLogsResponse, Handle_GetLogs);
}
