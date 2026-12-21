#include "VexKitNode/VexKitNodeHole.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeHole::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeHoleParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	FVexKit_SpinLock Lock;

	// 收集内部面（Group指定的面）和外部面
	TSet<int64> InnerPrims;
	TSet<int64> OuterPrims;
	TMap<int64, TArray<int64>> PrimToPoints;
	TMap<int64, FVector> PrimCenters;
	TMap<int64, FVector> PrimNormals;

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		const int64 NumPrims = GetNumPrim(VCI);
		for (int64 PrimId = 0; PrimId < NumPrims; PrimId++)
		{
			TArray<int64> Pts = GetPrimPoints(VCI, PrimId);
			PrimToPoints.Add(PrimId, Pts);
			
			TArray<FVector> Positions = GetP_Batch(VCI, Pts);
			PrimCenters.Add(PrimId, VexKit_Math::GetCenterPoint(Positions));
			PrimNormals.Add(PrimId, VexKit_Math::GetPrimNormal(Positions));
		}
	});
	Ctx.Reset();

	// 根据Group分类内外面
	if (Patterns.Num() > 0)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
		{
			UE::TScopeLock ScopeLock(Lock);
			InnerPrims.Add(VCI.SourceElem);
		});
		Ctx.Reset();
		
		for (auto& Pair : PrimToPoints)
			if (!InnerPrims.Contains(Pair.Key))
				OuterPrims.Add(Pair.Key);
	}
	else
	{
		InNode.Log += TEXT("No group specified for inner faces\n");
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}

	if (InnerPrims.Num() == 0)
	{
		InNode.Log += TEXT("No inner faces found\n");
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}

	// 找到内部面的边界环
	TArray<TPair<int64, int64>> InnerEdges;
	for (int64 PrimId : InnerPrims)
	{
		TArray<int64>& Pts = PrimToPoints[PrimId];
		for (int32 I = 0; I < Pts.Num(); I++)
			InnerEdges.Add(TPair<int64, int64>(Pts[I], Pts[(I + 1) % Pts.Num()]));
	}

	TArray<TArray<int64>> InnerLoops;
	VexKit_Geometry::FindBoundaryLoops(InnerEdges, InnerLoops);

	if (InnerLoops.Num() == 0)
	{
		InNode.Log += TEXT("No boundary loops found for inner faces\n");
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}

	// 找到外部面的边界环（与内部面相邻的边界）
	TArray<TPair<int64, int64>> OuterEdges;
	for (int64 PrimId : OuterPrims)
	{
		TArray<int64>& Pts = PrimToPoints[PrimId];
		for (int32 I = 0; I < Pts.Num(); I++)
			OuterEdges.Add(TPair<int64, int64>(Pts[I], Pts[(I + 1) % Pts.Num()]));
	}

	TArray<TArray<int64>> OuterLoops;
	VexKit_Geometry::FindBoundaryLoops(OuterEdges, OuterLoops);

	// 匹配内外边界环
	struct FLoopPair
	{
		TArray<int64> InnerLoop;
		TArray<int64> OuterLoop;
	};
	TArray<FLoopPair> MatchedPairs;

	const double DistTolSq = Param.DistanceTolerance * Param.DistanceTolerance;
	const double AngleTolCos = FMath::Cos(FMath::DegreesToRadians(Param.AngleTolerance));

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (const TArray<int64>& InnerLoop : InnerLoops)
		{
			// 计算内环中心和法线
			TArray<FVector> InnerPositions;
			for (int64 PtId : InnerLoop)
				InnerPositions.Add(GetP(VCI, PtId));
			FVector InnerCenter = VexKit_Math::GetCenterPoint(InnerPositions);
			FVector InnerNormal = VexKit_Math::GetPrimNormal(InnerPositions);

			// 找最近的外环
			int32 BestOuterIdx = INDEX_NONE;
			double BestDist = DBL_MAX;

			for (int32 OuterIdx = 0; OuterIdx < OuterLoops.Num(); OuterIdx++)
			{
				const TArray<int64>& OuterLoop = OuterLoops[OuterIdx];
				
				TArray<FVector> OuterPositions;
				for (int64 PtId : OuterLoop)
					OuterPositions.Add(GetP(VCI, PtId));
				FVector OuterCenter = VexKit_Math::GetCenterPoint(OuterPositions);
				FVector OuterNormal = VexKit_Math::GetPrimNormal(OuterPositions);

				double Dist = FVector::DistSquared(InnerCenter, OuterCenter);
				double NormalDot = FMath::Abs(FVector::DotProduct(InnerNormal, OuterNormal));

				if (Dist < BestDist && NormalDot > AngleTolCos)
				{
					BestDist = Dist;
					BestOuterIdx = OuterIdx;
				}
			}

			if (BestOuterIdx != INDEX_NONE)
			{
				FLoopPair Pair;
				Pair.InnerLoop = InnerLoop;
				Pair.OuterLoop = OuterLoops[BestOuterIdx];
				MatchedPairs.Add(Pair);
			}
		}
	});
	Ctx.Reset();

	if (MatchedPairs.Num() == 0)
	{
		InNode.Log += TEXT("No matching loop pairs found\n");
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}

	// 创建桥接面
	int32 BridgeCount = 0;

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (const FLoopPair& Pair : MatchedPairs)
		{
			const TArray<int64>& Inner = Pair.InnerLoop;
			const TArray<int64>& Outer = Pair.OuterLoop;

			if (Inner.Num() < 3 || Outer.Num() < 3) continue;

			// 找到最佳起始点匹配
			int32 BestOuterStart = 0;
			double BestMatchDist = DBL_MAX;

			FVector InnerStart = GetP(VCI, Inner[0]);
			for (int32 I = 0; I < Outer.Num(); I++)
			{
				double Dist = FVector::DistSquared(InnerStart, GetP(VCI, Outer[I]));
				if (Dist < BestMatchDist)
				{
					BestMatchDist = Dist;
					BestOuterStart = I;
				}
			}

			// 检查方向是否需要反转
			TArray<FVector> InnerPos, OuterPos;
			for (int64 Pt : Inner) InnerPos.Add(GetP(VCI, Pt));
			for (int64 Pt : Outer) OuterPos.Add(GetP(VCI, Pt));
			
			FVector InnerN = VexKit_Math::GetPrimNormal(InnerPos);
			FVector OuterN = VexKit_Math::GetPrimNormal(OuterPos);
			bool bReverseOuter = FVector::DotProduct(InnerN, OuterN) > 0;

			// 创建桥接四边形
			const int32 InnerCount = Inner.Num();
			const int32 OuterCount = Outer.Num();
			const int32 MaxCount = FMath::Max(InnerCount, OuterCount);

			for (int32 I = 0; I < MaxCount; I++)
			{
				int32 InnerIdx1 = I % InnerCount;
				int32 InnerIdx2 = (I + 1) % InnerCount;
				
				int32 OuterIdx1, OuterIdx2;
				if (bReverseOuter)
				{
					OuterIdx1 = (BestOuterStart - I % OuterCount + OuterCount) % OuterCount;
					OuterIdx2 = (BestOuterStart - (I + 1) % OuterCount + OuterCount) % OuterCount;
				}
				else
				{
					OuterIdx1 = (BestOuterStart + I) % OuterCount;
					OuterIdx2 = (BestOuterStart + I + 1) % OuterCount;
				}

				TArray<int64> QuadPts;
				QuadPts.Add(Inner[InnerIdx1]);
				QuadPts.Add(Inner[InnerIdx2]);
				QuadPts.Add(Outer[OuterIdx2]);
				QuadPts.Add(Outer[OuterIdx1]);

				// 去除重复点
				TArray<int64> CleanPts;
				for (int64 Pt : QuadPts)
					if (CleanPts.Num() == 0 || CleanPts.Last() != Pt)
						CleanPts.Add(Pt);
				if (CleanPts.Num() > 1 && CleanPts[0] == CleanPts.Last())
					CleanPts.Pop();

				if (CleanPts.Num() >= 3)
				{
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, CleanPts);
					BridgeCount++;
				}
			}
		}
	});
	Ctx.Commit();
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();

	// 删除内部面
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (InnerPrims.Contains(VCI.SourceElem))
			RemovePrim(VCI, VCI.SourceElem);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	InNode.Log += FString::Printf(TEXT("Created %d bridge faces from %d inner prims\n"), BridgeCount, InnerPrims.Num());

	return true;
}
