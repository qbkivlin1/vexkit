#include "VexKitNode/VexKitNodeTaper.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeTaper::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeTaperParameter>();

	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if (!ParseGroup(Param.Group, GroupPatternDatas, InNode.Log)) return false;

	InNode.GeoInput.CopyInputsToOutputs();
	FVexKit_VexContext Ctx;
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = GroupPatternDatas;

	auto GetAxisVector = [](EVexKitTaperAxis A) -> FVector {
		switch (A) { case EVexKitTaperAxis::X: return FVector::ForwardVector; case EVexKitTaperAxis::Y: return FVector::RightVector; default: return FVector::UpVector; }
	};
	FVector AxisVec = GetAxisVector(Param.Axis);

	// 计算边界
	double MinCoord = TNumericLimits<double>::Max(), MaxCoord = TNumericLimits<double>::Lowest();
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		double Coord = FVector::DotProduct(GetP(VCI, VCI.SourceElem), AxisVec);
		MinCoord = FMath::Min(MinCoord, Coord);
		MaxCoord = FMath::Max(MaxCoord, Coord);
	});
	Ctx.Reset();

	double Range = MaxCoord - MinCoord;
	if (Range < KINDA_SMALL_NUMBER) { InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs; return true; }

	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		FVector Pos = GetP(VCI, VCI.SourceElem);
		double Coord = FVector::DotProduct(Pos, AxisVec);
		double T = Param.bNormalize ? (Coord - MinCoord) / Range : FMath::Clamp((Coord - Param.Start) / (Param.End - Param.Start), 0.0, 1.0);
		if (FMath::Abs(Param.Curvature) > KINDA_SMALL_NUMBER) T = FMath::Pow(T, 1.0 + Param.Curvature);
		double Scale = FMath::Lerp(Param.StartScale, Param.EndScale, T);
		FVector Along = AxisVec * Coord;
		FVector Perp = (Pos - Along) * Scale;
		SetP(VCI, VCI.SourceElem, Along + Perp);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
