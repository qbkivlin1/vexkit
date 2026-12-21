// Fill out your copyright notice in the Description page of Project Settings.

#include "VexKitNode/VexKitNodeRemesh.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeRemesh::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const FVexKitNodeRemeshParameter& Parameter = InNode.Parameter.Get<FVexKitNodeRemeshParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// 解析Group参数
	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if(!ParseGroup(Parameter.Group, GroupPatternDatas, InNode.Log))
	{
		return false;
	}

	// 计算边长度阈值
	double MaxEdgeLength = Parameter.TargetEdgeLength * Parameter.MaxEdgeLengthRatio;
	double MinEdgeLength = Parameter.TargetEdgeLength * Parameter.MinEdgeLengthRatio;

	if(Parameter.bTriangulate)
	{
		if(!TriangulatePolygons(Ctx, GroupPatternDatas)) { InNode.Log += TEXT("Error: Failed to triangulate polygons.\n"); return false; }
		InNode.FetchLog(Ctx);
	}

	TSet<int64> BoundaryPoints, HardEdgePoints;
	if(Parameter.bPreserveBoundary) DetectBoundaryPoints(Ctx, BoundaryPoints);
	if(Parameter.bPreserveHardEdges) DetectHardEdgePoints(Ctx, Parameter.HardEdgeAngle, HardEdgePoints);

	for(int32 Iter = 0; Iter < Parameter.Iterations; Iter++)
	{
		int32 SplitCount = SplitLongEdges(Ctx, MaxEdgeLength); InNode.FetchLog(Ctx);
		int32 CollapseCount = CollapseShortEdges(Ctx, MinEdgeLength, Parameter.bPreserveBoundary); InNode.FetchLog(Ctx);
		int32 FlipCount = FlipEdges(Ctx); InNode.FetchLog(Ctx);
		if(Parameter.SmoothingStrength > 0.0) { LaplacianSmooth(Ctx, Parameter.SmoothingStrength, Parameter.bPreserveBoundary); InNode.FetchLog(Ctx); }
		if(SplitCount == 0 && CollapseCount == 0 && FlipCount == 0) { InNode.Log += FString::Printf(TEXT("Converged at iteration %d.\n"), Iter + 1); break; }
	}

	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	InNode.Log += TEXT("Remesh completed.\n");
	
	return true;
}

bool UVexKitNodeRemesh::TriangulatePolygons(
	FVexKit_VexContext& Ctx,
	const TArray<FVexKit_GroupPatternData>& GroupPatternDatas)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.GroupPatternDatas = GroupPatternDatas;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIndex = VCI.SourceElem;
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, PrimIndex);
		
		// 只处理多边形
		if(PrimType != EVexKit_PrimitiveType::POLYGON) return;
		
		TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
		
		// 三角形不需要处理
		if(PrimPoints.Num() <= 3) return;
		
		// 获取点位置
		TArray<FVector> PointsLocal;
		TArray<int64> IndicesLocal;
		for(int32 I = 0; I < PrimPoints.Num(); I++)
		{
			IndicesLocal.Add(I);
			PointsLocal.Add(GetP(VCI, PrimPoints[I]));
		}

		// 三角化
		TArray<int64> TriangleIndicesLocal;
		FVector PrimNormal;
		if(!VexKit_Geometry::Triangulate(PointsLocal, IndicesLocal, PrimNormal, TriangleIndicesLocal))
		{
			return;
		}

		// 转换为全局索引
		TArray<int64> TriangleIndicesGlobal;
		for(int64 LocalIdx : TriangleIndicesLocal)
		{
			TriangleIndicesGlobal.Add(PrimPoints[LocalIdx]);
		}

		if(TriangleIndicesGlobal.Num() >= 3)
		{
			RemovePrim(VCI, PrimIndex, false);
			for(int32 I = 0; I < TriangleIndicesGlobal.Num(); I += 3)
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {TriangleIndicesGlobal[I], TriangleIndicesGlobal[I+1], TriangleIndicesGlobal[I+2]});
		}
	});
	Ctx.Commit();
	return true;
}

int32 UVexKitNodeRemesh::SplitLongEdges(
	FVexKit_VexContext& Ctx,
	double MaxEdgeLength)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;

	TSet<FVexKit_Edge> EdgesToSplit;
	TMap<FVexKit_Edge, int64> EdgeMidpointMap;
	FVexKit_SpinLock EdgeLock;

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIndex = VCI.SourceElem;
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, PrimIndex);
		if(PrimType != EVexKit_PrimitiveType::POLYGON) return;
		
		TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
		if(PrimPoints.Num() != 3) return; // 只处理三角形
		
		for(int32 I = 0; I < 3; I++)
		{
			int64 PtNum0 = PrimPoints[I];
			int64 PtNum1 = PrimPoints[(I + 1) % 3];
			
			double EdgeLen = GetEdgeLength(VCI, PtNum0, PtNum1);
			if(EdgeLen > MaxEdgeLength) { FVexKit_Edge EdgeKey(PtNum0, PtNum1); UE::TScopeLock ScopeLock(EdgeLock); EdgesToSplit.Add(EdgeKey); }
		}
	});
	Ctx.Commit();

	if(EdgesToSplit.Num() == 0) return 0;

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		for(const FVexKit_Edge& EdgeKey : EdgesToSplit)
		{
			FVector MidPos = (GetP(VCI, EdgeKey.PtNum0) + GetP(VCI, EdgeKey.PtNum1)) * 0.5;
			EdgeMidpointMap.Add(EdgeKey, AddPoint(VCI, MidPos));
		}
	});
	Ctx.Commit();

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIndex = VCI.SourceElem;
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, PrimIndex);
		if(PrimType != EVexKit_PrimitiveType::POLYGON) return;
		
		TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
		if(PrimPoints.Num() != 3) return;
		
		TArray<int32> SplitEdgeIndices;
		TArray<int64> MidPoints;
		for(int32 I = 0; I < 3; I++)
		{
			FVexKit_Edge EdgeKey(PrimPoints[I], PrimPoints[(I + 1) % 3]);
			if(EdgeMidpointMap.Contains(EdgeKey)) { SplitEdgeIndices.Add(I); MidPoints.Add(EdgeMidpointMap[EdgeKey]); }
		}
		if(SplitEdgeIndices.Num() == 0) return;
		RemovePrim(VCI, PrimIndex, false);
		
		if(SplitEdgeIndices.Num() == 1)
		{
			int32 SplitIdx = SplitEdgeIndices[0]; int64 MidPt = MidPoints[0];
			int64 Pt0 = PrimPoints[SplitIdx], Pt1 = PrimPoints[(SplitIdx + 1) % 3], Pt2 = PrimPoints[(SplitIdx + 2) % 3];
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Pt0, MidPt, Pt2});
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {MidPt, Pt1, Pt2});
		}
		else if(SplitEdgeIndices.Num() == 2)
		{
			int32 Idx0 = SplitEdgeIndices[0], Idx1 = SplitEdgeIndices[1];
			int64 Mid0 = MidPoints[0], Mid1 = MidPoints[1];
			int64 Start0 = PrimPoints[Idx0], End0Pt = PrimPoints[(Idx0 + 1) % 3];
			int64 Start1 = PrimPoints[Idx1], End1Pt = PrimPoints[(Idx1 + 1) % 3];

			if(End0Pt == Start1)
			{
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Start0, Mid0, End1Pt});
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Mid0, End0Pt, Mid1});
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Mid0, Mid1, End1Pt});
			}
			else if(End1Pt == Start0)
			{
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Start1, Mid1, End0Pt});
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Mid1, End1Pt, Mid0});
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Mid1, Mid0, End0Pt});
			}
			else if(Start0 == Start1)
			{
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {End0Pt, Mid0, End1Pt});
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Mid0, Start0, Mid1});
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Mid0, Mid1, End1Pt});
			}
			else if(End0Pt == End1Pt)
			{
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Start0, Mid0, Start1});
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Mid0, End0Pt, Mid1});
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Mid0, Mid1, Start1});
			}
			else
			{
				int64 Pt0 = PrimPoints[0], Pt1 = PrimPoints[1], Pt2 = PrimPoints[2];
				int64 Mid01 = EdgeMidpointMap.Contains(FVexKit_Edge(Pt0, Pt1)) ? EdgeMidpointMap[FVexKit_Edge(Pt0, Pt1)] : -1;
				int64 Mid12 = EdgeMidpointMap.Contains(FVexKit_Edge(Pt1, Pt2)) ? EdgeMidpointMap[FVexKit_Edge(Pt1, Pt2)] : -1;
				int64 Mid20 = EdgeMidpointMap.Contains(FVexKit_Edge(Pt2, Pt0)) ? EdgeMidpointMap[FVexKit_Edge(Pt2, Pt0)] : -1;
				if(Mid01 >= 0 && Mid12 >= 0) { AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Pt0, Mid01, Pt2}); AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Mid01, Pt1, Mid12}); AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Mid01, Mid12, Pt2}); }
				else if(Mid12 >= 0 && Mid20 >= 0) { AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Pt0, Pt1, Mid12}); AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Pt0, Mid12, Mid20}); AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Mid12, Pt2, Mid20}); }
				else if(Mid01 >= 0 && Mid20 >= 0) { AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Pt0, Mid01, Mid20}); AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Mid01, Pt1, Pt2}); AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Mid01, Pt2, Mid20}); }
			}
		}
		else if(SplitEdgeIndices.Num() == 3)
		{
			int64 Pt0 = PrimPoints[0], Pt1 = PrimPoints[1], Pt2 = PrimPoints[2];
			int64 Mid01 = EdgeMidpointMap[FVexKit_Edge(Pt0, Pt1)], Mid12 = EdgeMidpointMap[FVexKit_Edge(Pt1, Pt2)], Mid20 = EdgeMidpointMap[FVexKit_Edge(Pt2, Pt0)];
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Pt0, Mid01, Mid20});
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Mid01, Pt1, Mid12});
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Mid20, Mid12, Pt2});
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Mid01, Mid12, Mid20});
		}
	});
	Ctx.Commit();
	return EdgesToSplit.Num();
}

int32 UVexKitNodeRemesh::CollapseShortEdges(
	FVexKit_VexContext& Ctx,
	double MinEdgeLength,
	bool bPreserveBoundary)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;

	TArray<FVexKit_Edge> EdgesToCollapse;
	FVexKit_SpinLock EdgeLock;
	TSet<int64> BoundaryPoints;
	if(bPreserveBoundary) DetectBoundaryPoints(Ctx, BoundaryPoints);

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIndex = VCI.SourceElem;
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, PrimIndex);
		if(PrimType != EVexKit_PrimitiveType::POLYGON) return;
		
		TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
		if(PrimPoints.Num() != 3) return;
		
		for(int32 I = 0; I < 3; I++)
		{
			int64 PtNum0 = PrimPoints[I], PtNum1 = PrimPoints[(I + 1) % 3];
			if(bPreserveBoundary && BoundaryPoints.Contains(PtNum0) && BoundaryPoints.Contains(PtNum1)) continue;
			if(GetEdgeLength(VCI, PtNum0, PtNum1) < MinEdgeLength) { FVexKit_Edge EdgeKey(PtNum0, PtNum1); UE::TScopeLock ScopeLock(EdgeLock); EdgesToCollapse.AddUnique(EdgeKey); }
		}
	});
	Ctx.Commit();

	if(EdgesToCollapse.Num() == 0) return 0;

	TMap<int64, int64> PointMergeMap;
	TSet<int64> PointsToRemove;

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		for(const FVexKit_Edge& EdgeKey : EdgesToCollapse)
		{
			if(PointsToRemove.Contains(EdgeKey.PtNum0) || PointsToRemove.Contains(EdgeKey.PtNum1)) continue;
			bool bPt0IsBoundary = BoundaryPoints.Contains(EdgeKey.PtNum0), bPt1IsBoundary = BoundaryPoints.Contains(EdgeKey.PtNum1);
			int64 KeepPt, RemovePt;
			if(bPt0IsBoundary && !bPt1IsBoundary) { KeepPt = EdgeKey.PtNum0; RemovePt = EdgeKey.PtNum1; }
			else if(!bPt0IsBoundary && bPt1IsBoundary) { KeepPt = EdgeKey.PtNum1; RemovePt = EdgeKey.PtNum0; }
			else { KeepPt = EdgeKey.PtNum0; RemovePt = EdgeKey.PtNum1; SetP(VCI, KeepPt, (GetP(VCI, EdgeKey.PtNum0) + GetP(VCI, EdgeKey.PtNum1)) * 0.5); }
			PointMergeMap.Add(RemovePt, KeepPt);
			PointsToRemove.Add(RemovePt);
		}
	});
	Ctx.Commit();

	TMap<int64, int64> ResolvedMergeMap;
	for(auto& Pair : PointMergeMap)
	{
		int64 FinalTarget = Pair.Value;
		while(PointMergeMap.Contains(FinalTarget)) FinalTarget = PointMergeMap[FinalTarget];
		ResolvedMergeMap.Add(Pair.Key, FinalTarget);
	}
	
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIndex = VCI.SourceElem;
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, PrimIndex);
		if(PrimType != EVexKit_PrimitiveType::POLYGON) return;
		
		TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
		if(PrimPoints.Num() != 3) return;
		
		TArray<int64> NewPrimPoints;
		for(int64 PtNum : PrimPoints) NewPrimPoints.Add(ResolvedMergeMap.Contains(PtNum) ? ResolvedMergeMap[PtNum] : PtNum);
		TSet<int64> UniquePoints(NewPrimPoints);
		if(UniquePoints.Num() < 3) RemovePrim(VCI, PrimIndex, false);
		else if(NewPrimPoints != PrimPoints) SetPrimPoints(VCI, PrimIndex, NewPrimPoints);
	});
	Ctx.Commit();

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable { for(int64 PtNum : PointsToRemove) RemovePoint(VCI, PtNum, false); });
	Ctx.Commit();
	return EdgesToCollapse.Num();
}

int32 UVexKitNodeRemesh::FlipEdges(FVexKit_VexContext& Ctx)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;

	TMap<FVexKit_Edge, TArray<int64>> EdgeToPrimsMap;
	FVexKit_SpinLock EdgeLock;

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIndex = VCI.SourceElem;
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, PrimIndex);
		if(PrimType != EVexKit_PrimitiveType::POLYGON) return;
		
		TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
		if(PrimPoints.Num() != 3) return;
		
		for(int32 I = 0; I < 3; I++)
		{
			FVexKit_Edge EdgeKey(PrimPoints[I], PrimPoints[(I + 1) % 3]);
			UE::TScopeLock ScopeLock(EdgeLock);
			EdgeToPrimsMap.FindOrAdd(EdgeKey).Add(PrimIndex);
		}
	});
	Ctx.Commit();

	TArray<FVexKit_Edge> EdgesToFlip;
	for(auto& Pair : EdgeToPrimsMap) if(Pair.Value.Num() == 2) EdgesToFlip.Add(Pair.Key);
	if(EdgesToFlip.Num() == 0) return 0;

	int32 FlipCount = 0;
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		TSet<int64> ProcessedPrims;
		for(const FVexKit_Edge& EdgeKey : EdgesToFlip)
		{
			const TArray<int64>& Prims = EdgeToPrimsMap[EdgeKey];
			if(Prims.Num() != 2) continue;
			int64 Prim0 = Prims[0], Prim1 = Prims[1];
			if(ProcessedPrims.Contains(Prim0) || ProcessedPrims.Contains(Prim1)) continue;
			TArray<int64> Points0 = GetPrimPoints(VCI, Prim0), Points1 = GetPrimPoints(VCI, Prim1);
			if(Points0.Num() != 3 || Points1.Num() != 3) continue;
			int64 PtA = EdgeKey.PtNum0, PtB = EdgeKey.PtNum1, PtC = -1, PtD = -1;
			for(int64 Pt : Points0) if(Pt != PtA && Pt != PtB) { PtC = Pt; break; }
			for(int64 Pt : Points1) if(Pt != PtA && Pt != PtB) { PtD = Pt; break; }
			if(PtC < 0 || PtD < 0) continue;
			if(ShouldFlipEdge(VCI, PtA, PtB, PtC, PtD))
			{
				RemovePrim(VCI, Prim0, false); RemovePrim(VCI, Prim1, false);
				FVector VA = GetP(VCI, PtA), VB = GetP(VCI, PtB), VC = GetP(VCI, PtC), VD = GetP(VCI, PtD);
				FVector OrigNormal = FVector::CrossProduct(VB - VA, VC - VA);
				FVector NewNormal1 = FVector::CrossProduct(VC - VA, VD - VA);
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, FVector::DotProduct(OrigNormal, NewNormal1) >= 0 ? TArray<int64>{PtA, PtC, PtD} : TArray<int64>{PtA, PtD, PtC});
				FVector NewNormal2 = FVector::CrossProduct(VD - VB, VC - VB);
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, FVector::DotProduct(OrigNormal, NewNormal2) >= 0 ? TArray<int64>{PtB, PtD, PtC} : TArray<int64>{PtB, PtC, PtD});
				ProcessedPrims.Add(Prim0); ProcessedPrims.Add(Prim1); FlipCount++;
			}
		}
	});
	Ctx.Commit();
	return FlipCount;
}

void UVexKitNodeRemesh::LaplacianSmooth(
	FVexKit_VexContext& Ctx,
	double SmoothingStrength,
	bool bPreserveBoundary)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;

	TSet<int64> BoundaryPoints;
	if(bPreserveBoundary) DetectBoundaryPoints(Ctx, BoundaryPoints);

	TMap<int64, TSet<int64>> PointNeighbors;
	FVexKit_SpinLock NeighborLock;

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIndex = VCI.SourceElem;
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, PrimIndex);
		if(PrimType != EVexKit_PrimitiveType::POLYGON) return;
		
		TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
		for(int32 I = 0; I < PrimPoints.Num(); I++)
		{
			int64 PtNum = PrimPoints[I], PrevPt = PrimPoints[(I - 1 + PrimPoints.Num()) % PrimPoints.Num()], NextPt = PrimPoints[(I + 1) % PrimPoints.Num()];
			UE::TScopeLock ScopeLock(NeighborLock);
			PointNeighbors.FindOrAdd(PtNum).Add(PrevPt);
			PointNeighbors.FindOrAdd(PtNum).Add(NextPt);
		}
	});
	Ctx.Commit();

	TMap<int64, FVector> NewPositions;
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PtNum = VCI.SourceElem;
		if(bPreserveBoundary && BoundaryPoints.Contains(PtNum)) return;
		if(!PointNeighbors.Contains(PtNum)) return;
		const TSet<int64>& Neighbors = PointNeighbors[PtNum];
		if(Neighbors.Num() == 0) return;
		FVector Centroid = FVector::ZeroVector;
		for(int64 NeighborPt : Neighbors) Centroid += GetP(VCI, NeighborPt);
		Centroid /= Neighbors.Num();
		UE::TScopeLock ScopeLock(NeighborLock);
		NewPositions.Add(PtNum, FMath::Lerp(GetP(VCI, PtNum), Centroid, SmoothingStrength));
	});
	Ctx.Commit();

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable { for(auto& Pair : NewPositions) SetP(VCI, Pair.Key, Pair.Value); });
	Ctx.Commit();
}

void UVexKitNodeRemesh::DetectBoundaryPoints(
	FVexKit_VexContext& Ctx,
	TSet<int64>& OutBoundaryPoints)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;

	TMap<FVexKit_Edge, int32> EdgeCount;
	FVexKit_SpinLock EdgeLock;

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIndex = VCI.SourceElem;
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, PrimIndex);
		if(PrimType != EVexKit_PrimitiveType::POLYGON) return;
		
		TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
		for(int32 I = 0; I < PrimPoints.Num(); I++)
		{
			FVexKit_Edge EdgeKey(PrimPoints[I], PrimPoints[(I + 1) % PrimPoints.Num()]);
			UE::TScopeLock ScopeLock(EdgeLock);
			EdgeCount.FindOrAdd(EdgeKey)++;
		}
	});
	Ctx.Reset();

	for(auto& Pair : EdgeCount) if(Pair.Value == 1) { OutBoundaryPoints.Add(Pair.Key.PtNum0); OutBoundaryPoints.Add(Pair.Key.PtNum1); }
}

void UVexKitNodeRemesh::DetectHardEdgePoints(
	FVexKit_VexContext& Ctx,
	double HardEdgeAngleDeg,
	TSet<int64>& OutHardEdgePoints)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;

	double CosThreshold = FMath::Cos(FMath::DegreesToRadians(HardEdgeAngleDeg));
	TMap<FVexKit_Edge, TArray<FVector>> EdgeNormals;
	FVexKit_SpinLock EdgeLock;

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIndex = VCI.SourceElem;
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, PrimIndex);
		if(PrimType != EVexKit_PrimitiveType::POLYGON) return;
		
		TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
		if(PrimPoints.Num() < 3) return;
		FVector Normal = FVector::CrossProduct(GetP(VCI, PrimPoints[1]) - GetP(VCI, PrimPoints[0]), GetP(VCI, PrimPoints[2]) - GetP(VCI, PrimPoints[0])).GetSafeNormal();
		for(int32 I = 0; I < PrimPoints.Num(); I++)
		{
			FVexKit_Edge EdgeKey(PrimPoints[I], PrimPoints[(I + 1) % PrimPoints.Num()]);
			UE::TScopeLock ScopeLock(EdgeLock);
			EdgeNormals.FindOrAdd(EdgeKey).Add(Normal);
		}
	});
	Ctx.Reset();

	for(auto& Pair : EdgeNormals) if(Pair.Value.Num() == 2 && FVector::DotProduct(Pair.Value[0], Pair.Value[1]) < CosThreshold) { OutHardEdgePoints.Add(Pair.Key.PtNum0); OutHardEdgePoints.Add(Pair.Key.PtNum1); }
}

double UVexKitNodeRemesh::GetEdgeLength(
	FVexKit_VexContextInstance& VCI,
	int64 PtNum0,
	int64 PtNum1)
{
	using namespace VexKit_Func::Attribute;
	
	FVector Pos0 = GetP(VCI, PtNum0);
	FVector Pos1 = GetP(VCI, PtNum1);
	return FVector::Distance(Pos0, Pos1);
}

double UVexKitNodeRemesh::GetTriangleQuality(
	const FVector& V0,
	const FVector& V1,
	const FVector& V2)
{
	return VexKit_Utils::VexKit_Math::GetTriangleQuality(V0, V1, V2);
}

bool UVexKitNodeRemesh::ShouldFlipEdge(
	FVexKit_VexContextInstance& VCI,
	int64 PtA, int64 PtB,
	int64 PtC, int64 PtD)
{
	using namespace VexKit_Func::Attribute;
	
	FVector VA = GetP(VCI, PtA);
	FVector VB = GetP(VCI, PtB);
	FVector VC = GetP(VCI, PtC);
	FVector VD = GetP(VCI, PtD);
	
	// 首先检查四边形是否凸（翻转边的必要条件）
	// 四边形顶点顺序: A -> C -> B -> D (或类似)
	// 检查D是否在三角形ABC的同一侧
	FVector NormalABC = FVector::CrossProduct(VB - VA, VC - VA);
	FVector NormalABD = FVector::CrossProduct(VB - VA, VD - VA);
	
	// 如果C和D在边AB的同一侧，则四边形不是凸的，不能翻转
	if(FVector::DotProduct(NormalABC, NormalABD) > 0)
	{
		return false;
	}
	
	// 检查翻转后的边CD是否会穿过原边AB
	// 即检查A和B是否在边CD的两侧
	FVector NormalCDA = FVector::CrossProduct(VD - VC, VA - VC);
	FVector NormalCDB = FVector::CrossProduct(VD - VC, VB - VC);
	
	if(FVector::DotProduct(NormalCDA, NormalCDB) > 0)
	{
		return false;
	}
	
	// 当前配置的质量（边 A-B）
	double QualityBefore = FMath::Min(
		GetTriangleQuality(VA, VB, VC),
		GetTriangleQuality(VA, VD, VB)
	);
	
	// 翻转后的质量（边 C-D）
	double QualityAfter = FMath::Min(
		GetTriangleQuality(VA, VC, VD),
		GetTriangleQuality(VB, VD, VC)
	);
	
	// 只有当质量显著提高时才翻转
	return QualityAfter > QualityBefore + 0.01;
}

FVector UVexKitNodeRemesh::ComputeVertexNormal(
	FVexKit_VexContextInstance& VCI,
	int64 PtNum)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	TArray<int64> Prims = GetPointPrims(VCI, PtNum);
	
	FVector Normal = FVector::ZeroVector;
	for(int64 PrimIndex : Prims)
	{
		TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
		if(PrimPoints.Num() < 3) continue;
		
		FVector V0 = GetP(VCI, PrimPoints[0]);
		FVector V1 = GetP(VCI, PrimPoints[1]);
		FVector V2 = GetP(VCI, PrimPoints[2]);
		
		FVector FaceNormal = FVector::CrossProduct(V1 - V0, V2 - V0);
		Normal += FaceNormal; // 使用面积加权
	}
	
	return Normal.GetSafeNormal();
}
