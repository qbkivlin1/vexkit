// Tool: vexkit_inspect_geo
#include "MCPToolCommon.h"

FVexKitMCP_InspectGeoResponse Handle_InspectGeo(const FVexKitMCP_InspectGeoParams& P)
{
    FVexKitMCP_InspectGeoResponse R;
    auto* Asset = VexKitMCPHelpers::LoadAsset(P.GraphPath);
    if (!Asset) { R.SetError(FString::Printf(TEXT("Failed to load: %s"), *P.GraphPath)); return R; }
    
    auto* Node = P.NodeId.IsEmpty() ? Asset->GetDisplayNodePtr() : VexKitMCPHelpers::FindNode(Asset, P.NodeId);
    if (!Node) { R.SetError(TEXT("Node not found")); return R; }
    
    R.NodeId = Node->Guid.ToString(); R.NodeType = Node->DefaultName.ToString();
    R.OutputCount = Node->GeoInput.Outputs.Num();
    if (R.OutputCount == 0) { R.SetSuccess(); return R; }
    
    FVexKit_Geo& Geo = Node->GeoInput.Outputs[0];
    R.PointCount = Geo.GetNumPoint(); R.VertexCount = Geo.GetNumVertex(); R.PrimCount = Geo.GetNumPrim();
    
    // BBox - 遍历Index，转换为Offset后访问P
    FBox BBox(ForceInit);
    FVexKit_ATITopology& PtIndexToOffset = Geo.Indices.Get(EVexKit_AttribOwner::POINT).IndexToOffset;
    for (int64 PtIdx = 0; PtIdx < R.PointCount; ++PtIdx)
    {
        if (!PtIndexToOffset.IsValidIndex(PtIdx)) continue;
        int64 PtOffset = PtIndexToOffset[PtIdx].Get<int64>();
        if (Geo.P.IsValidIndex(PtOffset)) BBox += Geo.P[PtOffset].Get<FVector>();
    }
    if (BBox.IsValid) { R.BoundingBox.Min = FVexKitMCP_Vector3D::FromFVector(BBox.Min); R.BoundingBox.Max = FVexKitMCP_Vector3D::FromFVector(BBox.Max); }
    
    auto Collect = [&](EVexKit_AttribOwner O) { TArray<FVexKitMCP_AttribInfo> A; for (auto& Pair : Geo.Attributes.Get(O).Data) { FVexKitMCP_AttribInfo I; I.Name = Pair.Key.ToString(); I.Type = VexKitMCPHelpers::GetAttribTypeString(Pair.Value); A.Add(I); } return A; };
    R.Attributes.Point = Collect(EVexKit_AttribOwner::POINT);
    R.Attributes.Vertex = Collect(EVexKit_AttribOwner::VERTEX);
    R.Attributes.Prim = Collect(EVexKit_AttribOwner::PRIMITIVE);
    R.Attributes.Detail = Collect(EVexKit_AttribOwner::GLOBAL);
    R.Log = Node->Log; R.SetSuccess();
    return R;
}

void Register_InspectGeo(FVexKitMCPServer& Server)
{
    REGISTER_MCP_TOOL(Server, vexkit_inspect_geo, "Inspect geometry info (counts, bbox, attributes)", FVexKitMCP_InspectGeoParams, FVexKitMCP_InspectGeoResponse, Handle_InspectGeo);
}
