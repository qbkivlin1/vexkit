#include "VexKitNode/VexKitNodeMirror.h"
#include "VexKitFunctionInternal.h"

FVector UVexKitNodeMirror::GetMirrorNormal(const FVexKitNodeMirrorParameter& Param)
{
	if (Param.bUseCustomDirection) return Param.Direction.GetSafeNormal();
	switch (Param.MirrorAxis)
	{
	case EVexKitMirrorAxis::X: return FVector(1, 0, 0);
	case EVexKitMirrorAxis::Y: return FVector(0, 1, 0);
	case EVexKitMirrorAxis::Z: return FVector(0, 0, 1);
	default: return FVector(1, 0, 0);
	}
}

FVector UVexKitNodeMirror::MirrorPoint(const FVector& Point, const FVector& Origin, const FVector& Normal)
{
	return Point - 2.0 * FVector::DotProduct(Point - Origin, Normal) * Normal;
}

FVector UVexKitNodeMirror::MirrorVector(const FVector& Vec, const FVector& Normal)
{
	return Vec - 2.0 * FVector::DotProduct(Vec, Normal) * Normal;
}

bool UVexKitNodeMirror::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeMirrorParameter>();
	FVexKit_Geo& InGeo = InNode.GeoInput.Inputs[0];
	const FVector MirrorNormal = GetMirrorNormal(Param);
	const FVector& Origin = Param.Origin;
	
	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Inputs = {InGeo};
	Ctx.GeoInput.CopyInputsToOutputs();
	
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) mutable {
		int64 PtId = VCI.SourceElem;
		SetP(VCI, PtId, MirrorPoint(GetP(VCI, PtId), Origin, MirrorNormal));
		if (Param.bReverseNormals)
		{
			FVector N = GetPointAttrib<FVector>(VCI, TEXT("N"), PtId);
			if (!N.IsNearlyZero()) SetPointAttrib(VCI, TEXT("N"), PtId, MirrorVector(N, MirrorNormal));
		}
	});
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	FVexKit_Geo MirroredGeo = Ctx.GeoInput.Outputs[0];
	
	if (Param.bReverseNormals)
	{
		FVexKit_VexContext RevCtx;
		RevCtx.GeoInput.Inputs = {MirroredGeo};
		RevCtx.GeoInput.CopyInputsToOutputs();
		TArray<TArray<int64>> AllPrimPts;
		RevCtx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable {
			int64 NumPrims = GetNumPrim(VCI);
			for (int64 I = 0; I < NumPrims; I++) { TArray<int64> Pts = GetPrimPoints(VCI, I); Algo::Reverse(Pts); AllPrimPts.Add(Pts); }
			for (int64 I = NumPrims - 1; I >= 0; I--) RemovePrim(VCI, I, false);
			for (const auto& Pts : AllPrimPts) AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, Pts);
		});
		RevCtx.Commit();
		MirroredGeo = RevCtx.GeoInput.Outputs[0];
	}
	
	FVexKit_Geo OutGeo;
	if (Param.Operation == EVexKitMirrorOperation::Copy && Param.bKeepOriginal) { OutGeo = InGeo; OutGeo.Merge(MirroredGeo); }
	else OutGeo = MirroredGeo;
	
	if (Param.bWeldSeam && Param.Operation == EVexKitMirrorOperation::Copy && Param.bKeepOriginal)
	{
		FVexKit_VexContext WeldCtx;
		WeldCtx.GeoInput.Inputs = {OutGeo};
		WeldCtx.GeoInput.CopyInputsToOutputs();
		TMap<int64, int64> PointRemap;
		TArray<FVector> Positions;
		WeldCtx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable {
			int64 NumPts = GetNumPoint(VCI);
			for (int64 I = 0; I < NumPts; I++) Positions.Add(GetP(VCI, I));
			for (int64 I = 0; I < NumPts; I++)
			{
				if (FMath::Abs(FVector::DotProduct(Positions[I] - Origin, MirrorNormal)) > Param.WeldDistance) continue;
				for (int64 J = I + 1; J < NumPts; J++)
					if (!PointRemap.Contains(J) && FVector::Distance(Positions[I], Positions[J]) < Param.WeldDistance)
						PointRemap.Add(J, I);
			}
		});
		WeldCtx.Commit();
		OutGeo = WeldCtx.GeoInput.Outputs[0];
	}
	InNode.GeoInput.Outputs = {OutGeo};
	return true;
}
