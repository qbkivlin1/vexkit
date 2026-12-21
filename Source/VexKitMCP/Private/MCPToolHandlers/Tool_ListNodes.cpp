// Tool: vexkit_list_nodes
#include "MCPToolCommon.h"

FVexKitMCP_ListNodesResponse Handle_ListNodes(const FVexKitMCP_ListNodesParams& P)
{
    FVexKitMCP_ListNodesResponse R;
    auto* S = GEngine->GetEngineSubsystem<UVexKitAssetSubsystem>();
    if (!S) { R.SetError(TEXT("Subsystem unavailable")); return R; }
    
    TMap<FString, int32> CatCount;
    for (const auto& T : S->GetTemplateDataNodes())
    {
        if (!T.IsValid()) continue;
        FString Cat = T->DefaultCategory.ToString(), Name = T->DefaultName.ToString();
        if (!P.Category.IsEmpty() && !Cat.Equals(P.Category, ESearchCase::IgnoreCase)) continue;
        FVexKitMCP_NodeInfo I; I.Name = Name; I.Category = Cat; I.Class = T->Klass ? T->Klass->GetName() : TEXT("");
        R.Nodes.Add(I); CatCount.FindOrAdd(Cat)++;
    }
    for (auto& Pair : CatCount) { FVexKitMCP_CategoryInfo C; C.Name = Pair.Key; C.NodeCount = Pair.Value; R.Categories.Add(C); }
    R.Count = R.Nodes.Num(); R.SetSuccess();
    return R;
}

void Register_ListNodes(FVexKitMCPServer& Server)
{
    REGISTER_MCP_TOOL(Server, vexkit_list_nodes, "List all available VexKit node types", FVexKitMCP_ListNodesParams, FVexKitMCP_ListNodesResponse, Handle_ListNodes);
}
