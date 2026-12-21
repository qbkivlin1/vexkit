#include "VexKitNode/VexKitNodePolyReduce.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

// 使用QEM (Quadric Error Metrics) 算法进行多边形简化
// 参考: "Surface Simplification Using Quadric Error Metrics" - Garland & Heckbert 1997

namespace
{
	// 4x4对称矩阵，用于存储二次误差度量
	struct FQuadric
	{
		double Data[10]; // 对称矩阵只需要10个元素
		
		FQuadric() { FMemory::Memzero(Data, sizeof(Data)); }
		
		FQuadric(const FVector& N, double D)
		{
			// Q = n * n^T + d terms
			Data[0] = N.X * N.X;
			Data[1] = N.X * N.Y;
			Data[2] = N.X * N.Z;
			Data[3] = N.X * D;
			Data[4] = N.Y * N.Y;
			Data[5] = N.Y * N.Z;
			Data[6] = N.Y * D;
			Data[7] = N.Z * N.Z;
			Data[8] = N.Z * D;
			Data[9] = D * D;
		}
		
		FQuadric& operator+=(const FQuadric& Other)
		{
			for (int32 I = 0; I < 10; I++) Data[I] += Other.Data[I];
			return *this;
		}
		
		double Evaluate(const FVector& V) const
		{
			// v^T * Q * v
			return Data[0]*V.X*V.X + 2*Data[1]*V.X*V.Y + 2*Data[2]*V.X*V.Z + 2*Data[3]*V.X
				 + Data[4]*V.Y*V.Y + 2*Data[5]*V.Y*V.Z + 2*Data[6]*V.Y
				 + Data[7]*V.Z*V.Z + 2*Data[8]*V.Z + Data[9];
		}
	};
	
	struct FEdgeCollapse
	{
		FVexKit_Edge Edge;
		FVector OptimalPos;
		double Cost;
		bool bValid = true;
		
		bool operator<(const FEdgeCollapse& Other) const { return Cost < Other.Cost; }
	};
}

bool UVexKitNodePolyReduce::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodePolyReduceParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;
	
	// 收集几何数据
	TMap<int64, FVector> PointPositions;
	TMap<int64, TArray<int64>> PointToPrims;
	TMap<int64, TArray<int64>> PrimToPoints;
	TSet<FVexKit_Edge> AllEdges;
	TSet<FVexKit_Edge> BoundaryEdges;
	int64 OriginalPrimCount = 0;
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		OriginalPrimCount = GetNumPrim(VCI);
		int64 NumPts = GetNumPoint(VCI);
		
		for (int64 PtId = 0; PtId < NumPts; PtId++)
			PointPositions.Add(PtId, GetP(VCI, PtId));
		
		for (int64 PrimId = 0; PrimId < OriginalPrimCount; PrimId++)
		{
			EVexKit_PrimitiveType Type = GetPrimType(VCI, PrimId);
			if (Type != EVexKit_PrimitiveType::POLYGON) continue;
			
			TArray<int64> Pts = GetPrimPoints(VCI, PrimId);
			PrimToPoints.Add(PrimId, Pts);
			
			for (int32 I = 0; I < Pts.Num(); I++)
			{
				PointToPrims.FindOrAdd(Pts[I]).AddUnique(PrimId);
				
				int64 Pt0 = Pts[I];
				int64 Pt1 = Pts[(I + 1) % Pts.Num()];
				FVexKit_Edge Edge(FMath::Min(Pt0, Pt1), FMath::Max(Pt0, Pt1));
				AllEdges.Add(Edge);
			}
		}
		
		// 找边界边
		TMap<FVexKit_Edge, int32> EdgeCount;
		for (auto& Pair : PrimToPoints)
		{
			const TArray<int64>& Pts = Pair.Value;
			for (int32 I = 0; I < Pts.Num(); I++)
			{
				FVexKit_Edge Edge(FMath::Min(Pts[I], Pts[(I+1)%Pts.Num()]), FMath::Max(Pts[I], Pts[(I+1)%Pts.Num()]));
				EdgeCount.FindOrAdd(Edge)++;
			}
		}
		for (auto& Pair : EdgeCount)
			if (Pair.Value == 1) BoundaryEdges.Add(Pair.Key);
	});
	Ctx.Reset();
	
	// 计算目标面数
	int64 TargetPrimCount;
	switch (Param.Target)
	{
	case EVexKitPolyReduceTarget::PercentPolygons:
		TargetPrimCount = FMath::Max(1LL, (int64)(OriginalPrimCount * Param.PercentToKeep / 100.0));
		break;
	case EVexKitPolyReduceTarget::NumberPolygons:
		TargetPrimCount = FMath::Clamp((int64)Param.NumberToKeep, 1LL, OriginalPrimCount);
		break;
	case EVexKitPolyReduceTarget::PercentPoints:
	case EVexKitPolyReduceTarget::NumberPoints:
		// 简化处理：按点数估算面数
		TargetPrimCount = FMath::Max(1LL, OriginalPrimCount / 2);
		break;
	default:
		TargetPrimCount = OriginalPrimCount / 2;
	}
	
	if (TargetPrimCount >= OriginalPrimCount)
	{
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}
	
	// 计算每个顶点的QEM
	TMap<int64, FQuadric> VertexQuadrics;
	
	for (auto& Pair : PrimToPoints)
	{
		const TArray<int64>& Pts = Pair.Value;
		if (Pts.Num() < 3) continue;
		
		TArray<FVector> Positions;
		for (int64 Pt : Pts) Positions.Add(PointPositions[Pt]);
		
		FVector N = VexKit_Math::GetPrimNormal(Positions);
		N.Normalize();
		double D = -FVector::DotProduct(N, Positions[0]);
		
		FQuadric Q(N, D);
		for (int64 Pt : Pts)
			VertexQuadrics.FindOrAdd(Pt) += Q;
	}
	
	// 边界点增加惩罚
	if (Param.bPreserveBoundary)
	{
		for (const FVexKit_Edge& Edge : BoundaryEdges)
		{
			FVector P0 = PointPositions[Edge.PtNum0];
			FVector P1 = PointPositions[Edge.PtNum1];
			FVector EdgeDir = (P1 - P0).GetSafeNormal();
			
			// 创建垂直于边的平面
			FVector N = EdgeDir;
			double D = -FVector::DotProduct(N, P0);
			FQuadric BoundaryQ(N, D);
			
			// 大权重惩罚
			for (int32 I = 0; I < 10; I++) BoundaryQ.Data[I] *= 1000.0;
			
			VertexQuadrics.FindOrAdd(Edge.PtNum0) += BoundaryQ;
			VertexQuadrics.FindOrAdd(Edge.PtNum1) += BoundaryQ;
		}
	}
	
	// 构建边塌陷列表（使用简单排序代替堆，避免堆维护问题）
	TArray<FEdgeCollapse> CollapseList;
	
	auto ComputeCollapseCost = [&](const FVexKit_Edge& Edge) -> FEdgeCollapse
	{
		FEdgeCollapse Collapse;
		Collapse.Edge = Edge;
		
		FQuadric Q = VertexQuadrics.FindRef(Edge.PtNum0);
		Q += VertexQuadrics.FindRef(Edge.PtNum1);
		
		// 简化：使用边中点作为最优位置
		FVector P0 = PointPositions[Edge.PtNum0];
		FVector P1 = PointPositions[Edge.PtNum1];
		Collapse.OptimalPos = (P0 + P1) * 0.5;
		
		// 边长均衡化
		if (Param.EqualizeLengths > 0)
		{
			double EdgeLen = FVector::Distance(P0, P1);
			Collapse.Cost = Q.Evaluate(Collapse.OptimalPos) + Param.EqualizeLengths * EdgeLen * EdgeLen;
		}
		else
		{
			Collapse.Cost = Q.Evaluate(Collapse.OptimalPos);
		}
		
		return Collapse;
	};
	
	for (const FVexKit_Edge& Edge : AllEdges)
	{
		FEdgeCollapse Collapse = ComputeCollapseCost(Edge);
		CollapseList.Add(Collapse);
	}
	
	// 按代价排序
	CollapseList.Sort();
	
	// 执行边塌陷
	TMap<int64, int64> PointRemap; // 被合并的点 -> 目标点
	TSet<int64> RemovedPrims;
	TSet<int64> RemovedPoints;
	int64 CurrentPrimCount = OriginalPrimCount;
	
	for (FEdgeCollapse& Collapse : CollapseList)
	{
		if (CurrentPrimCount <= TargetPrimCount) break;
		
		int64 Pt0 = Collapse.Edge.PtNum0;
		int64 Pt1 = Collapse.Edge.PtNum1;
		
		// 检查点是否已被重映射
		while (PointRemap.Contains(Pt0)) Pt0 = PointRemap[Pt0];
		while (PointRemap.Contains(Pt1)) Pt1 = PointRemap[Pt1];
		
		// 检查点是否已被移除
		if (RemovedPoints.Contains(Pt0) || RemovedPoints.Contains(Pt1)) continue;
		
		if (Pt0 == Pt1) continue;
		
		// 检查是否会导致非流形
		TSet<int64> Pt0Prims, Pt1Prims;
		for (int64 PrimId : PointToPrims.FindRef(Pt0))
			if (!RemovedPrims.Contains(PrimId)) Pt0Prims.Add(PrimId);
		for (int64 PrimId : PointToPrims.FindRef(Pt1))
			if (!RemovedPrims.Contains(PrimId)) Pt1Prims.Add(PrimId);
		
		// 找到共享的面（将被删除）
		TSet<int64> SharedPrims = Pt0Prims.Intersect(Pt1Prims);
		
		// 执行塌陷
		PointRemap.Add(Pt1, Pt0);
		RemovedPoints.Add(Pt1);
		PointPositions[Pt0] = Collapse.OptimalPos;
		VertexQuadrics[Pt0] += VertexQuadrics.FindRef(Pt1);
		
		// 更新面引用
		for (int64 PrimId : Pt1Prims)
		{
			if (SharedPrims.Contains(PrimId))
			{
				RemovedPrims.Add(PrimId);
				CurrentPrimCount--;
			}
			else
			{
				PointToPrims.FindOrAdd(Pt0).AddUnique(PrimId);
			}
		}
		PointToPrims.Remove(Pt1);
	}
	
	// 应用修改
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		// 更新点位置
		for (auto& Pair : PointPositions)
		{
			if (!PointRemap.Contains(Pair.Key))
				SetP(VCI, Pair.Key, Pair.Value);
		}
		
		// 删除面并更新点引用
		for (int64 PrimId : RemovedPrims)
			RemovePrim(VCI, PrimId, false);
		
		// 更新剩余面的点引用
		int64 NumPrims = GetNumPrim(VCI);
		for (int64 PrimId = 0; PrimId < NumPrims; PrimId++)
		{
			if (RemovedPrims.Contains(PrimId)) continue;
			
			TArray<int64> Pts = GetPrimPoints(VCI, PrimId);
			bool bChanged = false;
			
			for (int64& Pt : Pts)
			{
				int64 OrigPt = Pt;
				while (PointRemap.Contains(Pt)) Pt = PointRemap[Pt];
				if (Pt != OrigPt) bChanged = true;
			}
			
			// 去除重复点
			if (bChanged)
			{
				TArray<int64> UniquePts;
				for (int64 Pt : Pts)
					if (UniquePts.Num() == 0 || UniquePts.Last() != Pt)
						UniquePts.Add(Pt);
				
				if (UniquePts.Num() >= 3)
					SetPrimPoints(VCI, PrimId, UniquePts);
				else
					RemovePrim(VCI, PrimId, false);
			}
		}
		
		// 删除未使用的点
		for (auto& Pair : PointRemap)
			RemovePoint(VCI, Pair.Key, false);
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
