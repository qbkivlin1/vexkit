#include "VexKitNode/VexKitNodeAttribNoise.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeAttribNoise::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribNoiseParameter>();

	if (Param.AttributeName.IsEmpty()) { InNode.Log += TEXT("Attribute name cannot be empty"); return false; }

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	EVexKit_AttribOwner Owner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);

	uint32 NumGen = (Param.AttributeType == EVexKit_AttributeType::VECTOR) ? 3 : 1;
	TArray<VexKit_Noise> Gens; Gens.SetNumUninitialized(NumGen);
	FRandomStream Rand(Param.Seed);
	for (uint32 I = 0; I < NumGen; I++)
	{
		VexKit_Noise Gen(Rand.GetFraction() * TNumericLimits<int64>::Max());
		Gen.SetFrequency(Param.Frequency);
		Gen.SetNoiseType(static_cast<VexKit_Noise::ENoiseType>(Param.NoiseType));
		Gen.SetFractalType(static_cast<VexKit_Noise::EFractalType>(Param.FractalType));
		Gen.SetFractalOctaves(Param.Octaves);
		Gen.SetFractalLacunarity(Param.Lacunarity);
		Gen.SetFractalGain(Param.Gain);
		Gen.SetCellularJitter(Param.CellularJitter);
		Gens[I] = Gen;
	}

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	Ctx.Wrangle(Owner, [&](FVexKit_VexContextInstance& VCI)
	{
		FVector Input;
		if (Param.bUsePosition)
		{
			switch (Owner)
			{
			case EVexKit_AttribOwner::POINT: Input = GetP(VCI, VCI.SourceElem); break;
			case EVexKit_AttribOwner::VERTEX: Input = GetP(VCI, GetVertexPoint(VCI, VCI.SourceElem)); break;
			case EVexKit_AttribOwner::PRIMITIVE: Input = VexKit_Math::GetCenterPoint(GetP_Batch(VCI, GetPrimPoints(VCI, VCI.SourceElem))); break;
			default: Input = FVector::ZeroVector; break;
			}
		}
		else Input = FVector(VCI.SourceElem, 0, 0);
		Input += Param.Offset;

		// Noise Along Vector: 使用标量噪声沿向量方向应用
		if (Param.bNoiseAlongVector && !Param.VectorAttribute.IsEmpty())
		{
			FVector VecDir = FVector::ZeroVector;
			const FVexKit_TypeTermBase& VecType = GetAttribType(VCI, Owner, Param.VectorAttribute);
			if (VecType == VexKit_Static::TypeTermBase::Get<FVector>())
			{
				VecDir = GetAttrib<FVector>(VCI, Owner, Param.VectorAttribute, VCI.SourceElem);
			}
			else if (VecType == VexKit_Static::TypeTermBase::Get<FVector4>())
			{
				FVector4 V4 = GetAttrib<FVector4>(VCI, Owner, Param.VectorAttribute, VCI.SourceElem);
				VecDir = FVector(V4.X, V4.Y, V4.Z);
			}
			else if (VecType == VexKit_Static::TypeTermBase::Get<FVector2D>())
			{
				FVector2D V2 = GetAttrib<FVector2D>(VCI, Owner, Param.VectorAttribute, VCI.SourceElem);
				VecDir = FVector(V2.X, V2.Y, 0);
			}
			
			if (!VecDir.IsNearlyZero())
			{
				VecDir.Normalize();
				double NoiseScalar = Gens[0].GetNoise3D(Input) * Param.Amplitude;
				FVector Val = VecDir * NoiseScalar;
				SetAttrib<FVector>(VCI, Owner, Param.AttributeName, VCI.SourceElem, Val, Param.Operation);
			}
			return;
		}

		// 普通模式
		FVector Val(Gens[0].GetNoise3D(Input), 0, 0);
		if (Param.AttributeType == EVexKit_AttributeType::VECTOR)
		{
			Val.Y = Gens[1].GetNoise3D(Input);
			Val.Z = Gens[2].GetNoise3D(Input);
			Val.Normalize();
		}
		Val *= Param.Amplitude;

		if (Param.AttributeType == EVexKit_AttributeType::FLOAT)
			SetAttrib<double>(VCI, Owner, Param.AttributeName, VCI.SourceElem, Val.X, Param.Operation);
		else
			SetAttrib<FVector>(VCI, Owner, Param.AttributeName, VCI.SourceElem, Val, Param.Operation);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
