// Tool: vexkit_get_graph
#include "MCPToolCommon.h"

FVexKitMCP_GetGraphResponse Handle_GetGraph(const FVexKitMCP_GetGraphParams& P)
{
    FVexKitMCP_GetGraphResponse R;
    auto* Asset = VexKitMCPHelpers::LoadAsset(P.GraphPath);
    if (!Asset) { R.SetError(FString::Printf(TEXT("Failed to load: %s"), *P.GraphPath)); return R; }
    
    for (const auto& Pair : Asset->DataNodeMap)
    {
        const auto& N = Pair.Value.Get<FVexKitDataNode>();
        FVexKitMCP_GraphNodeInfo I;
        I.Id = N.Guid.ToString(); I.Type = N.DefaultName.ToString(); I.Category = N.DefaultCategory.ToString();
        I.bIsDisplay = N.bDisplay; I.bIsBypassed = N.bBypass;
        I.Position.X = N.Position.X; I.Position.Y = N.Position.Y;
        I.InputPinCount = N.InputPins.Num(); I.OutputPinCount = N.OutputPins.Num(); I.Log = N.Log;
        R.Nodes.Add(I);
        
        for (int32 i = 0; i < N.InputPins.Num(); ++i)
            for (const auto& L : N.InputPins[i].LinkedTo)
            { FVexKitMCP_ConnectionInfo C; C.FromNode = L.Guid.ToString(); C.FromPin = L.Index; C.ToNode = N.Guid.ToString(); C.ToPin = i; R.Connections.Add(C); }
    }
    R.NodeCount = R.Nodes.Num(); R.ConnectionCount = R.Connections.Num(); R.SetSuccess();
    return R;
}

void Register_GetGraph(FVexKitMCPServer& Server)
{
    REGISTER_MCP_TOOL(Server, vexkit_get_graph, "Get the structure of a VexKit graph", FVexKitMCP_GetGraphParams, FVexKitMCP_GetGraphResponse, Handle_GetGraph);
}
