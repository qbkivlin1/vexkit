// Tool: vexkit_connect
#include "MCPToolCommon.h"

FVexKitMCP_ConnectResponse Handle_Connect(const FVexKitMCP_ConnectParams& P)
{
    FVexKitMCP_ConnectResponse R;
    auto* Asset = VexKitMCPHelpers::LoadAsset(P.GraphPath);
    if (!Asset) { R.SetError(FString::Printf(TEXT("Failed to load: %s"), *P.GraphPath)); return R; }
    
    auto* From = VexKitMCPHelpers::FindNode(Asset, P.FromNode);
    auto* To = VexKitMCPHelpers::FindNode(Asset, P.ToNode);
    if (!From) { R.SetError(FString::Printf(TEXT("Source not found: %s"), *P.FromNode)); return R; }
    if (!To) { R.SetError(FString::Printf(TEXT("Target not found: %s"), *P.ToNode)); return R; }
    
    while (From->OutputPins.Num() <= P.FromPin) From->OutputPins.AddDefaulted();
    while (To->InputPins.Num() <= P.ToPin) To->InputPins.AddDefaulted();
    
    FVexKitDataNodeLink Link; Link.Guid = From->Guid; Link.Index = P.FromPin;
    bool bExists = To->InputPins[P.ToPin].LinkedTo.ContainsByPredicate([&](const auto& L){ return L.Guid == Link.Guid && L.Index == Link.Index; });
    if (!bExists)
    {
        To->InputPins[P.ToPin].LinkedTo.Add(Link);
        FVexKitDataNodeLink Rev; Rev.Guid = To->Guid; Rev.Index = P.ToPin;
        From->OutputPins[P.FromPin].LinkedTo.Add(Rev);
    }
    Asset->MarkPackageDirty();
    
    R.FromNode = P.FromNode; R.ToNode = P.ToNode; R.FromPin = P.FromPin; R.ToPin = P.ToPin;
    R.SetSuccess(bExists ? TEXT("already_connected") : TEXT("connected"));
    return R;
}

void Register_Connect(FVexKitMCPServer& Server)
{
    REGISTER_MCP_TOOL(Server, vexkit_connect, "Connect two nodes in a VexKit graph", FVexKitMCP_ConnectParams, FVexKitMCP_ConnectResponse, Handle_Connect);
}
