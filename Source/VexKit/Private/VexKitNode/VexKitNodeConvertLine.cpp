#include "VexKitNode/VexKitNodeConvertLine.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeConvertLine::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeConvertLineParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	// 收集要转换的prims的边
	TArray<TPair<int64, int64>> Edges; // (Pt0, Pt1)
	TSet<int64> PrimsToRemove;
	FVexKit_SpinLock Lock;

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
		EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem);
		bool bClosed = (Type == EVexKit_PrimitiveType::POLYGON);
		
		UE::TScopeLock ScopeLock(Lock);
		for (int32 I = 0; I < Pts.Num() - 1; I++)
			Edges.Add({Pts[I], Pts[I + 1]});
		if (bClosed && Pts.Num() > 2)
			Edges.Add({Pts.Last(), Pts[0]});
		if (!Param.bKeepOriginal)
			PrimsToRemove.Add(VCI.SourceElem);
	});
	Ctx.Reset();

	// 删除原始prims
	if (!Param.bKeepOriginal && PrimsToRemove.Num() > 0)
	{
		Ctx.GroupPatternDatas.Empty();
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
			if (PrimsToRemove.Contains(VCI.SourceElem)) RemovePrim(VCI, VCI.SourceElem, false);
		});
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}

	// 创建线段
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		for (const auto& Edge : Edges)
			AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, {Edge.Key, Edge.Value});
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
