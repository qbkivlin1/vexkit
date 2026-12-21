#include "VexKitNode/VexKitNodeExtractPointFromCurve.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeExtractPointFromCurve::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeExtractPointFromCurveParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	TArray<FVector> ExtractedPoints;
	FVexKit_SpinLock Lock;

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem);
		if (Type != EVexKit_PrimitiveType::POLYLINE && Type != EVexKit_PrimitiveType::POLYGON) return;
		
		TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
		if (Pts.Num() < 2) return;

		// 计算曲线总长度
		TArray<double> SegLengths;
		double TotalLength = 0.0;
		for (int32 I = 0; I < Pts.Num() - 1; I++)
		{
			double Len = FVector::Dist(GetP(VCI, Pts[I]), GetP(VCI, Pts[I + 1]));
			SegLengths.Add(Len);
			TotalLength += Len;
		}

		if (TotalLength < KINDA_SMALL_NUMBER) return;

		// 找到U对应的位置
		double TargetLen = Param.U * TotalLength;
		double AccumLen = 0.0;
		FVector Result = GetP(VCI, Pts[0]);

		for (int32 I = 0; I < SegLengths.Num(); I++)
		{
			if (AccumLen + SegLengths[I] >= TargetLen)
			{
				double T = (TargetLen - AccumLen) / SegLengths[I];
				Result = FMath::Lerp(GetP(VCI, Pts[I]), GetP(VCI, Pts[I + 1]), T);
				break;
			}
			AccumLen += SegLengths[I];
		}

		UE::TScopeLock ScopeLock(Lock);
		ExtractedPoints.Add(Result);
	});
	Ctx.Reset();

	// 创建输出geo
	FVexKit_VexContext OutCtx;
	OutCtx.GeoInput.CopyInputsToOutputs();
	OutCtx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		for (const FVector& P : ExtractedPoints) AddPoint(VCI, P);
	});
	OutCtx.Commit();
	InNode.GeoInput.Outputs = OutCtx.GeoInput.Outputs;
	InNode.FetchLog(Ctx);
	return true;
}
