#include "VexKitNode/VexKitNodeUniquePoints.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeUniquePoints::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeUniquePointsParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	// 收集点到面的映射：点 -> [(PrimId, VtxIdx)]
	TMap<int64, TArray<TPair<int64, int32>>> PointToPrimVtx;
	TSet<int64> AffectedPrims;
	FVexKit_SpinLock Lock;

	// 如果有组，先收集受影响的prims
	if (!Param.Group.IsEmpty())
	{
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
			UE::TScopeLock ScopeLock(Lock);
			AffectedPrims.Add(VCI.SourceElem);
		});
		Ctx.Reset();
	}

	Ctx.GroupPatternDatas.Empty();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		const int64 NumPrims = GetNumPrim(VCI);
		for (int64 PrimId = 0; PrimId < NumPrims; PrimId++)
		{
			if (!Param.Group.IsEmpty() && !AffectedPrims.Contains(PrimId)) continue;
			TArray<int64> Pts = GetPrimPoints(VCI, PrimId);
			for (int32 I = 0; I < Pts.Num(); I++)
				PointToPrimVtx.FindOrAdd(Pts[I]).Add(TPair<int64, int32>(PrimId, I));
		}
	});
	Ctx.Reset();

	// 为共享点创建副本
	TMap<int64, TMap<int64, int64>> PrimPointRemap; // PrimId -> (OldPt -> NewPt)

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		for (auto& Pair : PointToPrimVtx)
		{
			if (Pair.Value.Num() <= 1) continue;
			int64 OrigPt = Pair.Key;
			FVector Pos = GetP(VCI, OrigPt);
			// 第一个面保留原点，其他面创建新点
			for (int32 I = 1; I < Pair.Value.Num(); I++)
			{
				int64 PrimId = Pair.Value[I].Key;
				int64 NewPt = AddPoint(VCI, Pos);
				PrimPointRemap.FindOrAdd(PrimId).Add(OrigPt, NewPt);
			}
		}
	});
	Ctx.Commit();
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();

	// 更新Prim引用
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		auto* Remap = PrimPointRemap.Find(VCI.SourceElem);
		if (!Remap) return;
		TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
		bool bChanged = false;
		for (int32 I = 0; I < Pts.Num(); I++)
		{
			if (int64* NewPt = Remap->Find(Pts[I])) { Pts[I] = *NewPt; bChanged = true; }
		}
		if (bChanged) SetPrimPoints(VCI, VCI.SourceElem, Pts);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
