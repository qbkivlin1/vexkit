#include "VexKitNode/VexKitNodeEdgeCollapse.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeEdgeCollapse::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeEdgeCollapseParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// Pass 1: 收集边和边界点
	TMap<FVexKit_Edge, TArray<int64>> EdgeToPrims;
	TSet<int64> BoundaryPts;
	TArray<FVexKit_Edge> EdgesToCollapse;
	FVexKit_SpinLock Lock;

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIdx = VCI.SourceElem;
		if (GetPrimType(VCI, PrimIdx) != EVexKit_PrimitiveType::POLYGON) return;

		TArray<int64> Pts = GetPrimPoints(VCI, PrimIdx);
		if (Pts.Num() < 3) return;

		for (int32 I = 0; I < Pts.Num(); I++)
		{
			FVexKit_Edge Edge(Pts[I], Pts[(I + 1) % Pts.Num()]);
			UE::TScopeLock ScopeLock(Lock);
			EdgeToPrims.FindOrAdd(Edge).AddUnique(PrimIdx);
		}
	});
	Ctx.Commit();

	// 检测边界点
	if (Param.bPreserveBoundary)
	{
		for (auto& Pair : EdgeToPrims)
		{
			if (Pair.Value.Num() == 1)
			{
				BoundaryPts.Add(Pair.Key.PtNum0);
				BoundaryPts.Add(Pair.Key.PtNum1);
			}
		}
	}

	// Pass 2: 筛选边并构建映射
	TMap<int64, int64> PointRemap;
	TSet<int64> ProcessedPts;

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		// 筛选需要折叠的边
		for (auto& Pair : EdgeToPrims)
		{
			const FVexKit_Edge& E = Pair.Key;
			if (!Param.EdgeGroup.IsEmpty() && GetEdgeGroup(VCI, Param.EdgeGroup, E) <= 0) continue;
			if (Param.bPreserveBoundary && BoundaryPts.Contains(E.PtNum0) && BoundaryPts.Contains(E.PtNum1)) continue;

			if (Param.CollapseMode == EVexKitEdgeCollapseMode::ShortestEdge)
			{
				if (FVector::Dist(GetP(VCI, E.PtNum0), GetP(VCI, E.PtNum1)) > Param.MaxEdgeLength) continue;
			}
			EdgesToCollapse.Add(E);
		}

		// 按边长排序
		if (Param.CollapseMode == EVexKitEdgeCollapseMode::ShortestEdge)
		{
			EdgesToCollapse.Sort([&VCI](const FVexKit_Edge& A, const FVexKit_Edge& B)
			{
				return FVector::DistSquared(GetP(VCI, A.PtNum0), GetP(VCI, A.PtNum1)) <
				       FVector::DistSquared(GetP(VCI, B.PtNum0), GetP(VCI, B.PtNum1));
			});
		}

		// 构建点合并映射
		for (const FVexKit_Edge& E : EdgesToCollapse)
		{
			if (ProcessedPts.Contains(E.PtNum0) || ProcessedPts.Contains(E.PtNum1)) continue;

			int64 KeepPt, RemovePt;
			FVector NewPos;
			FVector P0 = GetP(VCI, E.PtNum0), P1 = GetP(VCI, E.PtNum1);
			bool bP0Boundary = BoundaryPts.Contains(E.PtNum0), bP1Boundary = BoundaryPts.Contains(E.PtNum1);

			switch (Param.CollapseMode)
			{
			case EVexKitEdgeCollapseMode::FirstPoint:
				KeepPt = E.PtNum0; RemovePt = E.PtNum1; NewPos = P0; break;
			case EVexKitEdgeCollapseMode::SecondPoint:
				KeepPt = E.PtNum1; RemovePt = E.PtNum0; NewPos = P1; break;
			default: // Midpoint, ShortestEdge
				if (bP0Boundary && !bP1Boundary) { KeepPt = E.PtNum0; RemovePt = E.PtNum1; NewPos = P0; }
				else if (!bP0Boundary && bP1Boundary) { KeepPt = E.PtNum1; RemovePt = E.PtNum0; NewPos = P1; }
				else { KeepPt = E.PtNum0; RemovePt = E.PtNum1; NewPos = (P0 + P1) * 0.5; }
				break;
			}

			SetP(VCI, KeepPt, NewPos);
			PointRemap.Add(RemovePt, KeepPt);
			ProcessedPts.Add(E.PtNum0);
			ProcessedPts.Add(E.PtNum1);
		}
	});
	Ctx.Commit();

	if (PointRemap.Num() == 0)
	{
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}

	// 解析链式映射
	TMap<int64, int64> ResolvedRemap;
	for (auto& Pair : PointRemap)
	{
		int64 Target = Pair.Value;
		while (PointRemap.Contains(Target)) Target = PointRemap[Target];
		ResolvedRemap.Add(Pair.Key, Target);
	}

	// Pass 3: 更新Prim点引用
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIdx = VCI.SourceElem;
		if (GetPrimType(VCI, PrimIdx) != EVexKit_PrimitiveType::POLYGON) return;

		TArray<int64> Pts = GetPrimPoints(VCI, PrimIdx);
		TArray<int64> NewPts;
		bool bChanged = false;

		for (int64 Pt : Pts)
		{
			int64 NewPt = ResolvedRemap.Contains(Pt) ? ResolvedRemap[Pt] : Pt;
			if (NewPt != Pt) bChanged = true;
			if (NewPts.Num() == 0 || NewPts.Last() != NewPt) NewPts.Add(NewPt);
			else bChanged = true;
		}

		if (NewPts.Num() > 1 && NewPts[0] == NewPts.Last()) { NewPts.Pop(); bChanged = true; }

		TSet<int64> Unique(NewPts);
		if (Param.bRemoveDegenerateFaces && Unique.Num() < 3) RemovePrim(VCI, PrimIdx, false);
		else if (bChanged && NewPts.Num() >= 3) SetPrimPoints(VCI, PrimIdx, NewPts);
	});
	Ctx.Commit();

	// Pass 4: 删除未使用的点
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		if (ResolvedRemap.Contains(VCI.SourceElem)) RemovePoint(VCI, VCI.SourceElem, false);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
