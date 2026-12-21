#include "VexKitNode/VexKitNodeEdgeEqualize.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeEdgeEqualize::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeEdgeEqualizeParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// Pass 1: 收集边、邻接关系和统计信息
	TSet<FVexKit_Edge> EdgeSet;
	TMap<int64, TSet<int64>> PointNeighbors;
	TSet<int64> BoundaryPts, AffectedPts;
	FVexKit_SpinLock Lock;

	double TotalLen = 0.0, MinLen = DBL_MAX, MaxLen = 0.0;
	int32 EdgeCount = 0;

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

			double Len = FVector::Dist(GetP(VCI, Pt0), GetP(VCI, Pt1));

			UE::TScopeLock ScopeLock(Lock);
			if (!EdgeSet.Contains(Edge))
			{
				EdgeSet.Add(Edge);
				TotalLen += Len;
				MinLen = FMath::Min(MinLen, Len);
				MaxLen = FMath::Max(MaxLen, Len);
				EdgeCount++;
			}
			PointNeighbors.FindOrAdd(Pt0).Add(Pt1);
			PointNeighbors.FindOrAdd(Pt1).Add(Pt0);
			AffectedPts.Add(Pt0);
			AffectedPts.Add(Pt1);
		}
	});
	Ctx.Commit();

	if (EdgeCount == 0)
	{
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}

	// 计算目标边长
	double TargetLen = Param.TargetLengthMode == EVexKitEdgeEqualizeMode::Average ? TotalLen / EdgeCount :
	                   Param.TargetLengthMode == EVexKitEdgeEqualizeMode::Minimum ? MinLen :
	                   Param.TargetLengthMode == EVexKitEdgeEqualizeMode::Maximum ? MaxLen : Param.CustomTargetLength;

	// 检测边界点
	if (Param.bPreserveBoundary)
	{
		TMap<FVexKit_Edge, int32> EdgeCountMap;
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
		{
			int64 PrimIdx = VCI.SourceElem;
			if (GetPrimType(VCI, PrimIdx) != EVexKit_PrimitiveType::POLYGON) return;

			TArray<int64> Pts = GetPrimPoints(VCI, PrimIdx);
			for (int32 I = 0; I < Pts.Num(); I++)
			{
				FVexKit_Edge Edge(Pts[I], Pts[(I + 1) % Pts.Num()]);
				UE::TScopeLock ScopeLock(Lock);
				EdgeCountMap.FindOrAdd(Edge)++;
			}
		});
		Ctx.Commit();

		for (auto& Pair : EdgeCountMap)
			if (Pair.Value == 1) { BoundaryPts.Add(Pair.Key.PtNum0); BoundaryPts.Add(Pair.Key.PtNum1); }
	}

	// Pass 2: 迭代均衡
	for (int32 Iter = 0; Iter < Param.Iterations; Iter++)
	{
		TMap<int64, FVector> Displacements;

		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
		{
			for (int64 Pt : AffectedPts)
			{
				if (Param.bPreserveBoundary && BoundaryPts.Contains(Pt)) continue;

				TSet<int64>* Neighbors = PointNeighbors.Find(Pt);
				if (!Neighbors || Neighbors->Num() == 0) continue;

				FVector CurPos = GetP(VCI, Pt);
				FVector Disp = FVector::ZeroVector;

				for (int64 N : *Neighbors)
				{
					FVector Dir = GetP(VCI, N) - CurPos;
					double Len = Dir.Size();
					if (Len > SMALL_NUMBER)
						Disp += (Dir / Len) * (Len - TargetLen) * 0.5;
				}

				Displacements.Add(Pt, Disp / Neighbors->Num() * Param.RelaxFactor);
			}

			for (auto& Pair : Displacements)
				SetP(VCI, Pair.Key, GetP(VCI, Pair.Key) + Pair.Value);
		});
		Ctx.Commit();
	}

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
