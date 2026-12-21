#include "VexKitNode/VexKitNodeEdgeStraighten.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

namespace
{
	TArray<TArray<int64>> ExtractEdgeChains(const TSet<FVexKit_Edge>& Edges, const TMap<int64, TSet<int64>>& Neighbors)
	{
		TArray<TArray<int64>> Chains;
		TSet<FVexKit_Edge> Processed;

		// 找端点（只有一个邻居的点）
		TArray<int64> Endpoints;
		for (auto& Pair : Neighbors)
			if (Pair.Value.Num() == 1) Endpoints.Add(Pair.Key);

		// 从端点开始追踪链
		for (int64 Start : Endpoints)
		{
			bool bUsed = false;
			for (const auto& C : Chains) if (C.Contains(Start)) { bUsed = true; break; }
			if (bUsed) continue;

			TArray<int64> Chain;
			Chain.Add(Start);
			int64 Cur = Start, Prev = -1;

			while (true)
			{
				const TSet<int64>* N = Neighbors.Find(Cur);
				if (!N) break;

				int64 Next = -1;
				for (int64 Pt : *N)
				{
					if (Pt != Prev)
					{
						FVexKit_Edge E(Cur, Pt);
						if (Edges.Contains(E) && !Processed.Contains(E)) { Next = Pt; Processed.Add(E); break; }
					}
				}
				if (Next < 0) break;
				Chain.Add(Next);
				Prev = Cur;
				Cur = Next;
			}
			if (Chain.Num() >= 2) Chains.Add(Chain);
		}

		// 处理闭环
		for (const FVexKit_Edge& E : Edges)
		{
			if (Processed.Contains(E)) continue;

			TArray<int64> Chain = {E.PtNum0, E.PtNum1};
			Processed.Add(E);
			int64 Cur = E.PtNum1, Prev = E.PtNum0, Start = E.PtNum0;

			while (true)
			{
				const TSet<int64>* N = Neighbors.Find(Cur);
				if (!N) break;

				int64 Next = -1;
				for (int64 Pt : *N)
				{
					if (Pt != Prev)
					{
						FVexKit_Edge NE(Cur, Pt);
						if (Edges.Contains(NE) && !Processed.Contains(NE)) { Next = Pt; Processed.Add(NE); break; }
					}
				}
				if (Next < 0 || Next == Start) break;
				Chain.Add(Next);
				Prev = Cur;
				Cur = Next;
			}
			if (Chain.Num() >= 2) Chains.Add(Chain);
		}
		return Chains;
	}
}

bool UVexKitNodeEdgeStraighten::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeEdgeStraightenParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// Pass 1: 收集边和邻接关系
	TSet<FVexKit_Edge> EdgeSet;
	TMap<int64, TSet<int64>> PointNeighbors;
	TSet<int64> PointsInGroup;
	FVexKit_SpinLock Lock;

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIdx = VCI.SourceElem;
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, PrimIdx);
		if (PrimType != EVexKit_PrimitiveType::POLYGON && PrimType != EVexKit_PrimitiveType::POLYLINE) return;

		TArray<int64> Pts = GetPrimPoints(VCI, PrimIdx);
		if (Pts.Num() < 2) return;

		bool bClose = PrimType == EVexKit_PrimitiveType::POLYGON;
		int32 NumEdges = bClose ? Pts.Num() : Pts.Num() - 1;

		for (int32 I = 0; I < NumEdges; I++)
		{
			int64 Pt0 = Pts[I], Pt1 = Pts[(I + 1) % Pts.Num()];
			FVexKit_Edge Edge(Pt0, Pt1);
			if (!Param.EdgeGroup.IsEmpty() && GetEdgeGroup(VCI, Param.EdgeGroup, Edge) <= 0) continue;

			UE::TScopeLock ScopeLock(Lock);
			EdgeSet.Add(Edge);
			PointNeighbors.FindOrAdd(Pt0).Add(Pt1);
			PointNeighbors.FindOrAdd(Pt1).Add(Pt0);
		}
	});
	Ctx.Commit();

	// 收集点组
	if (!Param.PointGroup.IsEmpty())
	{
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) mutable
		{
			if (GetPointGroup(VCI, Param.PointGroup, VCI.SourceElem) > 0)
			{
				UE::TScopeLock ScopeLock(Lock);
				PointsInGroup.Add(VCI.SourceElem);
			}
		});
		Ctx.Commit();
	}

	if (EdgeSet.Num() == 0)
	{
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}

	TArray<TArray<int64>> Chains = ExtractEdgeChains(EdgeSet, PointNeighbors);
	if (Chains.Num() == 0)
	{
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}

	// Pass 2: 拉直边链
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		for (const TArray<int64>& Chain : Chains)
		{
			if (Chain.Num() < 3) continue;

			FVector StartPos = GetP(VCI, Chain[0]);
			FVector EndPos = GetP(VCI, Chain.Last());
			FVector LineDir = EndPos - StartPos;
			double TotalLen = LineDir.Size();
			if (TotalLen < SMALL_NUMBER) continue;
			LineDir /= TotalLen;

			// 计算累积距离
			TArray<double> CumDist = {0.0};
			double ChainLen = 0.0;
			for (int32 I = 1; I < Chain.Num(); I++)
			{
				ChainLen += FVector::Dist(GetP(VCI, Chain[I - 1]), GetP(VCI, Chain[I]));
				CumDist.Add(ChainLen);
			}

			int32 StartIdx = Param.bPreserveEndpoints ? 1 : 0;
			int32 EndIdx = Param.bPreserveEndpoints ? Chain.Num() - 1 : Chain.Num();

			for (int32 I = StartIdx; I < EndIdx; I++)
			{
				int64 Pt = Chain[I];
				if (!Param.PointGroup.IsEmpty() && !PointsInGroup.Contains(Pt)) continue;

				FVector CurPos = GetP(VCI, Pt);
				double T = Param.bUniformDistribution ? double(I) / (Chain.Num() - 1) : CumDist[I] / ChainLen;
				FVector TargetPos = StartPos + LineDir * TotalLen * T;
				SetP(VCI, Pt, FMath::Lerp(CurPos, TargetPos, Param.StraightenAmount));
			}
		}
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
