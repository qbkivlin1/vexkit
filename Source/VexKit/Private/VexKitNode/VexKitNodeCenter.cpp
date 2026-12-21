#include "VexKitNode/VexKitNodeCenter.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeCenter::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeCenterParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	FVector Center = FVector::ZeroVector;
	FVector Min = FVector(TNumericLimits<double>::Max());
	FVector Max = FVector(TNumericLimits<double>::Lowest());
	int64 Count = 0;
	FVexKit_SpinLock Lock;

	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
		FVector P = GetP(VCI, VCI.SourceElem);
		UE::TScopeLock ScopeLock(Lock);
		Center += P;
		Min = Min.ComponentMin(P);
		Max = Max.ComponentMax(P);
		Count++;
	});
	Ctx.Reset();

	if (Count == 0) { InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs; return true; }

	FVector Offset;
	if (Param.Method == EVexKit_CenterMethod::BoundingBox)
		Offset = (Min + Max) * 0.5;
	else
		Offset = Center / static_cast<double>(Count);

	if (!Param.bCenterX) Offset.X = 0;
	if (!Param.bCenterY) Offset.Y = 0;
	if (!Param.bCenterZ) Offset.Z = 0;

	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
		SetP(VCI, VCI.SourceElem, GetP(VCI, VCI.SourceElem) - Offset);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
