#include "VexKitNode/VexKitNodeEdgeCusp.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeEdgeCusp::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeEdgeCuspParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// Pass 1: 收集需要cusp的点和点到prim的映射
	TSet<int64> PointsToCusp;
	TMap<int64, TArray<int64>> PointToPrims;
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
			if (!Param.EdgeGroup.IsEmpty() && GetEdgeGroup(VCI, Param.EdgeGroup, FVexKit_Edge(Pt0, Pt1)) <= 0) continue;

			if (Param.bCuspEdgePointsOnly)
			{
				UE::TScopeLock ScopeLock(Lock);
				PointsToCusp.Add(Pt0);
				PointsToCusp.Add(Pt1);
			}
		}

		for (int64 Pt : Pts)
		{
			UE::TScopeLock ScopeLock(Lock);
			PointToPrims.FindOrAdd(Pt).AddUnique(PrimIdx);
		}
	});
	Ctx.Commit();

	// 如果没有边组且不只处理边端点，则cusp所有共享点
	if (Param.EdgeGroup.IsEmpty() && !Param.bCuspEdgePointsOnly)
	{
		for (auto& Pair : PointToPrims)
			if (Pair.Value.Num() > 1) PointsToCusp.Add(Pair.Key);
	}

	// 只处理被多个prim共享的点
	TSet<int64> SharedPts;
	for (int64 Pt : PointsToCusp)
		if (TArray<int64>* Prims = PointToPrims.Find(Pt))
			if (Prims->Num() > 1) SharedPts.Add(Pt);

	if (SharedPts.Num() == 0)
	{
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}

	// Pass 2: 为每个prim创建独立的点副本
	TMap<TPair<int64, int64>, int64> PointPrimToNewPt;

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		for (int64 Pt : SharedPts)
		{
			TArray<int64>* Prims = PointToPrims.Find(Pt);
			if (!Prims || Prims->Num() <= 1) continue;

			FVector OrigPos = GetP(VCI, Pt);
			PointPrimToNewPt.Add(TPair<int64, int64>(Pt, (*Prims)[0]), Pt); // 第一个prim保留原点

			for (int32 I = 1; I < Prims->Num(); I++)
			{
				int64 PrimIdx = (*Prims)[I];
				FVector NewPos = OrigPos;

				if (Param.SeparationDistance > 0.0)
				{
					TArray<int64> PrimPts = GetPrimPoints(VCI, PrimIdx);
					FVector N = VexKit_Math::GetPrimNormal(GetP_Batch(VCI, PrimPts));
					NewPos += N * Param.SeparationDistance;
				}

				PointPrimToNewPt.Add(TPair<int64, int64>(Pt, PrimIdx), AddPoint(VCI, NewPos));
			}
		}
	});
	Ctx.Commit();

	// Pass 3: 更新prim的点引用
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIdx = VCI.SourceElem;
		TArray<int64> Pts = GetPrimPoints(VCI, PrimIdx);
		TArray<int64> NewPts;
		bool bChanged = false;

		for (int64 Pt : Pts)
		{
			if (int64* NewPt = PointPrimToNewPt.Find(TPair<int64, int64>(Pt, PrimIdx)))
			{
				NewPts.Add(*NewPt);
				if (*NewPt != Pt) bChanged = true;
			}
			else NewPts.Add(Pt);
		}

		if (bChanged) SetPrimPoints(VCI, PrimIdx, NewPts);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
