// Tool: vexkit_spreadsheet
#include "MCPToolCommon.h"

// Helper: Get single value from ATITopology at offset
static int64 GetTopoValueAtOffset(const FVexKit_ATITopology& Topo, int64 Offset)
{
    if (Offset < 0 || !Topo.IsValidIndex(Offset)) return -1;
    return const_cast<FVexKit_ATITopology&>(Topo)[Offset].Get<int64>();
}

// Helper: Convert offset to index using OffsetToIndex mapping
static int64 OffsetToIndex(const FVexKit_IndexMap& IndexMap, int64 Offset)
{
    if (Offset < 0) return -1;
    return GetTopoValueAtOffset(IndexMap.OffsetToIndex, Offset);
}

// Helper: Convert index to offset using IndexToOffset mapping
static int64 IndexToOffset(const FVexKit_IndexMap& IndexMap, int64 Index)
{
    if (Index < 0) return -1;
    return GetTopoValueAtOffset(IndexMap.IndexToOffset, Index);
}

// Helper: Convert JsonObject to string
static FString JsonObjectToString(const TSharedPtr<FJsonObject>& Obj)
{
    FString Out;
    TSharedRef<TJsonWriter<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>> Writer = TJsonWriterFactory<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>::Create(&Out);
    FJsonSerializer::Serialize(Obj.ToSharedRef(), Writer);
    return Out;
}

FVexKitMCP_SpreadsheetResponse Handle_Spreadsheet(const FVexKitMCP_SpreadsheetParams& P)
{
    FVexKitMCP_SpreadsheetResponse R;
    auto* Asset = VexKitMCPHelpers::LoadAsset(P.GraphPath);
    if (!Asset) { R.SetError(FString::Printf(TEXT("Failed to load: %s"), *P.GraphPath)); return R; }
    
    auto* Node = P.NodeId.IsEmpty() ? Asset->GetDisplayNodePtr() : VexKitMCPHelpers::FindNode(Asset, P.NodeId);
    if (!Node) { R.SetError(TEXT("Node not found")); return R; }
    if (Node->GeoInput.Outputs.Num() == 0) { R.SetError(TEXT("No output geo")); return R; }
    
    FVexKit_Geo& Geo = Node->GeoInput.Outputs[0];
    FString OwnerStr = P.AttribOwner.IsEmpty() ? TEXT("point") : P.AttribOwner;
    EVexKit_AttribOwner Owner = VexKitMCPHelpers::ParseAttribOwner(OwnerStr);
    
    int64 Total = 0;
    switch (Owner) { case EVexKit_AttribOwner::POINT: Total = Geo.GetNumPoint(); break; case EVexKit_AttribOwner::VERTEX: Total = Geo.GetNumVertex(); break; case EVexKit_AttribOwner::PRIMITIVE: Total = Geo.GetNumPrim(); break; case EVexKit_AttribOwner::GLOBAL: Total = 1; break; default: break; }
    
    R.TotalCount = Total;
    R.AttribOwner = OwnerStr;
    
    // Get index maps for conversions
    FVexKit_IndexMap& PtIndexMap = Geo.Indices.Get(EVexKit_AttribOwner::POINT);
    FVexKit_IndexMap& VtxIndexMap = Geo.Indices.Get(EVexKit_AttribOwner::VERTEX);
    FVexKit_IndexMap& PrimIndexMap = Geo.Indices.Get(EVexKit_AttribOwner::PRIMITIVE);
    
    // Collect attributes
    TSet<FString> Req(P.Attribs); TArray<FString> Names; TArray<FVexKit_Attribute*> Attrs;
    if (Owner == EVexKit_AttribOwner::POINT && (Req.Num() == 0 || Req.Contains(TEXT("P")))) { Names.Add(TEXT("P")); Attrs.Add(&Geo.P); }
    for (auto& Pair : Geo.Attributes.Get(Owner).Data) { FString N = Pair.Key.ToString(); if (Req.Num() > 0 && !Req.Contains(N)) continue; Names.Add(N); Attrs.Add(&Pair.Value); }
    
    // Build columns
    for (int32 i = 0; i < Names.Num(); ++i)
    {
        FVexKitMCP_ColumnInfo Col;
        Col.Name = Names[i];
        Col.Type = VexKitMCPHelpers::GetAttribTypeString(*Attrs[i]);
        R.Columns.Add(Col);
    }
    
    // Add topology columns if requested
    if (P.bShowTopology)
    {
        auto AddTopoCol = [&R](const FString& Name, const FString& Desc) {
            FVexKitMCP_ColumnInfo Col; Col.Name = Name; Col.Type = Desc; R.Columns.Add(Col);
        };
        switch (Owner)
        {
        case EVexKit_AttribOwner::POINT:
            AddTopoCol(TEXT("pointvertex"), TEXT("int (first vertex index)"));
            break;
        case EVexKit_AttribOwner::VERTEX:
            AddTopoCol(TEXT("vertexpoint"), TEXT("int (point index)"));
            AddTopoCol(TEXT("vertexprim"), TEXT("int (prim index)"));
            AddTopoCol(TEXT("vertexprev"), TEXT("int (prev vertex in point, -1 if first)"));
            AddTopoCol(TEXT("vertexnext"), TEXT("int (next vertex in point, -1 if last)"));
            AddTopoCol(TEXT("vertexhedgeprev"), TEXT("int (prev vertex along prim)"));
            AddTopoCol(TEXT("vertexhedgenext"), TEXT("int (next vertex along prim)"));
            break;
        case EVexKit_AttribOwner::PRIMITIVE:
            AddTopoCol(TEXT("primtovertex"), TEXT("int (first vertex index)"));
            break;
        default: break;
        }
    }
    
    // Build rows - iterate by index, convert to offset for data access
    int64 End = FMath::Min(P.Offset + P.Limit, Total);
    for (int64 Idx = P.Offset; Idx < End; ++Idx)
    {
        FVexKitMCP_SpreadsheetRow Row;
        Row.Index = Idx;  // Always show actual element index
        
        // Get offset for this index based on owner type
        int64 Offset = -1;
        switch (Owner)
        {
        case EVexKit_AttribOwner::POINT: Offset = IndexToOffset(PtIndexMap, Idx); break;
        case EVexKit_AttribOwner::VERTEX: Offset = IndexToOffset(VtxIndexMap, Idx); break;
        case EVexKit_AttribOwner::PRIMITIVE: Offset = IndexToOffset(PrimIndexMap, Idx); break;
        case EVexKit_AttribOwner::GLOBAL: Offset = 0; break;
        default: break;
        }
        
        // Attribute values (accessed by offset)
        auto Vals = MakeShared<FJsonObject>();
        for (int32 j = 0; j < Names.Num(); ++j) Vals->SetField(Names[j], VexKitMCPHelpers::AttribValueToJson(*Attrs[j], Offset));
        
        // Topology values if requested - convert offsets to indices
        if (P.bShowTopology)
        {
            switch (Owner)
            {
            case EVexKit_AttribOwner::POINT:
                {
                    int64 VtxOffset = GetTopoValueAtOffset(Geo.Topology.PointToVertex, Offset);
                    Vals->SetNumberField(TEXT("pointvertex"), OffsetToIndex(VtxIndexMap, VtxOffset));
                }
                break;
            case EVexKit_AttribOwner::VERTEX:
                {
                    // VertexToPoint: vertex → point
                    int64 PtOffset = GetTopoValueAtOffset(Geo.Topology.VertexToPoint, Offset);
                    Vals->SetNumberField(TEXT("vertexpoint"), OffsetToIndex(PtIndexMap, PtOffset));
                    
                    // VertexToPrimitive: vertex → prim
                    int64 PrimOffset = GetTopoValueAtOffset(Geo.Topology.VertexToPrimitive, Offset);
                    Vals->SetNumberField(TEXT("vertexprim"), OffsetToIndex(PrimIndexMap, PrimOffset));
                    
                    // VertexToVertexPrev/Next: prev/next vertex sharing same point
                    int64 PrevVtxOffset = GetTopoValueAtOffset(Geo.Topology.VertexToVertexPrev, Offset);
                    Vals->SetNumberField(TEXT("vertexprev"), OffsetToIndex(VtxIndexMap, PrevVtxOffset));
                    
                    int64 NextVtxOffset = GetTopoValueAtOffset(Geo.Topology.VertexToVertexNext, Offset);
                    Vals->SetNumberField(TEXT("vertexnext"), OffsetToIndex(VtxIndexMap, NextVtxOffset));
                    
                    // VertexToHedgePrev/Next: prev/next vertex along prim (half-edge)
                    int64 HedgePrevOffset = GetTopoValueAtOffset(Geo.Topology.VertexToHedgePrev, Offset);
                    Vals->SetNumberField(TEXT("vertexhedgeprev"), OffsetToIndex(VtxIndexMap, HedgePrevOffset));
                    
                    int64 HedgeNextOffset = GetTopoValueAtOffset(Geo.Topology.VertexToHedgeNext, Offset);
                    Vals->SetNumberField(TEXT("vertexhedgenext"), OffsetToIndex(VtxIndexMap, HedgeNextOffset));
                }
                break;
            case EVexKit_AttribOwner::PRIMITIVE:
                {
                    // PrimitiveToVertex: prim → first vertex
                    int64 VtxOffset = GetTopoValueAtOffset(Geo.Topology.PrimitiveToVertex, Offset);
                    Vals->SetNumberField(TEXT("primtovertex"), OffsetToIndex(VtxIndexMap, VtxOffset));
                }
                break;
            default: break;
            }
        }
        
        Row.ValuesJson = JsonObjectToString(Vals);
        R.Rows.Add(Row);
    }
    
    R.ReturnedCount = R.Rows.Num();
    R.SetSuccess();
    return R;
}

void Register_Spreadsheet(FVexKitMCPServer& Server)
{
    REGISTER_MCP_TOOL(Server, vexkit_spreadsheet, "View attribute spreadsheet with optional topology info", FVexKitMCP_SpreadsheetParams, FVexKitMCP_SpreadsheetResponse, Handle_Spreadsheet);
}
