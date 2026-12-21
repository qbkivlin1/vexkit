#include "VexKitNode/VexKitNodeDissolve.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeDissolve::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeDissolveParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// 获取要溶解的边
	TSet<FVexKit_Edge> EdgesToDissolve;
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		EdgesToDissolve = FilterEdges(VCI, Param.EdgeGroup, InNode.Log);
	});
	Ctx.Reset();
	
	if (Param.Operation == EVexKitDissolveOperation::DissolveNonSelected)
	{
		// 反转选择
		TSet<FVexKit_Edge> AllEdges;
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			AllEdges = CollectAllEdges(VCI);
		});
		Ctx.Reset();
		
		TSet<FVexKit_Edge> NonSelected = AllEdges.Difference(EdgesToDissolve);
		EdgesToDissolve = NonSelected;
	}

	if (EdgesToDissolve.Num() == 0)
	{
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}

	// 构建边到面的映射
	TMap<FVexKit_Edge, TArray<int64>> EdgeToPrims;
	TMap<int64, TArray<int64>> PrimToPoints;

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		const int64 NumPrims = GetNumPrim(VCI);
		for (int64 PrimId = 0; PrimId < NumPrims; PrimId++)
		{
			TArray<int64> PrimPts = GetPrimPoints(VCI, PrimId);
			PrimToPoints.Add(PrimId, PrimPts);
			
			for (int32 I = 0; I < PrimPts.Num(); I++)
			{
				int64 Pt1 = PrimPts[I];
				int64 Pt2 = PrimPts[(I + 1) % PrimPts.Num()];
				FVexKit_Edge Edge(FMath::Min(Pt1, Pt2), FMath::Max(Pt1, Pt2));
				EdgeToPrims.FindOrAdd(Edge).AddUnique(PrimId);
			}
		}
	});
	Ctx.Reset();

	// 合并共享溶解边的面
	TSet<int64> ProcessedPrims;
	TSet<int64> PrimsToRemove;
	TArray<TArray<int64>> NewPrimPoints;

	for (const FVexKit_Edge& Edge : EdgesToDissolve)
	{
		TArray<int64>* Prims = EdgeToPrims.Find(Edge);
		if (!Prims || Prims->Num() != 2) continue; // 只处理恰好2个面共享的边

		int64 Prim1 = (*Prims)[0];
		int64 Prim2 = (*Prims)[1];

		if (ProcessedPrims.Contains(Prim1) || ProcessedPrims.Contains(Prim2)) continue;

		TArray<int64>& Pts1 = PrimToPoints[Prim1];
		TArray<int64>& Pts2 = PrimToPoints[Prim2];

		// 找到边在两个面中的位置
		int32 EdgeIdx1 = INDEX_NONE, EdgeIdx2 = INDEX_NONE;
		for (int32 I = 0; I < Pts1.Num(); I++)
		{
			int64 A = Pts1[I], B = Pts1[(I + 1) % Pts1.Num()];
			if ((A == Edge.PtNum0 && B == Edge.PtNum1) || (A == Edge.PtNum1 && B == Edge.PtNum0))
			{
				EdgeIdx1 = I;
				break;
			}
		}
		for (int32 I = 0; I < Pts2.Num(); I++)
		{
			int64 A = Pts2[I], B = Pts2[(I + 1) % Pts2.Num()];
			if ((A == Edge.PtNum0 && B == Edge.PtNum1) || (A == Edge.PtNum1 && B == Edge.PtNum0))
			{
				EdgeIdx2 = I;
				break;
			}
		}

		if (EdgeIdx1 == INDEX_NONE || EdgeIdx2 == INDEX_NONE) continue;

		// 合并两个面的点列表
		TArray<int64> MergedPts;
		
		// 从Prim1的边之后开始，绕一圈到边之前
		for (int32 I = 1; I < Pts1.Num(); I++)
		{
			int32 Idx = (EdgeIdx1 + 1 + I) % Pts1.Num();
			if (Idx != EdgeIdx1 && Idx != (EdgeIdx1 + 1) % Pts1.Num())
				MergedPts.Add(Pts1[Idx]);
		}
		// 添加边的一个端点
		MergedPts.Add(Pts1[(EdgeIdx1 + 1) % Pts1.Num()]);
		
		// 从Prim2的边之后开始
		for (int32 I = 1; I < Pts2.Num(); I++)
		{
			int32 Idx = (EdgeIdx2 + 1 + I) % Pts2.Num();
			if (Idx != EdgeIdx2 && Idx != (EdgeIdx2 + 1) % Pts2.Num())
				MergedPts.Add(Pts2[Idx]);
		}
		MergedPts.Add(Pts2[(EdgeIdx2 + 1) % Pts2.Num()]);

		// 去除连续重复点
		TArray<int64> CleanPts;
		for (int64 Pt : MergedPts)
		{
			if (CleanPts.Num() == 0 || CleanPts.Last() != Pt)
				CleanPts.Add(Pt);
		}
		if (CleanPts.Num() > 1 && CleanPts[0] == CleanPts.Last())
			CleanPts.Pop();

		if (CleanPts.Num() >= 3)
		{
			NewPrimPoints.Add(CleanPts);
			PrimsToRemove.Add(Prim1);
			PrimsToRemove.Add(Prim2);
			ProcessedPrims.Add(Prim1);
			ProcessedPrims.Add(Prim2);
		}
	}

	// 创建新面并删除旧面
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (const TArray<int64>& Pts : NewPrimPoints)
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, Pts);
	});
	Ctx.Commit();
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (PrimsToRemove.Contains(VCI.SourceElem))
			RemovePrim(VCI, VCI.SourceElem);
	});
	Ctx.Commit();

	// 删除未使用的点
	if (Param.bRemoveUnusedPoints)
	{
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();

		TSet<int64> UsedPoints;
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			const int64 NumPrims = GetNumPrim(VCI);
			for (int64 PrimId = 0; PrimId < NumPrims; PrimId++)
			{
				for (int64 Pt : GetPrimPoints(VCI, PrimId))
					UsedPoints.Add(Pt);
			}
		});
		Ctx.Reset();

		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
		{
			if (!UsedPoints.Contains(VCI.SourceElem))
				RemovePoint(VCI, VCI.SourceElem, false);
		});
		Ctx.Commit();
	}

	// 移除共线点
	if (Param.bRemoveInlinePoints)
	{
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();

		const double CosThreshold = FMath::Cos(FMath::DegreesToRadians(Param.CollinearityTolerance));
		TSet<int64> InlinePoints;

		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			const int64 NumPrims = GetNumPrim(VCI);
			for (int64 PrimId = 0; PrimId < NumPrims; PrimId++)
			{
				TArray<int64> PrimPts = GetPrimPoints(VCI, PrimId);
				if (PrimPts.Num() < 3) continue;

				for (int32 I = 0; I < PrimPts.Num(); I++)
				{
					int32 PrevI = (I - 1 + PrimPts.Num()) % PrimPts.Num();
					int32 NextI = (I + 1) % PrimPts.Num();

					FVector Prev = GetP(VCI, PrimPts[PrevI]);
					FVector Curr = GetP(VCI, PrimPts[I]);
					FVector Next = GetP(VCI, PrimPts[NextI]);

					FVector Dir1 = (Curr - Prev).GetSafeNormal();
					FVector Dir2 = (Next - Curr).GetSafeNormal();

					if (FMath::Abs(FVector::DotProduct(Dir1, Dir2)) > CosThreshold)
						InlinePoints.Add(PrimPts[I]);
				}
			}
		});
		Ctx.Reset();

		if (InlinePoints.Num() > 0)
		{
			// 从面中移除共线点
			Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
			{
				TArray<int64> PrimPts = GetPrimPoints(VCI, VCI.SourceElem);
				TArray<int64> NewPts;
				for (int64 Pt : PrimPts)
				{
					if (!InlinePoints.Contains(Pt))
						NewPts.Add(Pt);
				}
				if (NewPts.Num() >= 3 && NewPts.Num() != PrimPts.Num())
					SetPrimPoints(VCI, VCI.SourceElem, NewPts);
			});
			Ctx.Commit();
		}
	}

	// 重新计算法线
	if (Param.bRecomputeNormals)
	{
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
		{
			TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
			SetPrimAttrib(VCI, TEXT("N"), VCI.SourceElem, VexKit_Math::GetPrimNormal(GetP_Batch(VCI, Pts)));
		});
		Ctx.Commit();
	}

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	InNode.Log += FString::Printf(TEXT("Dissolved %d edges, merged %d prims\n"), EdgesToDissolve.Num(), PrimsToRemove.Num());

	return true;
}
