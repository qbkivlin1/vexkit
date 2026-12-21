#include "VexKitNode/VexKitNodeRewireVertices.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeRewireVertices::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeRewireVerticesParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	// 收集需要重连的点
	TMap<int64, int64> PointRemap; // OldPt -> NewPt
	FVexKit_SpinLock Lock;

	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
		int64 TargetPt = GetAttrib<int64>(VCI, EVexKit_AttribOwner::POINT, *Param.TargetPointAttribute, VCI.SourceElem);
		if (TargetPt >= 0 && TargetPt != VCI.SourceElem)
		{
			UE::TScopeLock ScopeLock(Lock);
			PointRemap.Add(VCI.SourceElem, TargetPt);
		}
	});
	Ctx.Reset();

	if (PointRemap.Num() == 0) { InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs; return true; }

	// 更新prim中的点引用
	Ctx.GroupPatternDatas.Empty();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
		bool bChanged = false;
		for (int32 I = 0; I < Pts.Num(); I++)
		{
			if (int64* NewPt = PointRemap.Find(Pts[I]))
			{
				Pts[I] = *NewPt;
				bChanged = true;
			}
		}
		if (bChanged) SetPrimPoints(VCI, VCI.SourceElem, Pts);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
