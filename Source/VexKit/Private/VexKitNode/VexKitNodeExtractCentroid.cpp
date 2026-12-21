#include "VexKitNode/VexKitNodeExtractCentroid.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeExtractCentroid::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeExtractCentroidParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	if (!Param.bPerPiece)
	{
		// 计算全局质心
		FVector Sum = FVector::ZeroVector;
		FVector Min = FVector(TNumericLimits<double>::Max());
		FVector Max = FVector(TNumericLimits<double>::Lowest());
		int64 Count = 0;
		FVexKit_SpinLock Lock;

		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
			FVector P = GetP(VCI, VCI.SourceElem);
			UE::TScopeLock ScopeLock(Lock);
			Sum += P;
			Min = Min.ComponentMin(P);
			Max = Max.ComponentMax(P);
			Count++;
		});
		Ctx.Reset();

		FVector Centroid = (Count > 0) ? 
			(Param.Method == EVexKit_CentroidMethod::BoundingBox ? (Min + Max) * 0.5 : Sum / static_cast<double>(Count)) 
			: FVector::ZeroVector;

		// 创建输出geo，只有一个点
		FVexKit_VexContext OutCtx;
		OutCtx.GeoInput.CopyInputsToOutputs();
		OutCtx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
			AddPoint(VCI, Centroid);
		});
		OutCtx.Commit();
		InNode.GeoInput.Outputs = OutCtx.GeoInput.Outputs;
	}
	else
	{
		// 按piece分组计算
		TMap<int64, TArray<FVector>> PiecePoints;
		FVexKit_SpinLock Lock;

		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
			int64 Piece = GetAttrib<int64>(VCI, EVexKit_AttribOwner::POINT, *Param.PieceAttribute, VCI.SourceElem);
			FVector P = GetP(VCI, VCI.SourceElem);
			UE::TScopeLock ScopeLock(Lock);
			PiecePoints.FindOrAdd(Piece).Add(P);
		});
		Ctx.Reset();

		// 收集质心数据
		TArray<TPair<FVector, int64>> CentroidData;
		for (auto& Pair : PiecePoints)
		{
			const TArray<FVector>& Points = Pair.Value;
			if (Points.Num() == 0) continue;

			FVector Centroid;
			if (Param.Method == EVexKit_CentroidMethod::BoundingBox)
			{
				FVector MinP = FVector(TNumericLimits<double>::Max());
				FVector MaxP = FVector(TNumericLimits<double>::Lowest());
				for (const FVector& P : Points) { MinP = MinP.ComponentMin(P); MaxP = MaxP.ComponentMax(P); }
				Centroid = (MinP + MaxP) * 0.5;
			}
			else
			{
				FVector SumP = FVector::ZeroVector;
				for (const FVector& P : Points) SumP += P;
				Centroid = SumP / static_cast<double>(Points.Num());
			}
			CentroidData.Add({Centroid, Pair.Key});
		}

		FVexKit_VexContext OutCtx;
		OutCtx.GeoInput.CopyInputsToOutputs();
		OutCtx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
			for (const auto& Data : CentroidData)
			{
				int64 PtId = AddPoint(VCI, Data.Key);
				SetPointAttrib(VCI, Param.PieceAttribute, PtId, Data.Value);
			}
		});
		OutCtx.Commit();
		InNode.GeoInput.Outputs = OutCtx.GeoInput.Outputs;
	}

	InNode.FetchLog(Ctx);
	return true;
}
