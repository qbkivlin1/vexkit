// Tool: vexkit_refresh_nodes, vexkit_refresh_asset
#include "MCPToolCommon.h"
#include "Editor.h"
#include "Subsystems/AssetEditorSubsystem.h"

FVexKitMCP_RefreshNodesResponse Handle_RefreshNodes(const FVexKitMCP_RefreshNodesParams& P)
{
	FVexKitMCP_RefreshNodesResponse R;
	auto* S = GEngine->GetEngineSubsystem<UVexKitAssetSubsystem>();
	if (!S) { R.SetError(TEXT("Subsystem unavailable")); return R; }

	// 记录刷新前的节点名
	TSet<FName> OldNodes;
	for (const auto& T : S->GetTemplateDataNodes())
		if (T.IsValid()) OldNodes.Add(T->DefaultName);

	// 刷新
	S->RefreshTemplateDataNodes();

	// 找出新增的节点
	for (const auto& T : S->GetTemplateDataNodes())
	{
		if (T.IsValid() && !OldNodes.Contains(T->DefaultName))
		{
			R.NewNodeNames.Add(T->DefaultName.ToString());
			R.NewNodes++;
		}
	}

	R.NodeCount = S->GetTemplateDataNodes().Num();
	R.SetSuccess();
	return R;
}

FVexKitMCP_RefreshAssetResponse Handle_RefreshAsset(const FVexKitMCP_RefreshAssetParams& P)
{
	FVexKitMCP_RefreshAssetResponse R;
	R.AssetPath = P.AssetPath;

	auto* Asset = VexKitMCPHelpers::LoadAsset(P.AssetPath);
	if (!Asset) { R.SetError(FString::Printf(TEXT("Failed to load: %s"), *P.AssetPath)); return R; }

	// 检查编辑器是否打开
	if (GEditor)
	{
		auto* EditorSubsystem = GEditor->GetEditorSubsystem<UAssetEditorSubsystem>();
		if (EditorSubsystem)
		{
			IAssetEditorInstance* Editor = EditorSubsystem->FindEditorForAsset(Asset, false);
			R.bEditorOpen = (Editor != nullptr);

			// 如果编辑器打开，尝试刷新
			if (Editor)
			{
				// 通过重新聚焦来触发刷新
				EditorSubsystem->OpenEditorForAsset(Asset);
			}
		}
	}

	// Cook display 节点
	if (P.bCook)
	{
		if (auto* D = Asset->GetDisplayNodePtr())
		{
			R.bCooked = Asset->Cook(D->Guid);
			Asset->RefreshRHI();
		}
	}

	// 标记资产为脏，触发 UI 更新
	Asset->MarkPackageDirty();

	R.SetSuccess();
	return R;
}

void Register_Refresh(FVexKitMCPServer& Server)
{
	REGISTER_MCP_TOOL(Server, vexkit_refresh_nodes, "Refresh node templates after LiveCoding (re-scan all UVexKitNodeBase derived classes)", FVexKitMCP_RefreshNodesParams, FVexKitMCP_RefreshNodesResponse, Handle_RefreshNodes);
	REGISTER_MCP_TOOL(Server, vexkit_refresh_asset, "Refresh an open VexKitAsset editor to show latest changes", FVexKitMCP_RefreshAssetParams, FVexKitMCP_RefreshAssetResponse, Handle_RefreshAsset);
}
