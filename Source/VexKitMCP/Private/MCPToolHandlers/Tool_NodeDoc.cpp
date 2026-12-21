// Tool: vexkit_node_doc
#include "MCPToolCommon.h"

FVexKitMCP_NodeDocResponse Handle_NodeDoc(const FVexKitMCP_NodeDocParams& P)
{
    FVexKitMCP_NodeDocResponse R;
    R.NodeType = P.NodeName;
    R.DocUrl = FString::Printf(TEXT("https://www.sidefx.com/docs/houdini/nodes/sop/%s.html"), *P.NodeName.ToLower());
    R.Hint = TEXT("Use web_fetch tool to retrieve the documentation content");
    R.SetSuccess();
    return R;
}

void Register_NodeDoc(FVexKitMCPServer& Server)
{
    REGISTER_MCP_TOOL(Server, vexkit_node_doc, "Get Houdini node documentation URL", FVexKitMCP_NodeDocParams, FVexKitMCP_NodeDocResponse, Handle_NodeDoc);
}
