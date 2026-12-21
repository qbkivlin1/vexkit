#include "VexKitNode/VexKitNodeAttribRemap.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeAttribRemap::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribRemapParameter>();

	if(Param.AttributeName.IsEmpty()) { InNode.Log += TEXT("Attribute name cannot be empty\n"); return false; }

	TArray<FVexKit_GroupPatternData> Patterns;
	if(!ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	if(Ctx.GeoInput.Outputs.Num() == 0) return true;

	FVexKit_Geo& Geo = Ctx.GeoInput.Outputs[0];
	EVexKit_AttribOwner AttribOwner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);
	FVexKit_Attribute* Attrib = Geo.GetAttrib(AttribOwner, FName(*Param.AttributeName));
	if(!Attrib) { InNode.Log += FString::Printf(TEXT("Attribute '%s' not found\n"), *Param.AttributeName); return false; }

	const FVexKit_TypeTermBase& TypeTermBase = Attrib->TypeTermBase;
	double ComputedMin = Param.SourceMin, ComputedMax = Param.SourceMax;

	if(Param.bComputeRange)
	{
		ComputedMin = TNumericLimits<double>::Max(); ComputedMax = TNumericLimits<double>::Lowest();
		Ctx.Wrangle(AttribOwner, [&](FVexKit_VexContextInstance& VCI)
		{
			if(TypeTermBase == VexKit_Static::TypeTermBase::Float0) { double V = GetAttrib<double>(VCI, AttribOwner, Param.AttributeName, VCI.SourceElem); ComputedMin = FMath::Min(ComputedMin, V); ComputedMax = FMath::Max(ComputedMax, V); }
			else if(TypeTermBase == VexKit_Static::TypeTermBase::Int0) { double V = static_cast<double>(GetAttrib<int64>(VCI, AttribOwner, Param.AttributeName, VCI.SourceElem)); ComputedMin = FMath::Min(ComputedMin, V); ComputedMax = FMath::Max(ComputedMax, V); }
			else if(TypeTermBase == VexKit_Static::TypeTermBase::Vec30) { FVector V = GetAttrib<FVector>(VCI, AttribOwner, Param.AttributeName, VCI.SourceElem); double CV = Param.Component < 0 ? FMath::Min3(V.X, V.Y, V.Z) : V[FMath::Clamp(Param.Component, 0, 2)]; ComputedMin = FMath::Min(ComputedMin, CV); ComputedMax = FMath::Max(ComputedMax, Param.Component < 0 ? FMath::Max3(V.X, V.Y, V.Z) : CV); }
		});
		Ctx.Reset();
	}

	double SourceRange = FMath::IsNearlyZero(ComputedMax - ComputedMin) ? 1.0 : ComputedMax - ComputedMin;

	auto RemapValue = [&](double Value) -> double {
		double T = (Value - ComputedMin) / SourceRange;
		T = ApplyRamp(T, Param.RampBasis);
		double Result = FMath::Lerp(Param.DestMin, Param.DestMax, T);
		return Param.bClamp ? FMath::Clamp(Result, FMath::Min(Param.DestMin, Param.DestMax), FMath::Max(Param.DestMin, Param.DestMax)) : Result;
	};

	Ctx.Wrangle(AttribOwner, [&](FVexKit_VexContextInstance& VCI)
	{
		if(TypeTermBase == VexKit_Static::TypeTermBase::Float0)
			SetAttrib<double>(VCI, AttribOwner, Param.AttributeName, VCI.SourceElem, RemapValue(GetAttrib<double>(VCI, AttribOwner, Param.AttributeName, VCI.SourceElem)));
		else if(TypeTermBase == VexKit_Static::TypeTermBase::Int0)
			SetAttrib<int64>(VCI, AttribOwner, Param.AttributeName, VCI.SourceElem, FMath::RoundToInt64(RemapValue(static_cast<double>(GetAttrib<int64>(VCI, AttribOwner, Param.AttributeName, VCI.SourceElem)))));
		else if(TypeTermBase == VexKit_Static::TypeTermBase::Vec30)
		{
			FVector V = GetAttrib<FVector>(VCI, AttribOwner, Param.AttributeName, VCI.SourceElem);
			FVector NV = Param.Component < 0 ? FVector(RemapValue(V.X), RemapValue(V.Y), RemapValue(V.Z)) : V;
			if(Param.Component >= 0) NV[FMath::Clamp(Param.Component, 0, 2)] = RemapValue(V[FMath::Clamp(Param.Component, 0, 2)]);
			SetAttrib<FVector>(VCI, AttribOwner, Param.AttributeName, VCI.SourceElem, NV);
		}
		else if(TypeTermBase == VexKit_Static::TypeTermBase::Vec20)
		{
			FVector2D V = GetAttrib<FVector2D>(VCI, AttribOwner, Param.AttributeName, VCI.SourceElem);
			FVector2D NV = Param.Component < 0 ? FVector2D(RemapValue(V.X), RemapValue(V.Y)) : V;
			if(Param.Component >= 0) { int32 C = FMath::Clamp(Param.Component, 0, 1); if(C == 0) NV.X = RemapValue(V.X); else NV.Y = RemapValue(V.Y); }
			SetAttrib<FVector2D>(VCI, AttribOwner, Param.AttributeName, VCI.SourceElem, NV);
		}
		else if(TypeTermBase == VexKit_Static::TypeTermBase::Vec40)
		{
			FVector4 V = GetAttrib<FVector4>(VCI, AttribOwner, Param.AttributeName, VCI.SourceElem);
			FVector4 NV = Param.Component < 0 ? FVector4(RemapValue(V.X), RemapValue(V.Y), RemapValue(V.Z), RemapValue(V.W)) : V;
			if(Param.Component >= 0) NV[FMath::Clamp(Param.Component, 0, 3)] = RemapValue(V[FMath::Clamp(Param.Component, 0, 3)]);
			SetAttrib<FVector4>(VCI, AttribOwner, Param.AttributeName, VCI.SourceElem, NV);
		}
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}

double UVexKitNodeAttribRemap::ApplyRamp(double T, EVexKit_RampBasis Basis)
{
	switch(Basis)
	{
	case EVexKit_RampBasis::LINEAR: return T;
	case EVexKit_RampBasis::SMOOTH: return T * T * (3.0 - 2.0 * T);
	case EVexKit_RampBasis::EASEIN: return T * T;
	case EVexKit_RampBasis::EASEOUT: return 1.0 - (1.0 - T) * (1.0 - T);
	case EVexKit_RampBasis::CONSTANT: return T >= 0.5 ? 1.0 : 0.0;
	default: return T;
	}
}
