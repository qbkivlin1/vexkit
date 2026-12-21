// Tool: vexkit_dump_geo - 导出完整几何体数据供 AI 分析
#include "MCPToolCommon.h"

// 辅助函数：将属性值转为 JSON 字符串（Offset为内部存储位置）
static FString AttribsToJsonString(FVexKit_Geo& Geo, EVexKit_AttribOwner Owner, int64 Offset)
{
    TSharedPtr<FJsonObject> Obj = MakeShared<FJsonObject>();
    for (auto& Pair : Geo.Attributes.Get(Owner).Data)
    {
        Obj->SetField(Pair.Key.ToString(), VexKitMCPHelpers::AttribValueToJson(Pair.Value, Offset));
    }
    FString Result;
    TSharedRef<TJsonWriter<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>> Writer = TJsonWriterFactory<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>::Create(&Result);
    FJsonSerializer::Serialize(Obj.ToSharedRef(), Writer);
    return Result;
}

FVexKitMCP_DumpGeoResponse Handle_DumpGeo(const FVexKitMCP_DumpGeoParams& P)
{
    FVexKitMCP_DumpGeoResponse R;
    auto* Asset = VexKitMCPHelpers::LoadAsset(P.GraphPath);
    if (!Asset) { R.SetError(FString::Printf(TEXT("Failed to load: %s"), *P.GraphPath)); return R; }
    
    auto* Node = P.NodeId.IsEmpty() ? Asset->GetDisplayNodePtr() : VexKitMCPHelpers::FindNode(Asset, P.NodeId);
    if (!Node) { R.SetError(TEXT("Node not found")); return R; }
    if (Node->GeoInput.Outputs.Num() == 0) { R.SetError(TEXT("No output geo")); return R; }
    
    FVexKit_Geo& Geo = Node->GeoInput.Outputs[0];
    int64 NumPt = Geo.GetNumPoint();
    int64 NumPrim = Geo.GetNumPrim();
    int64 NumVtx = Geo.GetNumVertex();
    
    // 获取 IndexToOffset 映射
    FVexKit_ATITopology& PtIndexToOffset = Geo.Indices.Get(EVexKit_AttribOwner::POINT).IndexToOffset;
    FVexKit_ATITopology& PrimIndexToOffset = Geo.Indices.Get(EVexKit_AttribOwner::PRIMITIVE).IndexToOffset;
    FVexKit_ATITopology& VtxIndexToOffset = Geo.Indices.Get(EVexKit_AttribOwner::VERTEX).IndexToOffset;
    
    // 基础信息
    R.NodeId = Node->Guid.ToString();
    R.NodeType = Node->DefaultName.ToString();
    R.PointCount = NumPt;
    R.PrimCount = NumPrim;
    R.VertexCount = NumVtx;
    
    // BBox - 遍历所有点Index，转换为Offset后访问P
    FBox BBox(ForceInit);
    for (int64 PtIdx = 0; PtIdx < NumPt; ++PtIdx)
    {
        if (!PtIndexToOffset.IsValidIndex(PtIdx)) continue;
        int64 PtOffset = PtIndexToOffset[PtIdx].Get<int64>();
        if (Geo.P.IsValidIndex(PtOffset)) BBox += Geo.P[PtOffset].Get<FVector>();
    }
    if (BBox.IsValid)
    {
        R.BoundingBox.Min = FVexKitMCP_Vector3D::FromFVector(BBox.Min);
        R.BoundingBox.Max = FVexKitMCP_Vector3D::FromFVector(BBox.Max);
    }
    
    // 收集属性信息
    auto Collect = [&](EVexKit_AttribOwner O) {
        TArray<FVexKitMCP_AttribInfo> A;
        for (auto& Pair : Geo.Attributes.Get(O).Data)
        {
            FVexKitMCP_AttribInfo I;
            I.Name = Pair.Key.ToString();
            I.Type = VexKitMCPHelpers::GetAttribTypeString(Pair.Value);
            A.Add(I);
        }
        return A;
    };
    R.Attributes.Point = Collect(EVexKit_AttribOwner::POINT);
    R.Attributes.Vertex = Collect(EVexKit_AttribOwner::VERTEX);
    R.Attributes.Prim = Collect(EVexKit_AttribOwner::PRIMITIVE);
    R.Attributes.Detail = Collect(EVexKit_AttribOwner::GLOBAL);
    
    // 导出 Point 数据 - Index是用户编号，Offset是存储位置
    if (P.bIncludePoints && NumPt > 0)
    {
        int64 MaxPt = FMath::Min(NumPt, P.MaxPoints);
        R.Points.Reserve(MaxPt);
        for (int64 PtIdx = 0; PtIdx < MaxPt; ++PtIdx)
        {
            if (!PtIndexToOffset.IsValidIndex(PtIdx)) continue;
            int64 PtOffset = PtIndexToOffset[PtIdx].Get<int64>();
            
            FVexKitMCP_GeoPointData Pt;
            if (Geo.P.IsValidIndex(PtOffset)) Pt.P = FVexKitMCP_Vector3D::FromFVector(Geo.P[PtOffset].Get<FVector>());
            Pt.Attribs = AttribsToJsonString(Geo, EVexKit_AttribOwner::POINT, PtOffset);
            R.Points.Add(Pt);
        }
        R.bPointsTruncated = (NumPt > P.MaxPoints);
    }
    
    // 导出 Prim 数据（包含拓扑信息）
    if (P.bIncludePrims && NumPrim > 0)
    {
        int64 MaxPr = FMath::Min(NumPrim, P.MaxPrims);
        R.Prims.Reserve(MaxPr);
        FVexKit_ATITopology& PrimToVtx = Geo.Topology.PrimitiveToVertex;
        FVexKit_ATITopology& VtxToPt = Geo.Topology.VertexToPoint;
        FVexKit_OffsetList& PtOffsetToIndex = Geo.Indices.Get(EVexKit_AttribOwner::POINT).OffsetToIndex;
        FVexKit_OffsetList& VtxOffsetToIndex = Geo.Indices.Get(EVexKit_AttribOwner::VERTEX).OffsetToIndex;
        
        for (int64 PrimIdx = 0; PrimIdx < MaxPr; ++PrimIdx)
        {
            if (!PrimIndexToOffset.IsValidIndex(PrimIdx)) continue;
            int64 PrimOffset = PrimIndexToOffset[PrimIdx].Get<int64>();
            
            FVexKitMCP_GeoPrimData Pr;
            
            // Prim 类型 - 用Offset访问
            if (Geo.PrimType.IsValidIndex(PrimOffset))
            {
                int64 PrimTypeVal = Geo.PrimType[PrimOffset].Get<int64>();
                Pr.Type = FVexKit_Geo::GetPrimTypeString(PrimTypeVal);
            }
            else
            {
                Pr.Type = TEXT("unknown");
            }
            
            // 获取 prim 的 vertex 范围 - PrimToVtx存储的是VtxOffset
            int64 VtxOffsetStart = 0, VtxOffsetEnd = 0;
            if (PrimToVtx.IsValidIndex(PrimOffset))
            {
                VtxOffsetStart = PrimToVtx[PrimOffset].Get<int64>();
                VtxOffsetEnd = (PrimToVtx.IsValidIndex(PrimOffset + 1)) 
                    ? PrimToVtx[PrimOffset + 1].Get<int64>() 
                    : Geo.Indices.Get(EVexKit_AttribOwner::VERTEX).OffsetToIndex.Num();
            }
            
            for (int64 VtxOffset = VtxOffsetStart; VtxOffset < VtxOffsetEnd; ++VtxOffset)
            {
                // 将VtxOffset转换为VtxIndex返回给用户
                if (VtxOffsetToIndex.IsValidIndex(VtxOffset))
                    Pr.Vertices.Add(VtxOffsetToIndex[VtxOffset].Get<int64>());
                
                // 获取点Index返回给用户
                if (VtxToPt.IsValidIndex(VtxOffset))
                {
                    int64 PtOffset = VtxToPt[VtxOffset].Get<int64>();
                    if (PtOffsetToIndex.IsValidIndex(PtOffset))
                        Pr.Points.Add(PtOffsetToIndex[PtOffset].Get<int64>());
                }
            }
            
            Pr.Attribs = AttribsToJsonString(Geo, EVexKit_AttribOwner::PRIMITIVE, PrimOffset);
            R.Prims.Add(Pr);
        }
        R.bPrimsTruncated = (NumPrim > P.MaxPrims);
    }
    
    // 导出 Vertex 数据
    if (P.bIncludeVertices && NumVtx > 0)
    {
        int64 MaxVtx = FMath::Min(NumVtx, P.MaxPoints * 4);
        R.Vertices.Reserve(MaxVtx);
        FVexKit_ATITopology& VtxToPt = Geo.Topology.VertexToPoint;
        FVexKit_OffsetList& PtOffsetToIndex = Geo.Indices.Get(EVexKit_AttribOwner::POINT).OffsetToIndex;
        
        for (int64 VtxIdx = 0; VtxIdx < MaxVtx; ++VtxIdx)
        {
            if (!VtxIndexToOffset.IsValidIndex(VtxIdx)) continue;
            int64 VtxOffset = VtxIndexToOffset[VtxIdx].Get<int64>();
            
            FVexKitMCP_GeoVertexData Vt;
            if (VtxToPt.IsValidIndex(VtxOffset))
            {
                int64 PtOffset = VtxToPt[VtxOffset].Get<int64>();
                if (PtOffsetToIndex.IsValidIndex(PtOffset))
                    Vt.Point = PtOffsetToIndex[PtOffset].Get<int64>();
            }
            Vt.Attribs = AttribsToJsonString(Geo, EVexKit_AttribOwner::VERTEX, VtxOffset);
            R.Vertices.Add(Vt);
        }
        R.bVerticesTruncated = (NumVtx > MaxVtx);
    }
    
    // 导出 Detail 属性 - Global只有一个元素，Offset为0
    if (P.bIncludeDetail)
    {
        R.Detail = AttribsToJsonString(Geo, EVexKit_AttribOwner::GLOBAL, 0);
    }
    
    R.SetSuccess();
    return R;
}

void Register_DumpGeo(FVexKitMCPServer& Server)
{
    REGISTER_MCP_TOOL(Server, vexkit_dump_geo, "Dump complete geometry data including topology, points, prims and all attributes for AI analysis", FVexKitMCP_DumpGeoParams, FVexKitMCP_DumpGeoResponse, Handle_DumpGeo);
}
