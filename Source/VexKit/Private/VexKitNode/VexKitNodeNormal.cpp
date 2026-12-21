#include "VexKitNode/VexKitNodeNormal.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeNormal::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeNormalParameter>();

	if (Param.OverrideNormal.IsEmpty()) { InNode.Log += TEXT("Attribute name cannot be empty\n"); return false; }

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	if (Param.bComputeNormals)
	{
		FVexKit_SpinLock Lock;
		TMap<int64, FVector> PrimN;
		TMap<int64, double> PrimA;

		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
		{
			int64 PrimId = VCI.SourceElem;
			TArray<FVector> Pts = GetP_Batch(VCI, GetPrimPoints(VCI, PrimId));
			FVector N = VexKit_Math::GetPrimNormal(Pts);
			if (Param.bReverseNormals) N = -N;
			double A = VexKit_Math::GetPrimArea(Pts);
			UE::TScopeLock SL(Lock);
			PrimN.Add(PrimId, N); PrimA.Add(PrimId, A);
		});

		if (Param.AddNormalsTo == EVexKitNormalAddTo::Primitives)
		{
			Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
			{
				if (PrimN.Contains(VCI.SourceElem)) SetAttrib<FVector>(VCI, EVexKit_AttribOwner::PRIMITIVE, Param.OverrideNormal, VCI.SourceElem, PrimN[VCI.SourceElem]);
			});
		}
		else if (Param.AddNormalsTo == EVexKitNormalAddTo::Vertices)
		{
			Ctx.Wrangle(EVexKit_AttribOwner::VERTEX, [&](FVexKit_VexContextInstance& VCI)
			{
				int64 PrimId = GetVertexPrim(VCI, VCI.SourceElem);
				if (PrimN.Contains(PrimId)) SetAttrib<FVector>(VCI, EVexKit_AttribOwner::VERTEX, Param.OverrideNormal, VCI.SourceElem, PrimN[PrimId]);
			});
		}
		else
		{
			Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
			{
				TArray<int64> Prims = GetPointPrims(VCI, VCI.SourceElem);
				FVector WN = FVector::ZeroVector; double TW = 0;
				for (int64 P : Prims)
				{
					if (!PrimN.Contains(P) || !PrimA.Contains(P)) continue;
					double W = (Param.WeightingMethod == EVexKitNormalWeighting::ByFaceArea) ? PrimA[P] : 1.0;
					WN += PrimN[P] * W; TW += W;
				}
				if (TW > SMALL_NUMBER) { WN /= TW; WN.Normalize(); }
				SetAttrib<FVector>(VCI, EVexKit_AttribOwner::POINT, Param.OverrideNormal, VCI.SourceElem, WN);
			});
		}
	}
	else
	{
		// Just normalize or reverse existing normals
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
		{
			FVector N = GetAttrib<FVector>(VCI, EVexKit_AttribOwner::POINT, Param.OverrideNormal, VCI.SourceElem);
			if (Param.bMakeNormalsUnitLength) N.Normalize();
			if (Param.bReverseNormals) N = -N;
			SetAttrib<FVector>(VCI, EVexKit_AttribOwner::POINT, Param.OverrideNormal, VCI.SourceElem, N);
		});
	}
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
