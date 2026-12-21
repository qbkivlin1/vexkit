#include "VexKitNode/VexKitNodeSplineCurveClay.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"
#include "Utils/VexKitBezier.h"

double UVexKitNodeSplineCurveClay::ComputeFalloff(double PointU, double TargetU, double FalloffRadius)
{
	if (FalloffRadius <= SMALL_NUMBER) return (FMath::Abs(PointU - TargetU) < SMALL_NUMBER) ? 1.0 : 0.0;
	double Dist = FMath::Abs(PointU - TargetU);
	if (Dist > FalloffRadius) return 0.0;
	// 平滑衰减
	double T = Dist / FalloffRadius;
	return FMath::Cos(T * PI * 0.5);
}

FVector UVexKitNodeSplineCurveClay::GetTangentAtIndex(const TArray<FVector>& Points, int32 Index, bool bClosed)
{
	if (Points.Num() < 2) return FVector::ForwardVector;
	int32 Prev = bClosed ? (Index - 1 + Points.Num()) % Points.Num() : FMath::Max(0, Index - 1);
	int32 Next = bClosed ? (Index + 1) % Points.Num() : FMath::Min(Points.Num() - 1, Index + 1);
	return (Points[Next] - Points[Prev]).GetSafeNormal();
}

FVector UVexKitNodeSplineCurveClay::GetNormalAtIndex(const TArray<FVector>& Points, int32 Index, bool bClosed)
{
	FVector Tangent = GetTangentAtIndex(Points, Index, bClosed);
	FVector Up = FVector::UpVector;
	if (FMath::Abs(Tangent | Up) > 0.99) Up = FVector::RightVector;
	return (Tangent ^ Up).GetSafeNormal();
}

bool UVexKitNodeSplineCurveClay::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeSplineCurveClayParameter>();

	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if (!ParseGroup(Param.Group, GroupPatternDatas, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = GroupPatternDatas;

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, VCI.SourceElem);
		if (PrimType != EVexKit_PrimitiveType::POLYLINE && PrimType != EVexKit_PrimitiveType::POLYGON && PrimType != EVexKit_PrimitiveType::BEZIER) return;

		TArray<int64> PrimPointIndices = GetPrimPoints(VCI, VCI.SourceElem);
		TArray<FVector> PrimPoints = GetP_Batch(VCI, PrimPointIndices);
		bool bClosed = (PrimType == EVexKit_PrimitiveType::POLYGON);
		
		// 对于Bezier曲线，将控制点转换为采样点
		TArray<FVector> SampledPoints = PrimPoints;
		if (PrimType == EVexKit_PrimitiveType::BEZIER)
		{
			int64 Order = GetPrimAttrib<int64>(VCI, TEXT("order"), VCI.SourceElem);
			SampledPoints = FVexKit_Bezier(PrimPoints, Order).ToPolyline(20);
		}

		if (PrimPoints.Num() < 2) return;

		// 计算每个点的U值
		TArray<double> PointUs;
		TArray<double> ArcLengths; ArcLengths.Add(0.0);
		double TotalLength = 0.0;
		const int32 NumSegs = bClosed ? PrimPoints.Num() : PrimPoints.Num() - 1;
		for (int32 I = 0; I < NumSegs; I++)
		{
			TotalLength += FVector::Dist(PrimPoints[I], PrimPoints[(I + 1) % PrimPoints.Num()]);
			ArcLengths.Add(TotalLength);
		}
		for (int32 I = 0; I < PrimPoints.Num(); I++)
			PointUs.Add(TotalLength > 0.0 ? ArcLengths[FMath::Min(I, ArcLengths.Num() - 1)] / TotalLength : 0.0);

		// 找到目标U对应的中心点
		int32 CenterIdx = 0;
		double MinDist = TNumericLimits<double>::Max();
		for (int32 I = 0; I < PointUs.Num(); I++)
		{
			double D = FMath::Abs(PointUs[I] - Param.U);
			if (D < MinDist) { MinDist = D; CenterIdx = I; }
		}
		FVector CenterPoint = PrimPoints[CenterIdx];

		// 应用变形
		switch (Param.Mode)
		{
		case EVexKit_CurveClayMode::TRANSLATE:
		{
			for (int32 I = 0; I < PrimPoints.Num(); I++)
			{
				double Weight = ComputeFalloff(PointUs[I], Param.U, Param.Falloff);
				FVector Offset = Param.bAlongNormal ? GetNormalAtIndex(PrimPoints, I, bClosed) * Param.Offset.Size() : Param.Offset;
				PrimPoints[I] += Offset * Weight;
			}
			break;
		}
		case EVexKit_CurveClayMode::SCALE:
		{
			for (int32 I = 0; I < PrimPoints.Num(); I++)
			{
				double Weight = ComputeFalloff(PointUs[I], Param.U, Param.Falloff);
				FVector Dir = (PrimPoints[I] - CenterPoint);
				PrimPoints[I] = CenterPoint + Dir * FMath::Lerp(1.0, Param.ScaleFactor, Weight);
			}
			break;
		}
		case EVexKit_CurveClayMode::ROTATE:
		{
			FVector Axis = GetTangentAtIndex(PrimPoints, CenterIdx, bClosed);
			for (int32 I = 0; I < PrimPoints.Num(); I++)
			{
				double Weight = ComputeFalloff(PointUs[I], Param.U, Param.Falloff);
				FVector Dir = PrimPoints[I] - CenterPoint;
				FQuat Rot = FQuat(Axis, FMath::DegreesToRadians(Param.RotateAngle * Weight));
				PrimPoints[I] = CenterPoint + Rot.RotateVector(Dir);
			}
			break;
		}
		case EVexKit_CurveClayMode::SMOOTH:
		{
			for (int32 Iter = 0; Iter < Param.Iterations; Iter++)
			{
				TArray<FVector> Smoothed = PrimPoints;
				for (int32 I = 0; I < PrimPoints.Num(); I++)
				{
					double Weight = ComputeFalloff(PointUs[I], Param.U, Param.Falloff) * Param.Strength;
					if (Weight < SMALL_NUMBER) continue;
					int32 Prev = bClosed ? (I - 1 + PrimPoints.Num()) % PrimPoints.Num() : FMath::Max(0, I - 1);
					int32 Next = bClosed ? (I + 1) % PrimPoints.Num() : FMath::Min(PrimPoints.Num() - 1, I + 1);
					FVector Avg = (PrimPoints[Prev] + PrimPoints[Next]) * 0.5;
					Smoothed[I] = FMath::Lerp(PrimPoints[I], Avg, Weight);
				}
				PrimPoints = Smoothed;
			}
			break;
		}
		case EVexKit_CurveClayMode::SHARPEN:
		{
			for (int32 Iter = 0; Iter < Param.Iterations; Iter++)
			{
				TArray<FVector> Sharpened = PrimPoints;
				for (int32 I = 0; I < PrimPoints.Num(); I++)
				{
					double Weight = ComputeFalloff(PointUs[I], Param.U, Param.Falloff) * Param.Strength;
					if (Weight < SMALL_NUMBER) continue;
					int32 Prev = bClosed ? (I - 1 + PrimPoints.Num()) % PrimPoints.Num() : FMath::Max(0, I - 1);
					int32 Next = bClosed ? (I + 1) % PrimPoints.Num() : FMath::Min(PrimPoints.Num() - 1, I + 1);
					FVector Avg = (PrimPoints[Prev] + PrimPoints[Next]) * 0.5;
					FVector Delta = PrimPoints[I] - Avg;
					Sharpened[I] = PrimPoints[I] + Delta * Weight;
				}
				PrimPoints = Sharpened;
			}
			break;
		}
		}

		// 更新点位置
		for (int32 I = 0; I < PrimPointIndices.Num() && I < PrimPoints.Num(); I++)
			SetP(VCI, PrimPointIndices[I], PrimPoints[I]);
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
