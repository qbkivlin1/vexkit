#include "VexKitNode/VexKitNodeSplitUnconnectedPoints.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeSplitUnconnectedPoints::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;

	if (InNode.GeoInput.Inputs.Num() == 0) { InNode.GeoInput.Outputs = {FVexKit_Geo(), FVexKit_Geo()}; return true; }

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// 收集所有被prim引用的点
	TSet<int64> ConnectedPoints;
	FVexKit_SpinLock Lock;

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
		UE::TScopeLock ScopeLock(Lock);
		for (int64 Pt : Pts) ConnectedPoints.Add(Pt);
	});
	Ctx.Reset();

	// 收集未连接的点
	TSet<int64> UnconnectedPoints;
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
		if (!ConnectedPoints.Contains(VCI.SourceElem))
		{
			UE::TScopeLock ScopeLock(Lock);
			UnconnectedPoints.Add(VCI.SourceElem);
		}
	});
	Ctx.Reset();

	// 输出0：连接的几何体（删除未连接点）
	FVexKit_Geo GeoConnected = InNode.GeoInput.Inputs[0];
	// 输出1：未连接的点
	FVexKit_Geo GeoUnconnected;

	Ctx.GeoInput.Outputs[0] = GeoConnected;
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
		if (UnconnectedPoints.Contains(VCI.SourceElem)) RemovePoint(VCI, VCI.SourceElem, false);
	});
	Ctx.Commit();
	GeoConnected = Ctx.GeoInput.Outputs[0];

	// 创建未连接点的geo
	Ctx.GeoInput.Inputs[0] = InNode.GeoInput.Inputs[0];
	Ctx.GeoInput.CopyInputsToOutputs();
	// 删除所有prims和连接的点
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		RemovePrim(VCI, VCI.SourceElem, false);
	});
	Ctx.Commit();
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
		if (ConnectedPoints.Contains(VCI.SourceElem)) RemovePoint(VCI, VCI.SourceElem, false);
	});
	Ctx.Commit();
	GeoUnconnected = Ctx.GeoInput.Outputs[0];

	InNode.GeoInput.Outputs.SetNum(2);
	InNode.GeoInput.Outputs[0] = GeoConnected;
	InNode.GeoInput.Outputs[1] = GeoUnconnected;
	InNode.FetchLog(Ctx);
	return true;
}
