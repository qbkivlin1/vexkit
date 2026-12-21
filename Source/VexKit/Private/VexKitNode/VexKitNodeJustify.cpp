#include "VexKitNode/VexKitNodeJustify.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeJustify::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeJustifyParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	FVector Min = FVector(TNumericLimits<double>::Max());
	FVector Max = FVector(TNumericLimits<double>::Lowest());
	FVexKit_SpinLock Lock;

	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
		FVector P = GetP(VCI, VCI.SourceElem);
		UE::TScopeLock ScopeLock(Lock);
		Min = Min.ComponentMin(P);
		Max = Max.ComponentMax(P);
	});
	Ctx.Reset();

	if (Min.X > Max.X) { InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs; return true; }

	auto GetOffset = [&](EVexKit_JustifyMode Mode, double MinV, double MaxV, double Target) -> double {
		switch (Mode) {
		case EVexKit_JustifyMode::Min: return Target - MinV;
		case EVexKit_JustifyMode::Center: return Target - (MinV + MaxV) * 0.5;
		case EVexKit_JustifyMode::Max: return Target - MaxV;
		case EVexKit_JustifyMode::Origin: return 0.0;
		default: return 0.0;
		}
	};

	FVector Offset(
		GetOffset(Param.ModeX, Min.X, Max.X, Param.TargetPosition.X),
		GetOffset(Param.ModeY, Min.Y, Max.Y, Param.TargetPosition.Y),
		GetOffset(Param.ModeZ, Min.Z, Max.Z, Param.TargetPosition.Z)
	);

	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
		SetP(VCI, VCI.SourceElem, GetP(VCI, VCI.SourceElem) + Offset);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
