#include "VexKitNode/VexKitNodeSmooth.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitMath.h"

bool UVexKitNodeSmooth::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeSmoothParameter>();

	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if (!ParseGroup(Param.Group, GroupPatternDatas, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = GroupPatternDatas;

	// 预计算边界和邻居信息
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		int64 PtId = VCI.SourceElem;
		TArray<int64> Vtxs = GetPointVertices(VCI, PtId);
		TArray<int64> Neighbors;
		for (int64 V : Vtxs) Neighbors.Add(GetVertexPoint(VCI, V));
		bool bIsBoundary = Neighbors.Num() <= 2;
		if (Param.ConstrainedBoundary == EVexKitSmoothConstrainedBoundary::UNSHARED_EDGES) bIsBoundary = Neighbors.Num() <= 1;
		SetPointAttrib(VCI, TEXT("__IsBoundary"), PtId, (int64)bIsBoundary);
		SetPointAttrib(VCI, TEXT("__Neighbors"), PtId, Neighbors);
	});
	Ctx.Reset();

	// 迭代平滑
	for (int32 I = 0; I < Param.FilterQuality; I++)
	{
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
		{
			int64 PtId = VCI.SourceElem;
			if (Param.ConstrainedBoundary != EVexKitSmoothConstrainedBoundary::NONE && GetPointAttrib<int64>(VCI, TEXT("__IsBoundary"), PtId)) return;
			TArray<int64> Neighbors = GetPointAttrib<TArray<int64>>(VCI, TEXT("__Neighbors"), PtId);
			if (Neighbors.Num() == 0) return;
			TArray<FVector> Pts = GetP_Batch(VCI, Neighbors);
			FVector Cur = GetP(VCI, PtId);
			double Weight = Param.bUseWeightAttribute ? GetPointAttrib<double>(VCI, *Param.WeightAttribute, PtId) : 1.0;
			double EffectiveStrength = Param.Strength * Weight;
			FVector Target = VexKit_Math::GetCenterPoint(Pts);
			if (Param.Method == EVexKitSmoothMethod::SCALE_DOMINANT) Target = FMath::Lerp(Cur, Target, 0.5);
			SetP(VCI, PtId, FMath::Lerp(Cur, Target, EffectiveStrength));
		});
		Ctx.Commit();
	}

	// 清理临时属性
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		RemoveAttrib(VCI, EVexKit_AttribOwner::POINT, TEXT("__Neighbors"));
		RemoveAttrib(VCI, EVexKit_AttribOwner::POINT, TEXT("__IsBoundary"));
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
