#include "VexKitNode/VexKitNodeDetangle.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeDetangle::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeDetangleParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	double DistSq = Param.RepelDistance * Param.RepelDistance;

	for (int32 Iter = 0; Iter < Param.Iterations; Iter++)
	{
		// 收集所有点位置
		TMap<int64, FVector> PointPositions;
		TMap<int64, FVector> PointOffsets;
		FVexKit_SpinLock Lock;

		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
			UE::TScopeLock ScopeLock(Lock);
			PointPositions.Add(VCI.SourceElem, GetP(VCI, VCI.SourceElem));
			PointOffsets.Add(VCI.SourceElem, FVector::ZeroVector);
		});
		Ctx.Reset();

		// 计算排斥力
		TArray<int64> PointIds;
		for (auto& Pair : PointPositions) PointIds.Add(Pair.Key);

		for (int32 I = 0; I < PointIds.Num(); I++)
		{
			for (int32 J = I + 1; J < PointIds.Num(); J++)
			{
				FVector P0 = PointPositions[PointIds[I]];
				FVector P1 = PointPositions[PointIds[J]];
				double D = FVector::DistSquared(P0, P1);
				if (D < DistSq && D > KINDA_SMALL_NUMBER)
				{
					FVector Dir = (P0 - P1).GetSafeNormal();
					double Force = (1.0 - FMath::Sqrt(D) / Param.RepelDistance) * Param.RepelStrength;
					PointOffsets[PointIds[I]] += Dir * Force;
					PointOffsets[PointIds[J]] -= Dir * Force;
				}
			}
		}

		// 应用偏移
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
			FVector Offset = PointOffsets.FindRef(VCI.SourceElem);
			if (!Offset.IsNearlyZero())
				SetP(VCI, VCI.SourceElem, GetP(VCI, VCI.SourceElem) + Offset);
		});
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
