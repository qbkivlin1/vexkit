#include "VexKitNode/VexKitNodeGraphColor.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeGraphColor::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeGraphColorParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// 构建邻接图：prim -> 相邻prims
	TMap<int64, TSet<int64>> Adjacency;
	TMap<int64, TSet<int64>> PointToPrims;
	FVexKit_SpinLock Lock;

	// 收集点到prim的映射
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
		UE::TScopeLock ScopeLock(Lock);
		for (int64 Pt : Pts) PointToPrims.FindOrAdd(Pt).Add(VCI.SourceElem);
		Adjacency.FindOrAdd(VCI.SourceElem);
	});
	Ctx.Reset();

	// 构建邻接关系
	for (auto& Pair : PointToPrims)
	{
		TArray<int64> Prims = Pair.Value.Array();
		for (int32 I = 0; I < Prims.Num(); I++)
			for (int32 J = I + 1; J < Prims.Num(); J++)
			{
				Adjacency[Prims[I]].Add(Prims[J]);
				Adjacency[Prims[J]].Add(Prims[I]);
			}
	}

	// 贪心图着色
	TMap<int64, int64> Colors;
	TArray<int64> PrimOrder;
	for (auto& Pair : Adjacency) PrimOrder.Add(Pair.Key);
	
	FRandomStream Rand(Param.Seed);
	for (int32 I = PrimOrder.Num() - 1; I > 0; I--)
	{
		int32 J = Rand.RandRange(0, I);
		Swap(PrimOrder[I], PrimOrder[J]);
	}

	for (int64 PrimId : PrimOrder)
	{
		TSet<int64> UsedColors;
		for (int64 Neighbor : Adjacency[PrimId])
			if (int64* C = Colors.Find(Neighbor)) UsedColors.Add(*C);
		
		int64 Color = 0;
		while (UsedColors.Contains(Color)) Color++;
		Colors.Add(PrimId, Color);
	}

	// 写入属性
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		int64 Color = Colors.FindRef(VCI.SourceElem);
		SetPrimAttrib(VCI, Param.AttributeName, VCI.SourceElem, Color);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
