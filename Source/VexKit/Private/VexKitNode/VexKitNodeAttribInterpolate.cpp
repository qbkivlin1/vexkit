#include "VexKitNode/VexKitNodeAttribInterpolate.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeAttribInterpolate::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribInterpolateParameter>();

	if (InNode.GeoInput.Inputs.Num() < 2) { InNode.Log += TEXT("AttribInterpolate requires two inputs\n"); return false; }
	if (Param.Attributes.IsEmpty()) { InNode.Log += TEXT("Attributes to interpolate cannot be empty\n"); return false; }

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	FVexKit_Geo& GeoB = Ctx.GeoInput.Inputs[1];
	EVexKit_AttribOwner Owner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);
	double T = ApplyInterpolation(Param.BlendFactor, Param.InterpolationMethod);

	TArray<FString> AttribNames;
	Param.Attributes.ParseIntoArray(AttribNames, TEXT(" "), true);

	int64 NumB = (Owner == EVexKit_AttribOwner::VERTEX) ? GeoB.GetNumVertex() : (Owner == EVexKit_AttribOwner::PRIMITIVE) ? GeoB.GetNumPrim() : (Owner == EVexKit_AttribOwner::GLOBAL) ? 1 : GeoB.GetNumPoint();

	Ctx.Wrangle(Owner, [&](FVexKit_VexContextInstance& VCI)
	{
		int64 I = VCI.SourceElem;
		if (I >= NumB) return;

		if (Param.bInterpolatePosition && Owner == EVexKit_AttribOwner::POINT)
			SetP(VCI, I, FMath::Lerp(GetP(VCI, I), GetP(VCI, I, 1), T));

		for (const FString& Name : AttribNames)
		{
			const auto& TypeA = GetAttribType(VCI, Owner, Name);
			const auto& TypeB = GetAttribType(VCI, Owner, Name, 1);
			if (TypeA.Type == EVexKit_VarType::VOID || TypeB.Type == EVexKit_VarType::VOID || TypeA != TypeB) continue;

			if (TypeA == VexKit_Static::TypeTermBase::Float0)
				SetAttrib<double>(VCI, Owner, Name, I, FMath::Lerp(GetAttrib<double>(VCI, Owner, Name, I), GetAttrib<double>(VCI, Owner, Name, I, 1), T));
			else if (TypeA == VexKit_Static::TypeTermBase::Int0)
				SetAttrib<int64>(VCI, Owner, Name, I, FMath::RoundToInt64(FMath::Lerp((double)GetAttrib<int64>(VCI, Owner, Name, I), (double)GetAttrib<int64>(VCI, Owner, Name, I, 1), T)));
			else if (TypeA == VexKit_Static::TypeTermBase::Vec30)
				SetAttrib<FVector>(VCI, Owner, Name, I, FMath::Lerp(GetAttrib<FVector>(VCI, Owner, Name, I), GetAttrib<FVector>(VCI, Owner, Name, I, 1), T));
			else if (TypeA == VexKit_Static::TypeTermBase::Vec20)
				SetAttrib<FVector2D>(VCI, Owner, Name, I, FMath::Lerp(GetAttrib<FVector2D>(VCI, Owner, Name, I), GetAttrib<FVector2D>(VCI, Owner, Name, I, 1), T));
			else if (TypeA == VexKit_Static::TypeTermBase::Vec40)
			{
				FVector4 A = GetAttrib<FVector4>(VCI, Owner, Name, I), B = GetAttrib<FVector4>(VCI, Owner, Name, I, 1);
				SetAttrib<FVector4>(VCI, Owner, Name, I, FVector4(FMath::Lerp(A.X, B.X, T), FMath::Lerp(A.Y, B.Y, T), FMath::Lerp(A.Z, B.Z, T), FMath::Lerp(A.W, B.W, T)));
			}
			else if (TypeA == VexKit_Static::TypeTermBase::Mat20)
			{
				FVexKit_Mat2 A = GetAttrib<FVexKit_Mat2>(VCI, Owner, Name, I), B = GetAttrib<FVexKit_Mat2>(VCI, Owner, Name, I, 1);
				SetAttrib<FVexKit_Mat2>(VCI, Owner, Name, I, FVexKit_Mat2{FMath::Lerp(A.XPlane, B.XPlane, T), FMath::Lerp(A.YPlane, B.YPlane, T)});
			}
			else if (TypeA == VexKit_Static::TypeTermBase::Mat30)
			{
				FVexKit_Mat3 A = GetAttrib<FVexKit_Mat3>(VCI, Owner, Name, I), B = GetAttrib<FVexKit_Mat3>(VCI, Owner, Name, I, 1);
				SetAttrib<FVexKit_Mat3>(VCI, Owner, Name, I, FVexKit_Mat3{FMath::Lerp(A.XPlane, B.XPlane, T), FMath::Lerp(A.YPlane, B.YPlane, T), FMath::Lerp(A.ZPlane, B.ZPlane, T)});
			}
			else if (TypeA == VexKit_Static::TypeTermBase::Mat40)
			{
				FMatrix A = GetAttrib<FMatrix>(VCI, Owner, Name, I), B = GetAttrib<FMatrix>(VCI, Owner, Name, I, 1), R;
				for (int32 Row = 0; Row < 4; Row++) for (int32 Col = 0; Col < 4; Col++) R.M[Row][Col] = FMath::Lerp(A.M[Row][Col], B.M[Row][Col], T);
				SetAttrib<FMatrix>(VCI, Owner, Name, I, R);
			}
			else if (TypeA == VexKit_Static::TypeTermBase::String0)
				SetAttrib<FString>(VCI, Owner, Name, I, T < 0.5 ? GetAttrib<FString>(VCI, Owner, Name, I) : GetAttrib<FString>(VCI, Owner, Name, I, 1));
		}
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}

double UVexKitNodeAttribInterpolate::ApplyInterpolation(double T, EVexKit_InterpolationMethod Method)
{
	switch (Method)
	{
	case EVexKit_InterpolationMethod::CUBIC:
	case EVexKit_InterpolationMethod::SMOOTH: T = FMath::Clamp(T, 0.0, 1.0); return T * T * (3.0 - 2.0 * T);
	case EVexKit_InterpolationMethod::SMOOTHER: T = FMath::Clamp(T, 0.0, 1.0); return T * T * T * (T * (T * 6.0 - 15.0) + 10.0);
	default: return T;
	}
}
