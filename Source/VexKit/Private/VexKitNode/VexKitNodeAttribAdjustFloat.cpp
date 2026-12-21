#include "VexKitNode/VexKitNodeAttribAdjustFloat.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitNoise.h"

bool UVexKitNodeAttribAdjustFloat::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribAdjustFloatParameter>();

	if (Param.AttributeName.IsEmpty()) { InNode.Log += TEXT("Attribute name cannot be empty"); return false; }

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	EVexKit_AttribOwner Owner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	auto ComputeRange = [&](double T) -> double
	{
		switch (Param.RangeType)
		{
		case EVexKit_AdjustRangeType::MinMax: return FMath::Lerp(Param.RangeMin, Param.RangeMax, T);
		case EVexKit_AdjustRangeType::MinPlusRange: return Param.RangeMin + T * Param.RangeMax;
		case EVexKit_AdjustRangeType::MiddlePlusMinusRange: return Param.RangeMin + (T - 0.5) * 2.0 * Param.RangeMax;
		default: return T;
		}
	};

	Ctx.Wrangle(Owner, [&](FVexKit_VexContextInstance& VCI)
	{
		double OldVal = GetAttrib<double>(VCI, Owner, Param.AttributeName, VCI.SourceElem);
		double AdjustVal = 0.0;

		if (Param.bAdjustValue)
		{
			switch (Param.PatternType)
			{
			case EVexKit_AttribAdjustPatternType::CONSTANT: AdjustVal = Param.ConstantValue; break;
			case EVexKit_AttribAdjustPatternType::RANDOM:
			{
				int64 SeedBase = Param.RandomizeBy == EVexKit_RandomizeBy::ElementNumber ? VCI.SourceElem : GetAttrib<int64>(VCI, Owner, Param.RandomAttribute, VCI.SourceElem);
				FRandomStream Rand(Param.Seed + SeedBase);
				AdjustVal = ComputeRange(Rand.GetFraction());
				break;
			}
			case EVexKit_AttribAdjustPatternType::NOISE:
			{
				FVector Pos = Param.LocationAttribute == TEXT("P") ? GetP(VCI, VCI.SourceElem) : GetAttrib<FVector>(VCI, Owner, Param.LocationAttribute, VCI.SourceElem);
				Pos = (Pos + Param.NoiseOffset) / FMath::Max(Param.ElementSize, 0.0001);
				double N = VexKit_Utils::VexKit_Noise::QuickNoise3D(Pos.X, Pos.Y, Pos.Z) * Param.NoiseAmplitude;
				AdjustVal = ComputeRange((N + 1.0) * 0.5);
				break;
			}
			case EVexKit_AttribAdjustPatternType::ATTRIBUTE:
				AdjustVal = GetAttrib<double>(VCI, Owner, Param.AdjustmentAttribute, VCI.SourceElem) * Param.AdjustScale + Param.AdjustOffset;
				break;
			}

			if (Param.bEnableStepping && Param.StepSize > 0.0) AdjustVal = FMath::RoundToDouble(AdjustVal / Param.StepSize) * Param.StepSize;
		}

		double NewVal = AdjustVal;
		switch (Param.Operation)
		{
		case EVexKit_GeoMode::SET: NewVal = AdjustVal; break;
		case EVexKit_GeoMode::ADD: NewVal = OldVal + AdjustVal; break;
		case EVexKit_GeoMode::SUBTRACT: NewVal = OldVal - AdjustVal; break;
		case EVexKit_GeoMode::MULTIPLY: NewVal = OldVal * AdjustVal; break;
		case EVexKit_GeoMode::MIN: NewVal = FMath::Min(OldVal, AdjustVal); break;
		case EVexKit_GeoMode::MAX: NewVal = FMath::Max(OldVal, AdjustVal); break;
		default: break;
		}

		NewVal = FMath::Lerp(OldVal, NewVal, Param.Blend);

		if (Param.bEnablePostProcess)
		{
			if (Param.bClampMin) NewVal = FMath::Max(NewVal, Param.ClampMinValue);
			if (Param.bClampMax) NewVal = FMath::Min(NewVal, Param.ClampMaxValue);
		}

		SetAttrib<double>(VCI, Owner, Param.AttributeName, VCI.SourceElem, NewVal);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
