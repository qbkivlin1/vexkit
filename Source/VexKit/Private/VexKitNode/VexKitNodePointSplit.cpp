#include "VexKitNode/VexKitNodePointSplit.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodePointSplit::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodePointSplitParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	// 收集要分割的点
	TSet<int64> SplitPoints;
	FVexKit_SpinLock Lock;

	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
		UE::TScopeLock ScopeLock(Lock);
		SplitPoints.Add(VCI.SourceElem);
	});
	Ctx.Reset();

	if (SplitPoints.Num() == 0) { InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs; return true; }

	// 收集所有polyline prims
	TArray<TPair<int64, TArray<int64>>> PrimsToSplit;
	Ctx.GroupPatternDatas.Empty();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		int64 NumPrims = GetNumPrim(VCI);
		for (int64 PrimId = 0; PrimId < NumPrims; PrimId++)
		{
			EVexKit_PrimitiveType Type = GetPrimType(VCI, PrimId);
			if (Type != EVexKit_PrimitiveType::POLYLINE) continue;
			TArray<int64> Pts = GetPrimPoints(VCI, PrimId);
			// 检查是否有分割点（不包括首尾）
			bool bHasSplit = false;
			for (int32 I = 1; I < Pts.Num() - 1; I++)
				if (SplitPoints.Contains(Pts[I])) { bHasSplit = true; break; }
			if (bHasSplit) PrimsToSplit.Add({PrimId, Pts});
		}
	});
	Ctx.Reset();

	// 分割prims
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		for (auto& Pair : PrimsToSplit)
		{
			int64 OldPrimId = Pair.Key;
			const TArray<int64>& Pts = Pair.Value;
			
			TArray<TArray<int64>> Segments;
			TArray<int64> Current;
			for (int32 I = 0; I < Pts.Num(); I++)
			{
				Current.Add(Pts[I]);
				if (I > 0 && I < Pts.Num() - 1 && SplitPoints.Contains(Pts[I]))
				{
					Segments.Add(Current);
					Current.Empty();
					Current.Add(Pts[I]); // 分割点属于两段
				}
			}
			if (Current.Num() > 0) Segments.Add(Current);
			
			if (Segments.Num() <= 1) continue;
			
			// 删除原prim，创建新的
			RemovePrim(VCI, OldPrimId, false);
			for (const auto& Seg : Segments)
				if (Seg.Num() >= 2) AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, Seg);
		}
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
