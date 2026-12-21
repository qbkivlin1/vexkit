#include "VexKitNode/VexKitNodeSplineBasis.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"
#include "Utils/VexKitBezier.h"

TArray<double> UVexKitNodeSplineBasis::ComputeKnots(const TArray<FVector>& Points, EVexKit_Parameterization Method)
{
	TArray<double> Knots;
	if (Points.Num() < 2) { Knots.Add(0.0); return Knots; }

	Knots.Add(0.0);
	double Cumulative = 0.0;

	for (int32 I = 1; I < Points.Num(); I++)
	{
		double Delta = 0.0;
		switch (Method)
		{
		case EVexKit_Parameterization::UNIFORM:
			Delta = 1.0;
			break;
		case EVexKit_Parameterization::CHORD_LENGTH:
			Delta = FVector::Dist(Points[I], Points[I - 1]);
			break;
		case EVexKit_Parameterization::CENTRIPETAL:
			Delta = FMath::Sqrt(FVector::Dist(Points[I], Points[I - 1]));
			break;
		case EVexKit_Parameterization::ARC_LENGTH:
			Delta = FVector::Dist(Points[I], Points[I - 1]);
			break;
		default:
			Delta = 1.0;
			break;
		}
		Cumulative += Delta;
		Knots.Add(Cumulative);
	}

	// 归一化到[0,1]
	if (Cumulative > SMALL_NUMBER)
		for (double& K : Knots) K /= Cumulative;

	return Knots;
}

TArray<FVector> UVexKitNodeSplineBasis::ReparameterizeCurve(const TArray<FVector>& Points, const TArray<double>& OldKnots, const TArray<double>& NewKnots)
{
	// 重参数化不改变点位置，只改变参数分布
	// 对于polyline，这实际上是重采样操作
	TArray<FVector> Result;
	if (Points.Num() < 2 || OldKnots.Num() != Points.Num() || NewKnots.Num() < 2) return Points;

	for (int32 I = 0; I < NewKnots.Num(); I++)
	{
		double U = NewKnots[I];
		// 在旧参数化中找到对应位置
		int32 SegIdx = 0;
		for (int32 J = 1; J < OldKnots.Num(); J++)
		{
			if (OldKnots[J] >= U - SMALL_NUMBER) { SegIdx = J - 1; break; }
			if (J == OldKnots.Num() - 1) SegIdx = J - 1;
		}
		double SegLen = OldKnots[SegIdx + 1] - OldKnots[SegIdx];
		double T = SegLen > SMALL_NUMBER ? (U - OldKnots[SegIdx]) / SegLen : 0.0;
		T = FMath::Clamp(T, 0.0, 1.0);
		Result.Add(FMath::Lerp(Points[SegIdx], Points[FMath::Min(SegIdx + 1, Points.Num() - 1)], T));
	}

	return Result;
}

bool UVexKitNodeSplineBasis::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeSplineBasisParameter>();

	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if (!ParseGroup(Param.Group, GroupPatternDatas, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = GroupPatternDatas;

	if (!Param.bEditUBasis || Param.UParameterization == EVexKit_Parameterization::UNCHANGED)
	{
		Ctx.Commit(); InNode.FetchLog(Ctx); InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs; return true;
	}

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, VCI.SourceElem);
		if (PrimType != EVexKit_PrimitiveType::POLYLINE && PrimType != EVexKit_PrimitiveType::POLYGON && PrimType != EVexKit_PrimitiveType::BEZIER) return;

		TArray<int64> PrimPointIndices = GetPrimPoints(VCI, VCI.SourceElem);
		TArray<FVector> PrimPoints = GetP_Batch(VCI, PrimPointIndices);
		if (PrimType == EVexKit_PrimitiveType::BEZIER)
		{
			int64 Order = GetPrimAttrib<int64>(VCI, TEXT("order"), VCI.SourceElem);
			PrimPoints = FVexKit_Bezier(PrimPoints, Order).ToPolyline(20);
		}
		bool bClosed = (PrimType == EVexKit_PrimitiveType::POLYGON);

		// 计算新的节点序列
		TArray<double> OldKnots = ComputeKnots(PrimPoints, EVexKit_Parameterization::CHORD_LENGTH);
		TArray<double> NewKnots = ComputeKnots(PrimPoints, Param.UParameterization);

		// 应用映射变换
		for (double& K : NewKnots)
		{
			K = Param.UOrigin + K * Param.ULength * Param.UScale;
		}

		// 归一化
		if (NewKnots.Num() > 1)
		{
			double Min = NewKnots[0], Max = NewKnots.Last();
			if (Max - Min > SMALL_NUMBER)
				for (double& K : NewKnots) K = (K - Min) / (Max - Min);
		}

		// 存储参数化属性（u属性）
		if (GetPointAttribType(VCI, TEXT("u")).Type == EVexKit_VarType::VOID) AddAttrib<double>(VCI, EVexKit_AttribOwner::POINT, TEXT("u"), 0.0);
		
		for (int32 I = 0; I < PrimPointIndices.Num() && I < NewKnots.Num(); I++)
			SetPointAttrib(VCI, TEXT("u"), PrimPointIndices[I], NewKnots[I]);
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
