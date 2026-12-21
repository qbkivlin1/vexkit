#include "VexKitNode/VexKitNodeAttribReorient.h"
#include "VexKitFunctionInternal.h"

TArray<FString> UVexKitNodeAttribReorient::ParseAttributeNames(const FString& InNames)
{
	TArray<FString> R;
	InNames.ParseIntoArray(R, TEXT(" "), true);
	R.RemoveAll([](const FString& S) { return S.IsEmpty(); });
	return R;
}

FMatrix UVexKitNodeAttribReorient::BuildOrientationMatrix(const FVector& Normal, const FVector& Up)
{
	FVector Z = Normal.GetSafeNormal(), Y = Up.GetSafeNormal();
	FVector X = FVector::CrossProduct(Y, Z).GetSafeNormal();
	Y = FVector::CrossProduct(Z, X).GetSafeNormal();
	FMatrix R = FMatrix::Identity; R.SetAxis(0, X); R.SetAxis(1, Y); R.SetAxis(2, Z);
	return R;
}

bool UVexKitNodeAttribReorient::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribReorientParameter>();

	TArray<FString> Attribs = ParseAttributeNames(Param.AttributesToReorient);
	if (Attribs.Num() == 0)
	{
		InNode.Log += TEXT("No attributes specified to reorient\n");
		InNode.GeoInput.CopyInputsToOutputs();
		return true;
	}

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	EVexKit_AttribOwner Owner = static_cast<EVexKit_AttribOwner>(Param.AttributeClass);

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	if (Ctx.GeoInput.Outputs.Num() == 0) { InNode.Log += TEXT("No input geometry\n"); return false; }

	FVexKit_Geo& Geo = Ctx.GeoInput.Outputs[0];
	FVexKit_Attribute* OrientAttr = Geo.GetAttrib(Owner, FName(Param.OrientationAttribute));
	FVexKit_Attribute* NormalAttr = Geo.GetAttrib(Owner, FName(Param.NormalAttribute));
	FVexKit_Attribute* UpAttr = Geo.GetAttrib(Owner, FName(Param.UpAttribute));
	if (!OrientAttr && !NormalAttr)
	{
		InNode.Log += TEXT("No orientation or normal attribute found; skipping reorient\n");
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}

	Ctx.Wrangle(Owner, [&](FVexKit_VexContextInstance& VCI)
	{
		int64 I = VCI.SourceElem;
		FMatrix M = FMatrix::Identity;
		if (OrientAttr)
		{
			if (OrientAttr->TypeTermBase == VexKit_Static::TypeTermBase::Vec40)
			{
				FVector4 Q = GetAttrib<FVector4>(VCI, Owner, Param.OrientationAttribute, I);
				M = FRotationMatrix::Make(FQuat(Q.X, Q.Y, Q.Z, Q.W));
			}
			else if (OrientAttr->TypeTermBase == VexKit_Static::TypeTermBase::Mat30)
			{
				FVexKit_Mat3 M3 = GetAttrib<FVexKit_Mat3>(VCI, Owner, Param.OrientationAttribute, I);
				M = FMatrix(FPlane(M3.XPlane.X, M3.XPlane.Y, M3.XPlane.Z, 0), FPlane(M3.YPlane.X, M3.YPlane.Y, M3.YPlane.Z, 0), FPlane(M3.ZPlane.X, M3.ZPlane.Y, M3.ZPlane.Z, 0), FPlane(0, 0, 0, 1));
			}
		}
		else
		{
			FVector N = GetAttrib<FVector>(VCI, Owner, Param.NormalAttribute, I);
			FVector U = UpAttr ? GetAttrib<FVector>(VCI, Owner, Param.UpAttribute, I) : FVector::UpVector;
			M = BuildOrientationMatrix(N, U);
		}
		if (Param.bInvert) M = M.Inverse();

		for (const FString& Name : Attribs)
		{
			FVexKit_Attribute* Attr = Geo.GetAttrib(Owner, FName(Name));
			if (!Attr) continue;
			if (Attr->TypeTermBase == VexKit_Static::TypeTermBase::Vec30)
			{
				FVector V = GetAttrib<FVector>(VCI, Owner, Name, I);
				if (Param.ReorientMode == EVexKit_ReorientMode::SCALE_ONLY) V *= M.GetScaleVector();
				else V = M.TransformVector(V);
				SetAttrib<FVector>(VCI, Owner, Name, I, V);
			}
			else if (Attr->TypeTermBase == VexKit_Static::TypeTermBase::Vec40)
			{
				FVector4 V4 = GetAttrib<FVector4>(VCI, Owner, Name, I);
				FVector V(V4.X, V4.Y, V4.Z);
				if (Param.ReorientMode == EVexKit_ReorientMode::SCALE_ONLY) V *= M.GetScaleVector();
				else V = M.TransformVector(V);
				SetAttrib<FVector4>(VCI, Owner, Name, I, FVector4(V.X, V.Y, V.Z, V4.W));
			}
		}
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
