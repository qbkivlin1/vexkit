#include "VexKitNode/VexKitNodeCopyToPoints.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeCopyToPoints::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeCopyToPointsParameter>();
	FVexKit_Geo& Geo0 = InNode.GeoInput.Inputs[0];
	FVexKit_Geo& Geo1 = InNode.GeoInput.Inputs[1];
	const int64 NumPts = Geo1.GetNumPoint();

	TArray<FVexKit_VexContext> CtxList; CtxList.SetNum(NumPts);
	ParallelFor(NumPts, [&](int32 TargetPtId) {
		FVexKit_VexContext& Ctx = CtxList[TargetPtId];
		Ctx.GeoInput.Inputs = {Geo0, Geo1};
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) mutable {
			// 从 Geo1 读取目标点位置
			FVector TargetP = Param.Transform.TransformPosition(GetP(VCI, TargetPtId, 1));
			FTransform CopyTransform = FTransform::Identity;

			if (Param.bTransformUsingPointOrientations)
			{
				FQuat Rotation = FQuat::Identity;
				// 优先使用 orient (FVector4)
				if (IsPointAttribType<FVector4>(VCI, TEXT("orient"), 1))
				{
					FVector4 Orient = GetPointAttrib<FVector4>(VCI, TEXT("orient"), TargetPtId, 1);
					Rotation = FQuat(Orient.X, Orient.Y, Orient.Z, Orient.W);
				}
				// 否则使用 N + up (FVector)
				else if (IsPointAttribType<FVector>(VCI, TEXT("N"), 1))
				{
					FVector N = GetPointAttrib<FVector>(VCI, TEXT("N"), TargetPtId, 1);
					FVector Up = FVector::UpVector;
					if (IsPointAttribType<FVector>(VCI, TEXT("up"), 1))
					{
						Up = GetPointAttrib<FVector>(VCI, TEXT("up"), TargetPtId, 1);
					}
					FVector Right = FVector::CrossProduct(Up, N).GetSafeNormal();
					Up = FVector::CrossProduct(N, Right).GetSafeNormal();
					Rotation = FMatrix(Right, Up, N, FVector::ZeroVector).ToQuat();
				}
				CopyTransform.SetRotation(Rotation);

				// 缩放
				FVector Scale = FVector::OneVector;
				if (IsPointAttribType<double>(VCI, TEXT("pscale"), 1))
				{
					Scale = FVector(GetPointAttrib<double>(VCI, TEXT("pscale"), TargetPtId, 1));
				}
				if (IsPointAttribType<FVector>(VCI, TEXT("scale"), 1))
				{
					Scale *= GetPointAttrib<FVector>(VCI, TEXT("scale"), TargetPtId, 1);
				}
				CopyTransform.SetScale3D(Scale);
			}

			CopyTransform.SetTranslation(TargetP);
			SetP(VCI, VCI.SourceElem, CopyTransform.TransformPosition(GetP(VCI, VCI.SourceElem)));
		});
		Ctx.Commit();
	}, EParallelForFlags::ForceSingleThread);

	FVexKit_Geo OutGeo;
	for (auto& Ctx : CtxList) { InNode.FetchLog(Ctx); for (auto& CopyGeo : Ctx.GeoInput.Outputs) OutGeo.Merge(CopyGeo); }
	InNode.GeoInput.Outputs = {OutGeo};
	return true;
}
