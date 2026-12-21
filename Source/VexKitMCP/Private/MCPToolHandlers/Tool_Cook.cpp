// Tool: vexkit_cook
#include "MCPToolCommon.h"

FVexKitMCP_CookResponse Handle_Cook(const FVexKitMCP_CookParams& P)
{
    FVexKitMCP_CookResponse R;
    auto* Asset = VexKitMCPHelpers::LoadAsset(P.GraphPath);
    if (!Asset) { R.SetError(FString::Printf(TEXT("Failed to load: %s"), *P.GraphPath)); return R; }

    FGuid Target;
    if (!P.NodeId.IsEmpty()) FGuid::Parse(P.NodeId, Target);
    else if (auto* D = Asset->GetDisplayNodePtr()) Target = D->Guid;
    if (!Target.IsValid()) { R.SetError(TEXT("No valid node to cook")); return R; }

    // 设置 display flag（如果指定了 NodeId）
    if (!P.NodeId.IsEmpty() && Asset->IsDataNodeExist(Target))
    {
        // 清除旧的 display flag
        if (auto* OldDisplay = Asset->GetDisplayNodePtr())
        {
            OldDisplay->bDisplay = false;
        }
        // 设置新的 display flag
        Asset->GetDataNode(Target).bDisplay = true;
    }

    R.bSuccess = Asset->Cook(Target); R.NodeId = Target.ToString();
    if (Asset->IsDataNodeExist(Target)) R.Log = Asset->GetDataNode(Target).Log;

    // 刷新 RHI 和编辑器 UI
    Asset->RefreshRHI();
    VexKitMCPHelpers::RefreshAssetEditor(Asset);

    R.SetSuccess(R.bSuccess ? TEXT("success") : TEXT("failed"));
    return R;
}

void Register_Cook(FVexKitMCPServer& Server)
{
    REGISTER_MCP_TOOL(Server, vexkit_cook, "Cook (execute) a node or the display node", FVexKitMCP_CookParams, FVexKitMCP_CookResponse, Handle_Cook);
}
