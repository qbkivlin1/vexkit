#include "VexKitNode/VexKitNodeAttribAdjustVector.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitNoise.h"

bool UVexKitNodeAttribAdjustVector::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribAdjustVectorParameter>();

	if (Param.AttributeName.IsEmpty()) { InNode.Log += TEXT("Attribute name cannot be empty"); return false; }

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	EVexKit_AttribOwner Owner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	auto ComputeRange = [&](FRandomStream& Rand) -> FVector
	{
		switch (Param.RangeType)
		{
		case EVexKit_VectorRangeType::Positive:
			return FVector(Rand.GetFraction(), Rand.GetFraction(), Rand.GetFraction()) * Param.Amplitude;
		case EVexKit_VectorRangeType::ZeroCentered:
			return FVector(Rand.GetFraction() - 0.5, Rand.GetFraction() - 0.5, Rand.GetFraction() - 0.5) * Param.Amplitude;
		case EVexKit_VectorRangeType::MinMax:
		default:
			return FVector(
				FMath::Lerp(Param.RangeMin.X, Param.RangeMax.X, Rand.GetFraction()),
				FMath::Lerp(Param.RangeMin.Y, Param.RangeMax.Y, Rand.GetFraction()),
				FMath::Lerp(Param.RangeMin.Z, Param.RangeMax.Z, Rand.GetFraction()));
		}
	};

	Ctx.Wrangle(Owner, [&](FVexKit_VexContextInstance& VCI)
	{
		FVector OldVal = GetAttrib<FVector>(VCI, Owner, Param.AttributeName, VCI.SourceElem);

		// Pre-Process
		if (Param.bEnablePreProcess)
		{
			if (Param.bReverseDirection) OldVal = -OldVal;
			if (Param.bMakeUnitLengthPre && !OldVal.IsNearlyZero()) OldVal = OldVal.GetSafeNormal();
			OldVal *= Param.LengthScalePre;
		}

		FVector AdjustVal = FVector::ZeroVector;
		if (Param.bAdjustValue)
		{
			switch (Param.PatternType)
			{
			case EVexKit_AttribAdjustPatternType::CONSTANT: AdjustVal = Param.ConstantValue; break;
			case EVexKit_AttribAdjustPatternType::RANDOM:
			{
				int64 SeedBase = Param.RandomizeBy == EVexKit_RandomizeBy::ElementNumber ? VCI.SourceElem : GetAttrib<int64>(VCI, Owner, Param.RandomAttribute, VCI.SourceElem);
				FRandomStream Rand(Param.Seed + SeedBase);
				AdjustVal = ComputeRange(Rand);
				break;
			}
			case EVexKit_AttribAdjustPatternType::NOISE:
			{
				FVector Pos = Param.LocationAttribute == TEXT("P") ? GetP(VCI, VCI.SourceElem) : GetAttrib<FVector>(VCI, Owner, Param.LocationAttribute, VCI.SourceElem);
				Pos = (Pos + Param.NoiseOffset) / FMath::Max(Param.ElementSize, 0.0001);
				AdjustVal = FVector(
					VexKit_Utils::VexKit_Noise::QuickNoise3D(Pos.X, Pos.Y, Pos.Z),
					VexKit_Utils::VexKit_Noise::QuickNoise3D(Pos.X + 1000.0, Pos.Y, Pos.Z),
					VexKit_Utils::VexKit_Noise::QuickNoise3D(Pos.X, Pos.Y + 1000.0, Pos.Z)) * Param.Amplitude;
				break;
			}
			case EVexKit_AttribAdjustPatternType::ATTRIBUTE:
				AdjustVal = GetAttrib<FVector>(VCI, Owner, Param.AdjustmentAttribute, VCI.SourceElem);
				break;
			}
		}

		FVector NewVal = OldVal;
		if (Param.AdjustFor == EVexKit_VectorAdjustFor::LengthOnly)
		{
			double OldLen = OldVal.Size();
			double AdjLen = AdjustVal.Size();
			double NewLen = OldLen;
			switch (Param.Operation)
			{
			case EVexKit_GeoMode::SET: NewLen = AdjLen; break;
			case EVexKit_GeoMode::ADD: NewLen = OldLen + AdjLen; break;
			case EVexKit_GeoMode::SUBTRACT: NewLen = OldLen - AdjLen; break;
			case EVexKit_GeoMode::MULTIPLY: NewLen = OldLen * AdjLen; break;
			case EVexKit_GeoMode::MIN: NewLen = FMath::Min(OldLen, AdjLen); break;
			case EVexKit_GeoMode::MAX: NewLen = FMath::Max(OldLen, AdjLen); break;
			default: break;
			}
			NewVal = OldVal.IsNearlyZero() ? FVector::ZeroVector : OldVal.GetSafeNormal() * NewLen;
		}
		else
		{
			switch (Param.Operation)
			{
			case EVexKit_GeoMode::SET: NewVal = AdjustVal; break;
			case EVexKit_GeoMode::ADD: NewVal = OldVal + AdjustVal; break;
			case EVexKit_GeoMode::SUBTRACT: NewVal = OldVal - AdjustVal; break;
			case EVexKit_GeoMode::MULTIPLY: NewVal = OldVal * AdjustVal; break;
			case EVexKit_GeoMode::MIN: NewVal = FVector(FMath::Min(OldVal.X, AdjustVal.X), FMath::Min(OldVal.Y, AdjustVal.Y), FMath::Min(OldVal.Z, AdjustVal.Z)); break;
			case EVexKit_GeoMode::MAX: NewVal = FVector(FMath::Max(OldVal.X, AdjustVal.X), FMath::Max(OldVal.Y, AdjustVal.Y), FMath::Max(OldVal.Z, AdjustVal.Z)); break;
			default: break;
			}
		}

		// Post-Process
		if (Param.bEnablePostProcess)
		{
			NewVal = FMath::Lerp(OldVal, NewVal, Param.Blend);
			NewVal *= Param.LengthScalePost;
			double Len = NewVal.Size();
			if (Param.bClampMinLength && Len < Param.MinLength && !NewVal.IsNearlyZero()) NewVal = NewVal.GetSafeNormal() * Param.MinLength;
			if (Param.bClampMaxLength && Len > Param.MaxLength && !NewVal.IsNearlyZero()) NewVal = NewVal.GetSafeNormal() * Param.MaxLength;
			if (Param.bMakeUnitLengthPost && !NewVal.IsNearlyZero()) NewVal = NewVal.GetSafeNormal();
		}

		SetAttrib<FVector>(VCI, Owner, Param.AttributeName, VCI.SourceElem, NewVal);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
