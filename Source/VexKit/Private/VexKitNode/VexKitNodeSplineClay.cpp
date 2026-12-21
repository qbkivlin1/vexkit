#include "VexKitNode/VexKitNodeSplineClay.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"
#include "Utils/VexKitBezier.h"

double UVexKitNodeSplineClay::ComputeWeight(double PointU, double TargetU, double Bias, double Sharpness)
{
	double Dist = FMath::Abs(PointU - TargetU);
	double Falloff = FMath::Max(0.001, 1.0 - Sharpness);
	double Weight = FMath::Exp(-Dist * Dist / (2.0 * Falloff * Falloff));
	
	// 应用Bias（偏向左侧或右侧）
	if (PointU < TargetU) Weight *= (1.0 - Bias) * 2.0;
	else Weight *= Bias * 2.0;
	
	return FMath::Clamp(Weight, 0.0, 1.0);
}

FVector UVexKitNodeSplineClay::GetPointAtU(const TArray<FVector>& Points, double U, bool bClosed)
{
	if (Points.Num() == 0) return FVector::ZeroVector;
	if (Points.Num() == 1) return Points[0];
	
	TArray<double> ArcLengths; ArcLengths.Add(0.0);
	const int32 NumSegments = bClosed ? Points.Num() : Points.Num() - 1;
	double TotalLength = 0.0;
	for (int32 I = 0; I < NumSegments; I++) { TotalLength += FVector::Dist(Points[I], Points[(I + 1) % Points.Num()]); ArcLengths.Add(TotalLength); }
	if (TotalLength <= 0.0) return Points[0];
	
	const double TargetLength = FMath::Clamp(U, 0.0, 1.0) * TotalLength;
	int32 SegmentIndex = 0;
	for (int32 I = 1; I < ArcLengths.Num(); I++) { if (ArcLengths[I] >= TargetLength - SMALL_NUMBER) { SegmentIndex = I - 1; break; } }
	const double SegmentLength = ArcLengths[SegmentIndex + 1] - ArcLengths[SegmentIndex];
	const double T = SegmentLength > SMALL_NUMBER ? (TargetLength - ArcLengths[SegmentIndex]) / SegmentLength : 0.0;
	return FMath::Lerp(Points[SegmentIndex], Points[(SegmentIndex + 1) % Points.Num()], T);
}

FVector UVexKitNodeSplineClay::GetNormalAtU(const TArray<FVector>& Points, double U, bool bClosed)
{
	if (Points.Num() < 2) return FVector::UpVector;
	
	TArray<double> ArcLengths; ArcLengths.Add(0.0);
	const int32 NumSegments = bClosed ? Points.Num() : Points.Num() - 1;
	double TotalLength = 0.0;
	for (int32 I = 0; I < NumSegments; I++) { TotalLength += FVector::Dist(Points[I], Points[(I + 1) % Points.Num()]); ArcLengths.Add(TotalLength); }
	if (TotalLength <= 0.0) return FVector::UpVector;
	
	const double TargetLength = FMath::Clamp(U, 0.0, 1.0) * TotalLength;
	int32 SegmentIndex = 0;
	for (int32 I = 1; I < ArcLengths.Num(); I++) { if (ArcLengths[I] >= TargetLength - SMALL_NUMBER) { SegmentIndex = I - 1; break; } }
	
	FVector Tangent = (Points[(SegmentIndex + 1) % Points.Num()] - Points[SegmentIndex]).GetSafeNormal();
	FVector Up = FVector::UpVector;
	if (FMath::Abs(Tangent | Up) > 0.99) Up = FVector::RightVector;
	return (Tangent ^ Up).GetSafeNormal();
}

bool UVexKitNodeSplineClay::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeSplineClayParameter>();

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
		
		// 对于Bezier曲线，将控制点转换为采样点用于计算U值和变形参考
		TArray<FVector> SampledPoints = PrimPoints;
		if (PrimType == EVexKit_PrimitiveType::BEZIER)
		{
			int64 Order = GetPrimAttrib<int64>(VCI, TEXT("order"), VCI.SourceElem);
			SampledPoints = FVexKit_Bezier(PrimPoints, Order).ToPolyline(20);
		}

		if (PrimPoints.Num() < 2) return;

		// 计算每个点的U值（基于控制点）
		TArray<double> PointUs;
		TArray<double> ArcLengths; ArcLengths.Add(0.0);
		double TotalLength = 0.0;
		for (int32 I = 0; I < PrimPoints.Num() - 1; I++)
		{
			TotalLength += FVector::Dist(PrimPoints[I], PrimPoints[I + 1]);
			ArcLengths.Add(TotalLength);
		}
		for (int32 I = 0; I < PrimPoints.Num(); I++)
			PointUs.Add(TotalLength > 0.0 ? ArcLengths[I] / TotalLength : 0.0);

		// 计算变形目标点（使用采样点以获得更精确的曲线位置）
		FVector ClayPoint = GetPointAtU(SampledPoints, Param.U, bClosed);
		FVector ClayNormal = GetNormalAtU(SampledPoints, Param.U, bClosed);

		// 计算变形向量
		FVector Displacement = FVector::ZeroVector;
		FTransform Transform = FTransform::Identity;

		switch (Param.Mode)
		{
		case EVexKit_ClayMode::VECTOR:
			Displacement = (Param.bAlongNormal ? ClayNormal : Param.Direction.GetSafeNormal()) * Param.Distance;
			break;
		case EVexKit_ClayMode::POINT:
			Displacement = Param.TargetPoint - ClayPoint;
			break;
		case EVexKit_ClayMode::MATRIX:
			Transform.SetTranslation(Param.Translate);
			Transform.SetRotation(Param.Rotate.Quaternion());
			Transform.SetScale3D(Param.Scale);
			break;
		default:
			break;
		}

		// 应用变形
		for (int32 I = 0; I < PrimPoints.Num(); I++)
		{
			double Weight = Param.bEditU ? ComputeWeight(PointUs[I], Param.U, Param.UBias, Param.USharpness) : 1.0;
			
			if (Param.Mode == EVexKit_ClayMode::MATRIX)
			{
				FVector LocalPos = PrimPoints[I] - ClayPoint;
				FVector TransformedPos = Transform.TransformPosition(LocalPos) + ClayPoint;
				PrimPoints[I] = FMath::Lerp(PrimPoints[I], TransformedPos, Weight);
			}
			else
			{
				PrimPoints[I] = PrimPoints[I] + Displacement * Weight;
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
