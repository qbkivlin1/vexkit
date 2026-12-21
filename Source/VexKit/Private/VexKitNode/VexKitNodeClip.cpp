#include "VexKitNode/VexKitNodeClip.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeClip::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeClipParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	// 计算裁剪平面
	const FVector PlaneNormal = Param.Direction.GetSafeNormal();
	if (PlaneNormal.IsNearlyZero()) { InNode.Log += TEXT("Invalid direction\n"); return false; }
	const FVector PlaneOrigin = Param.Origin + PlaneNormal * Param.Distance;

	FVexKit_SpinLock Lock;
	TArray<FVexKit_Edge> ClippedEdges;
	TArray<int64> FilledPrims;
	TMap<FVexKit_Edge, int64> EdgeToNewPoint; // 边->交点映射

	// 第一遍：收集所有需要裁剪的边和交点
	struct FPrimClipData
	{
		int64 PrimId;
		TArray<int64> OriginalPoints;
		TArray<double> SignedDistances;
		bool bAllAbove = true;
		bool bAllBelow = true;
		bool bNeedsClip = false;
	};
	TArray<FPrimClipData> PrimClipDatas;

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		const int64 NumPrims = GetNumPrim(VCI);
		PrimClipDatas.SetNum(NumPrims);

		for (int64 PrimId = 0; PrimId < NumPrims; PrimId++)
		{
			FPrimClipData& Data = PrimClipDatas[PrimId];
			Data.PrimId = PrimId;
			Data.OriginalPoints = GetPrimPoints(VCI, PrimId);

			for (int64 PtId : Data.OriginalPoints)
			{
				FVector Pos = GetP(VCI, PtId);
				double Dist = FVector::DotProduct(Pos - PlaneOrigin, PlaneNormal);
				
				// 吸附到平面
				if (FMath::Abs(Dist) <= Param.SnapTolerance) Dist = 0.0;
				
				Data.SignedDistances.Add(Dist);
				if (Dist > 0) Data.bAllBelow = false;
				else if (Dist < 0) Data.bAllAbove = false;
			}

			Data.bNeedsClip = !Data.bAllAbove && !Data.bAllBelow;
		}
	});
	Ctx.Reset();

	// 第二遍：为跨越平面的边创建交点
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (const FPrimClipData& Data : PrimClipDatas)
		{
			if (!Data.bNeedsClip) continue;

			const int32 NumPts = Data.OriginalPoints.Num();
			for (int32 I = 0; I < NumPts; I++)
			{
				const int32 NextI = (I + 1) % NumPts;
				const double D1 = Data.SignedDistances[I];
				const double D2 = Data.SignedDistances[NextI];

				// 检查边是否跨越平面
				if ((D1 > 0 && D2 < 0) || (D1 < 0 && D2 > 0))
				{
					int64 Pt1 = Data.OriginalPoints[I];
					int64 Pt2 = Data.OriginalPoints[NextI];
					FVexKit_Edge Edge(FMath::Min(Pt1, Pt2), FMath::Max(Pt1, Pt2));

					UE::TScopeLock ScopeLock(Lock);
					if (!EdgeToNewPoint.Contains(Edge))
					{
						// 计算交点
						FVector P1 = GetP(VCI, Pt1);
						FVector P2 = GetP(VCI, Pt2);
						double T = D1 / (D1 - D2);
						FVector IntersectPos = FMath::Lerp(P1, P2, T);

						int64 NewPtId = AddPoint(VCI, IntersectPos);
						EdgeToNewPoint.Add(Edge, NewPtId);
						ClippedEdges.Add(Edge);
					}
				}
			}
		}
	});
	Ctx.Commit();
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();

	// 第三遍：裁剪多边形
	TSet<int64> PrimsToRemove;

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (const FPrimClipData& Data : PrimClipDatas)
		{
			const bool bKeepAbove = (Param.Keep == EVexKitClipKeep::Above || Param.Keep == EVexKitClipKeep::All);
			const bool bKeepBelow = (Param.Keep == EVexKitClipKeep::Below || Param.Keep == EVexKitClipKeep::All);

			// 完全在一侧
			if (Data.bAllAbove)
			{
				if (!bKeepAbove) PrimsToRemove.Add(Data.PrimId);
				continue;
			}
			if (Data.bAllBelow)
			{
				if (!bKeepBelow) PrimsToRemove.Add(Data.PrimId);
				continue;
			}

			// 需要裁剪
			TArray<int64> AbovePoints, BelowPoints;
			const int32 NumPts = Data.OriginalPoints.Num();

			for (int32 I = 0; I < NumPts; I++)
			{
				const int32 NextI = (I + 1) % NumPts;
				const int64 CurrPt = Data.OriginalPoints[I];
				const int64 NextPt = Data.OriginalPoints[NextI];
				const double D1 = Data.SignedDistances[I];
				const double D2 = Data.SignedDistances[NextI];

				// 当前点
				if (D1 >= 0) AbovePoints.Add(CurrPt);
				if (D1 <= 0) BelowPoints.Add(CurrPt);

				// 检查边是否跨越平面
				if ((D1 > 0 && D2 < 0) || (D1 < 0 && D2 > 0))
				{
					FVexKit_Edge Edge(FMath::Min(CurrPt, NextPt), FMath::Max(CurrPt, NextPt));
					if (int64* NewPtPtr = EdgeToNewPoint.Find(Edge))
					{
						AbovePoints.Add(*NewPtPtr);
						BelowPoints.Add(*NewPtPtr);
					}
				}
			}

			// 删除原Prim，创建新的裁剪后Prim
			PrimsToRemove.Add(Data.PrimId);

			auto CreateClippedPrim = [&](const TArray<int64>& Points)
			{
				if (Points.Num() >= 3)
				{
					// 去除连续重复点
					TArray<int64> CleanPoints;
					for (int32 I = 0; I < Points.Num(); I++)
					{
						if (CleanPoints.Num() == 0 || CleanPoints.Last() != Points[I])
							CleanPoints.Add(Points[I]);
					}
					if (CleanPoints.Num() >= 3 && CleanPoints[0] == CleanPoints.Last())
						CleanPoints.Pop();
					if (CleanPoints.Num() >= 3)
						AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, CleanPoints);
				}
			};

			if (bKeepAbove && AbovePoints.Num() >= 3) CreateClippedPrim(AbovePoints);
			if (bKeepBelow && BelowPoints.Num() >= 3) CreateClippedPrim(BelowPoints);
		}
	});
	Ctx.Commit();
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();

	// 删除原Prim
	if (PrimsToRemove.Num() > 0)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
		{
			if (PrimsToRemove.Contains(VCI.SourceElem))
				RemovePrim(VCI, VCI.SourceElem);
		});
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}

	// 填充截面
	if (Param.bFillClipPlane && ClippedEdges.Num() > 0)
	{
		// 收集裁剪边上的新点
		TArray<int64> ClipPlanePoints;
		for (const auto& Pair : EdgeToNewPoint)
			ClipPlanePoints.AddUnique(Pair.Value);

		if (ClipPlanePoints.Num() >= 3)
		{
			// 构建裁剪边界的边列表
			TArray<TPair<int64, int64>> BoundaryEdges;
			
			Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
			{
				const int64 NumPrims = GetNumPrim(VCI);
				for (int64 PrimId = 0; PrimId < NumPrims; PrimId++)
				{
					TArray<int64> PrimPts = GetPrimPoints(VCI, PrimId);
					for (int32 I = 0; I < PrimPts.Num(); I++)
					{
						int64 Pt1 = PrimPts[I];
						int64 Pt2 = PrimPts[(I + 1) % PrimPts.Num()];
						
						// 只收集裁剪点之间的边
						if (ClipPlanePoints.Contains(Pt1) && ClipPlanePoints.Contains(Pt2))
							BoundaryEdges.Add(TPair<int64, int64>(Pt1, Pt2));
					}
				}
			});
			Ctx.Reset();

			// 找到边界环
			TArray<TArray<int64>> BoundaryLoops;
			VexKit_Geometry::FindBoundaryLoops(BoundaryEdges, BoundaryLoops);

			// 为每个环创建填充面
			Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
			{
				for (const TArray<int64>& Loop : BoundaryLoops)
				{
					if (Loop.Num() >= 3)
					{
						// 检查法线方向，确保与裁剪平面法线一致
						TArray<FVector> Positions;
						for (int64 PtId : Loop)
							Positions.Add(GetP(VCI, PtId));
						
						FVector LoopNormal = VexKit_Math::GetPrimNormal(Positions);
						TArray<int64> FillPoints = Loop;
						
						if (FVector::DotProduct(LoopNormal, PlaneNormal) < 0)
							Algo::Reverse(FillPoints);
						
						int64 NewPrimId = AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, FillPoints);
						FilledPrims.Add(NewPrimId);
					}
				}
			});
			Ctx.Commit();
		}
	}

	// 创建组
	if (!Param.ClippedEdgesGroup.IsEmpty() && ClippedEdges.Num() > 0)
	{
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			for (const FVexKit_Edge& Edge : ClippedEdges)
			{
				if (int64* NewPtPtr = EdgeToNewPoint.Find(Edge))
					SetGroup(VCI, EVexKit_AttribOwner::POINT, Param.ClippedEdgesGroup, *NewPtPtr, true);
			}
		});
		Ctx.Commit();
	}

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	InNode.Log += FString::Printf(TEXT("Clipped %d edges, created %d fill polygons\n"), ClippedEdges.Num(), FilledPrims.Num());

	return true;
}
