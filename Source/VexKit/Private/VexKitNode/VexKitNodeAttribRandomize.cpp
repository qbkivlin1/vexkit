#include "VexKitNode/VexKitNodeAttribRandomize.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeAttribRandomize::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribRandomizeParameter>();

	if (Param.AttributeName.IsEmpty()) { InNode.Log += TEXT("Attribute name cannot be empty\n"); return false; }

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	EVexKit_AttribOwner Owner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);

	Ctx.Wrangle(Owner, [&](FVexKit_VexContextInstance& VCI)
	{
		FRandomStream Rand(Param.Seed + VCI.SourceElem);
		if (Param.AttributeType == EVexKit_AttribValueType::FLOAT)
		{
			double V = (Param.Distribution == EVexKit_RandomDistribution::GAUSSIAN) ? GaussianRandom(Rand, Param.Mean, Param.StdDev) :
				(Param.Distribution == EVexKit_RandomDistribution::EXPONENTIAL) ? -FMath::Loge(1.0 - Rand.GetFraction()) * Param.Scale :
				FMath::Lerp(Param.MinValue.X, Param.MaxValue.X, Rand.GetFraction());
			SetAttrib<double>(VCI, Owner, Param.AttributeName, VCI.SourceElem, V, Param.Operation);
		}
		else if (Param.AttributeType == EVexKit_AttribValueType::INTEGER)
		{
			int64 V = (Param.Distribution == EVexKit_RandomDistribution::GAUSSIAN) ? FMath::RoundToInt64(GaussianRandom(Rand, Param.Mean, Param.StdDev)) :
				FMath::RoundToInt64(FMath::Lerp(Param.MinValue.X, Param.MaxValue.X, Rand.GetFraction()));
			SetAttrib<int64>(VCI, Owner, Param.AttributeName, VCI.SourceElem, V, Param.Operation);
		}
		else if (Param.AttributeType == EVexKit_AttribValueType::VECTOR3)
		{
			FVector V = (Param.Distribution == EVexKit_RandomDistribution::DIRECTION) ? RandomDirection(Rand) * Param.Scale :
				(Param.Distribution == EVexKit_RandomDistribution::INSIDE_SPHERE) ? RandomInsideSphere(Rand) * Param.Scale :
				(Param.Distribution == EVexKit_RandomDistribution::GAUSSIAN) ? FVector(GaussianRandom(Rand, Param.Mean, Param.StdDev), GaussianRandom(Rand, Param.Mean, Param.StdDev), GaussianRandom(Rand, Param.Mean, Param.StdDev)) :
				FVector(FMath::Lerp(Param.MinValue.X, Param.MaxValue.X, Rand.GetFraction()), FMath::Lerp(Param.MinValue.Y, Param.MaxValue.Y, Rand.GetFraction()), FMath::Lerp(Param.MinValue.Z, Param.MaxValue.Z, Rand.GetFraction()));
			SetAttrib<FVector>(VCI, Owner, Param.AttributeName, VCI.SourceElem, V, Param.Operation);
		}
		else if (Param.AttributeType == EVexKit_AttribValueType::VECTOR2)
		{
			FVector2D V = (Param.Distribution == EVexKit_RandomDistribution::GAUSSIAN) ? FVector2D(GaussianRandom(Rand, Param.Mean, Param.StdDev), GaussianRandom(Rand, Param.Mean, Param.StdDev)) :
				FVector2D(FMath::Lerp(Param.MinValue.X, Param.MaxValue.X, Rand.GetFraction()), FMath::Lerp(Param.MinValue.Y, Param.MaxValue.Y, Rand.GetFraction()));
			SetAttrib<FVector2D>(VCI, Owner, Param.AttributeName, VCI.SourceElem, V, Param.Operation);
		}
		else if (Param.AttributeType == EVexKit_AttribValueType::VECTOR4)
		{
			FVector4 V(FMath::Lerp(Param.MinValue.X, Param.MaxValue.X, Rand.GetFraction()), FMath::Lerp(Param.MinValue.Y, Param.MaxValue.Y, Rand.GetFraction()), FMath::Lerp(Param.MinValue.Z, Param.MaxValue.Z, Rand.GetFraction()), Rand.GetFraction());
			SetAttrib<FVector4>(VCI, Owner, Param.AttributeName, VCI.SourceElem, V, Param.Operation);
		}
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}

double UVexKitNodeAttribRandomize::GaussianRandom(FRandomStream& Rand, double Mean, double StdDev)
{
	double U1 = FMath::Max(Rand.GetFraction(), KINDA_SMALL_NUMBER), U2 = Rand.GetFraction();
	return Mean + StdDev * FMath::Sqrt(-2.0 * FMath::Loge(U1)) * FMath::Cos(2.0 * PI * U2);
}

FVector UVexKitNodeAttribRandomize::RandomDirection(FRandomStream& Rand)
{
	double Theta = 2.0 * PI * Rand.GetFraction(), Phi = FMath::Acos(1.0 - 2.0 * Rand.GetFraction()), SinPhi = FMath::Sin(Phi);
	return FVector(SinPhi * FMath::Cos(Theta), SinPhi * FMath::Sin(Theta), FMath::Cos(Phi));
}

FVector UVexKitNodeAttribRandomize::RandomInsideSphere(FRandomStream& Rand) { return RandomDirection(Rand) * FMath::Pow(Rand.GetFraction(), 1.0 / 3.0); }
