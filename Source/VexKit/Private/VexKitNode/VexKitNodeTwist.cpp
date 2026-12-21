#include "VexKitNode/VexKitNodeTwist.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeTwist::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeTwistParameter>();

	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if (!ParseGroup(Param.Group, GroupPatternDatas, InNode.Log)) return false;

	InNode.GeoInput.CopyInputsToOutputs();
	FVexKit_VexContext Ctx;
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = GroupPatternDatas;

	auto GetAxisVector = [](EVexKitTwistAxis A) -> FVector {
		switch (A) { case EVexKitTwistAxis::X: return FVector::ForwardVector; case EVexKitTwistAxis::Y: return FVector::RightVector; default: return FVector::UpVector; }
	};
	FVector PrimaryAxisVec = GetAxisVector(Param.PrimaryAxis);

	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		FVector Pos = GetP(VCI, VCI.SourceElem);
		FVector Rel = Pos - Param.Pivot;
		double Coord = FVector::DotProduct(Rel, PrimaryAxisVec);
		double Factor = Coord * Param.Strength;
		if (FMath::Abs(Param.Rolloff) > KINDA_SMALL_NUMBER) Factor *= FMath::Exp(-FMath::Abs(Coord) * Param.Rolloff);
		
		if (Param.Operation == EVexKitTwistOperation::TWIST)
		{
			FQuat Rot(PrimaryAxisVec, FMath::DegreesToRadians(Factor * 360.0));
			SetP(VCI, VCI.SourceElem, Rot.RotateVector(Rel) + Param.Pivot);
		}
		else if (Param.Operation == EVexKitTwistOperation::TAPER || Param.Operation == EVexKitTwistOperation::LINEAR_TAPER)
		{
			double Scale = 1.0 + Factor;
			FVector Result = Rel;
			Result -= PrimaryAxisVec * Coord;
			Result *= Scale;
			Result += PrimaryAxisVec * Coord;
			SetP(VCI, VCI.SourceElem, Result + Param.Pivot);
		}
		else SetP(VCI, VCI.SourceElem, Pos);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}