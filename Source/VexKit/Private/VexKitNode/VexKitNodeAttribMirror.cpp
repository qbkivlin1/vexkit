#include "VexKitNode/VexKitNodeAttribMirror.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeAttribMirror::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribMirrorParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	EVexKit_AttribOwner Owner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);

	Ctx.Wrangle(Owner, [&](FVexKit_VexContextInstance& VCI)
	{
		int64 I = VCI.SourceElem;
		if (Param.bMirrorPosition && Owner == EVexKit_AttribOwner::POINT)
			SetP(VCI, I, MirrorVector(GetP(VCI, I), Param.MirrorAxis, Param.Origin, false));
		if (Param.bMirrorNormal)
		{
			FVector N = GetPointAttrib<FVector>(VCI, TEXT("N"), I);
			if (!N.IsNearlyZero()) SetPointAttrib<FVector>(VCI, TEXT("N"), I, MirrorVector(N, Param.MirrorAxis, FVector::ZeroVector, true));
		}
		if (Param.bMirrorVelocity)
		{
			FVector V = GetPointAttrib<FVector>(VCI, TEXT("v"), I);
			if (!V.IsNearlyZero()) SetPointAttrib<FVector>(VCI, TEXT("v"), I, MirrorVector(V, Param.MirrorAxis, FVector::ZeroVector, true));
		}
		if (!Param.AttributeName.IsEmpty())
		{
			FVexKit_Geo& Geo = VCI.Owner->GeoInput.Outputs[VCI.GeoHandle];
			FVexKit_Attribute* Attr = Geo.GetAttrib(Owner, FName(*Param.AttributeName));
			if (Attr && Attr->TypeTermBase == VexKit_Static::TypeTermBase::Vec30)
			{
				FVector Val = GetAttrib<FVector>(VCI, Owner, Param.AttributeName, I);
				SetAttrib<FVector>(VCI, Owner, Param.AttributeName, I, MirrorVector(Val, Param.MirrorAxis, Param.Origin, false));
			}
		}
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}

FVector UVexKitNodeAttribMirror::MirrorVector(const FVector& V, EVexKit_MirrorAxis Axis, const FVector& Origin, bool bIsDirection)
{
	FVector R = bIsDirection ? V : V - Origin;
	switch (Axis)
	{
	case EVexKit_MirrorAxis::X: R.X = -R.X; break;
	case EVexKit_MirrorAxis::Y: R.Y = -R.Y; break;
	case EVexKit_MirrorAxis::Z: R.Z = -R.Z; break;
	}
	return bIsDirection ? R : R + Origin;
}
