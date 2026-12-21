#include "VexKitNode/VexKitNodeEdgeFracture.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeEdgeFracture::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeEdgeFractureParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// Pass 1: 收集边到面的映射
	TMap<FVexKit_Edge, TArray<int64>> EdgeToPrims;
	TSet<FVexKit_Edge> EdgesToFracture;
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
			FVexKit_Edge Edge(Pts[I], Pts[(I + 1) % Pts.Num()]);
			UE::TScopeLock ScopeLock(Lock);
			EdgeToPrims.FindOrAdd(Edge).AddUnique(PrimIdx);
		}
	});
	Ctx.Commit();

	// 筛选需要断裂的边
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		for (auto& Pair : EdgeToPrims)
		{
			if (Pair.Value.Num() < 2) continue;
			if (Param.bInternalEdgesOnly && Pair.Value.Num() != 2) continue;
			if (!Param.EdgeGroup.IsEmpty() && GetEdgeGroup(VCI, Param.EdgeGroup, Pair.Key) <= 0) continue;
			EdgesToFracture.Add(Pair.Key);
		}
	});
	Ctx.Commit();

	if (EdgesToFracture.Num() == 0)
	{
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}

	// 收集断裂边上的点
	TSet<int64> FracturePts;
	for (const FVexKit_Edge& E : EdgesToFracture) { FracturePts.Add(E.PtNum0); FracturePts.Add(E.PtNum1); }

	// Union-Find分组面
	TMap<int64, int64> PrimToGroup;
	int64 NextGroupId = 0;

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		UE::TScopeLock ScopeLock(Lock);
		PrimToGroup.Add(VCI.SourceElem, NextGroupId++);
	});
	Ctx.Commit();

	// 合并通过非断裂边连接的面
	for (auto& Pair : EdgeToPrims)
	{
		if (EdgesToFracture.Contains(Pair.Key) || Pair.Value.Num() < 2) continue;

		int64 TargetGroup = PrimToGroup[Pair.Value[0]];
		for (int32 I = 1; I < Pair.Value.Num(); I++)
		{
			int64 CurGroup = PrimToGroup[Pair.Value[I]];
			if (CurGroup != TargetGroup)
			{
				for (auto& P : PrimToGroup)
					if (P.Value == CurGroup) P.Value = TargetGroup;
			}
		}
	}

	// Pass 2: 为每个组创建独立的点
	TMap<TPair<int64, int64>, int64> PointPrimToNewPt;

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		for (int64 Pt : FracturePts)
		{
			FVector OrigPos = GetP(VCI, Pt);

			// 按组分类使用这个点的prim
			TMap<int64, TArray<int64>> GroupToPrims;
			for (auto& Pair : PrimToGroup)
			{
				TArray<int64> PrimPts = GetPrimPoints(VCI, Pair.Key);
				if (PrimPts.Contains(Pt)) GroupToPrims.FindOrAdd(Pair.Value).Add(Pair.Key);
			}

			if (GroupToPrims.Num() <= 1) continue;

			bool bFirst = true;
			for (auto& GP : GroupToPrims)
			{
				if (bFirst)
				{
					for (int64 PrimIdx : GP.Value) PointPrimToNewPt.Add(TPair<int64, int64>(Pt, PrimIdx), Pt);
					bFirst = false;
				}
				else
				{
					FVector NewPos = OrigPos;
					if (Param.SeparationDistance > 0.0 && GP.Value.Num() > 0)
					{
						FVector AvgN = FVector::ZeroVector;
						for (int64 PrimIdx : GP.Value)
							AvgN += VexKit_Math::GetPrimNormal(GetP_Batch(VCI, GetPrimPoints(VCI, PrimIdx)));
						AvgN.Normalize();
						NewPos += AvgN * Param.SeparationDistance;
					}

					int64 NewPt = AddPoint(VCI, NewPos);
					for (int64 PrimIdx : GP.Value) PointPrimToNewPt.Add(TPair<int64, int64>(Pt, PrimIdx), NewPt);
				}
			}
		}
	});
	Ctx.Commit();

	// Pass 3: 更新prim点引用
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
		if (Param.bCreatePieceAttribute) SetPrimAttrib(VCI, TEXT("piece"), PrimIdx, PrimToGroup[PrimIdx]);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
