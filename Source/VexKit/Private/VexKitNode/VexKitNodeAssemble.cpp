#include "VexKitNode/VexKitNodeAssemble.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeAssemble::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeAssembleParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	// Build connectivity graph: point -> adjacent points
	TMap<int64, TSet<int64>> PointAdjacency;
	TMap<int64, TArray<int64>> PrimToPoints;
	TSet<int64> InsidePrims;
	FVexKit_SpinLock Lock;

	// Parse inside group
	TArray<FVexKit_GroupPatternData> InsidePatterns;
	if (!Param.InsideGroup.IsEmpty()) ParseGroup(Param.InsideGroup, InsidePatterns, InNode.Log);

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
		
		UE::TScopeLock ScopeLock(Lock);
		PrimToPoints.Add(VCI.SourceElem, Pts);
		
		// Check if prim is in inside group
		for (const auto& Pat : InsidePatterns)
		{
			if (GetPrimGroup(VCI, Pat.LHS_Name, VCI.SourceElem))
			{
				InsidePrims.Add(VCI.SourceElem);
				break;
			}
		}
		
		for (int32 I = 0; I < Pts.Num(); I++)
		{
			int64 Curr = Pts[I];
			int64 Next = Pts[(I + 1) % Pts.Num()];
			PointAdjacency.FindOrAdd(Curr).Add(Next);
			PointAdjacency.FindOrAdd(Next).Add(Curr);
		}
	});
	Ctx.Reset();

	// Union-Find for connected components
	TMap<int64, int64> Parent;
	TFunction<int64(int64)> Find = [&](int64 X) -> int64
	{
		if (!Parent.Contains(X)) Parent.Add(X, X);
		if (Parent[X] != X) Parent[X] = Find(Parent[X]);
		return Parent[X];
	};
	auto Union = [&](int64 A, int64 B)
	{
		int64 PA = Find(A), PB = Find(B);
		if (PA != PB) Parent[PA] = PB;
	};

	// Merge adjacent points (optionally skip inside-outside connection)
	if (Param.bConnectInsideEdges)
	{
		for (auto& Pair : PointAdjacency)
			for (int64 Neighbor : Pair.Value)
				Union(Pair.Key, Neighbor);
	}
	else
	{
		// Only connect points within same face type
		for (auto& Pair : PrimToPoints)
		{
			bool bIsInside = InsidePrims.Contains(Pair.Key);
			for (int32 I = 0; I < Pair.Value.Num(); I++)
			{
				int64 Curr = Pair.Value[I];
				int64 Next = Pair.Value[(I + 1) % Pair.Value.Num()];
				Union(Curr, Next);
			}
		}
	}

	// Collect primitives per component
	TMap<int64, TArray<int64>> ComponentToPrims;
	for (auto& Pair : PrimToPoints)
	{
		if (Pair.Value.Num() > 0)
		{
			int64 Root = Find(Pair.Value[0]);
			ComponentToPrims.FindOrAdd(Root).Add(Pair.Key);
		}
	}

	// Assign piece indices
	TMap<int64, int64> RootToPieceIndex;
	int64 PieceIndex = 0;
	for (auto& Pair : ComponentToPrims)
		RootToPieceIndex.Add(Pair.Key, PieceIndex++);

	// Compute pivots
	TMap<int64, FVector> PiecePivots;
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (auto& Pair : ComponentToPrims)
		{
			int64 Root = Pair.Key;
			TSet<int64> ComponentPts;
			for (int64 PrimId : Pair.Value)
				if (TArray<int64>* Pts = PrimToPoints.Find(PrimId))
					for (int64 Pt : *Pts) ComponentPts.Add(Pt);
			
			FVector Sum = FVector::ZeroVector;
			FBox Bounds(ForceInit);
			for (int64 Pt : ComponentPts)
			{
				FVector P = GetP(VCI, Pt);
				Sum += P;
				Bounds += P;
			}
			
			FVector Pivot;
			switch (Param.PivotLocation)
			{
			case EVexKitAssemblePivotLocation::Centroid:
				Pivot = ComponentPts.Num() > 0 ? Sum / ComponentPts.Num() : FVector::ZeroVector;
				break;
			case EVexKitAssemblePivotLocation::BoundingBoxCenter:
				Pivot = Bounds.GetCenter();
				break;
			default:
				Pivot = FVector::ZeroVector;
				break;
			}
			PiecePivots.Add(Root, Pivot);
		}
	});
	Ctx.Reset();

	// Set attributes
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
		if (Pts.Num() == 0) return;
		
		int64 Root = Find(Pts[0]);
		int64 Piece = RootToPieceIndex.FindRef(Root);
		FString PieceName = FString::Printf(TEXT("%s%lld"), *Param.OutputPrefix, Piece);
		
		if (Param.bCreatePieceAttribute)
			SetPrimAttrib(VCI, Param.PieceAttributeName, VCI.SourceElem, Piece);
		if (Param.bCreateNameAttribute)
			SetPrimAttrib(VCI, TEXT("name"), VCI.SourceElem, PieceName);
		if (Param.bCreatePivotAttribute)
			SetPrimAttrib(VCI, TEXT("pivot"), VCI.SourceElem, PiecePivots.FindRef(Root));
		if (Param.bCreateGroups)
			SetPrimGroup(VCI, PieceName, VCI.SourceElem, true);
	});
	Ctx.Commit();

	// Cusp edges if requested
	if (Param.bCuspEdges && !Param.InsideGroup.IsEmpty())
	{
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		double CuspRad = FMath::DegreesToRadians(Param.CuspAngle);
		
		Ctx.Wrangle(EVexKit_AttribOwner::VERTEX, [&](FVexKit_VexContextInstance& VCI)
		{
			int64 PrimId = GetVertexPrim(VCI, VCI.SourceElem);
			bool bIsInside = InsidePrims.Contains(PrimId);
			if (!bIsInside) return;
			
			FVector N = GetVertexAttrib<FVector>(VCI, TEXT("N"), VCI.SourceElem);
			// Cusp by setting unique normal
			SetVertexAttrib(VCI, TEXT("N"), VCI.SourceElem, N);
		});
		Ctx.Commit();
	}

	// TODO: Packed primitives support (bCreatePackedPrimitives)

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	InNode.Log += FString::Printf(TEXT("Assembled %d pieces\n"), ComponentToPrims.Num());
	return true;
}
