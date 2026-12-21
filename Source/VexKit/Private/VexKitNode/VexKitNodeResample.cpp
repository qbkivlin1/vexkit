// Fill out your copyright notice in the Description page of Project Settings.

#include "VexKitNode/VexKitNodeResample.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"
#include "Utils/VexKitBezier.h"

double UVexKitNodeResample::CalculateCurveLength(const TArray<FVector>& Points, bool bClosed, EVexKitResampleMeasure Measure)
{
	if (Points.Num() < 2) return 0.0;
	double TotalLength = 0.0;
	const int32 NumSegments = bClosed ? Points.Num() : Points.Num() - 1;
	for (int32 I = 0; I < NumSegments; I++)
		TotalLength += FVector::Dist(Points[I], Points[(I + 1) % Points.Num()]);
	return TotalLength;
}

TArray<FVector> UVexKitNodeResample::ResampleByLength(const TArray<FVector>& Points, double MaxLength, bool bClosed, const FVexKitNodeResampleParameter& Param)
{
	TArray<FVector> Result;
	if (Points.Num() < 2 || MaxLength <= 0.0) return Points;
	const int32 NumSegments = bClosed ? Points.Num() : Points.Num() - 1;
	for (int32 I = 0; I < NumSegments; I++)
	{
		const FVector& Start = Points[I];
		const FVector& End = Points[(I + 1) % Points.Num()];
		const double SegmentLength = FVector::Dist(Start, End);
		const int32 NumSubdivisions = FMath::Max(1, FMath::CeilToInt(SegmentLength / MaxLength));
		if (I == 0 || !bClosed || I < NumSegments - 1) Result.Add(Start);
		for (int32 J = 1; J < NumSubdivisions; J++)
			Result.Add(FMath::Lerp(Start, End, static_cast<double>(J) / NumSubdivisions));
	}
	if (!bClosed && Points.Num() > 0 && Param.bMaintainLastVertex) Result.Add(Points.Last());
	return Result;
}

TArray<FVector> UVexKitNodeResample::ResampleBySegments(const TArray<FVector>& Points, int32 Segments, bool bClosed, const FVexKitNodeResampleParameter& Param)
{
	TArray<FVector> Result;
	if (Points.Num() < 2 || Segments < 1) return Points;
	TArray<double> ArcLengths; ArcLengths.Add(0.0);
	const int32 NumSegments = bClosed ? Points.Num() : Points.Num() - 1;
	double TotalLength = 0.0;
	for (int32 I = 0; I < NumSegments; I++)
	{
		TotalLength += FVector::Dist(Points[I], Points[(I + 1) % Points.Num()]);
		ArcLengths.Add(TotalLength);
	}
	if (TotalLength <= 0.0) return Points;
	const int32 NumSamples = bClosed ? Segments : Segments + 1;
	const double Step = TotalLength / Segments;
	for (int32 I = 0; I < NumSamples; I++)
	{
		const double TargetLength = I * Step;
		int32 SegmentIndex = 0;
		for (int32 J = 1; J < ArcLengths.Num(); J++)
			if (ArcLengths[J] >= TargetLength) { SegmentIndex = J - 1; break; }
		const double SegmentStart = ArcLengths[SegmentIndex];
		const double SegmentEnd = ArcLengths[SegmentIndex + 1];
		const double SegmentLength = SegmentEnd - SegmentStart;
		double T = SegmentLength > SMALL_NUMBER ? (TargetLength - SegmentStart) / SegmentLength : 0.0;
		Result.Add(FMath::Lerp(Points[SegmentIndex], Points[(SegmentIndex + 1) % Points.Num()], T));
	}
	if (!bClosed && Param.bMaintainLastVertex && Result.Num() > 0) Result.Last() = Points.Last();
	return Result;
}

bool UVexKitNodeResample::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const FVexKitNodeResampleParameter& Param = InNode.Parameter.Get<FVexKitNodeResampleParameter>();

	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if (!ParseGroup(Param.Group, GroupPatternDatas, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = GroupPatternDatas;

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		const int64 PrimIndex = VCI.SourceElem;
		const EVexKit_PrimitiveType PrimType = GetPrimType(VCI, PrimIndex);

		// 检查是否为有效的曲线类型
		const bool bIsCurve = PrimType == EVexKit_PrimitiveType::POLYLINE || PrimType == EVexKit_PrimitiveType::BEZIER;
		const bool bTreatAsPolygon = Param.TreatPolygonsAs != EVexKitResampleTreatPolygonsAs::STRAIGHT_EDGES && PrimType == EVexKit_PrimitiveType::POLYGON;
		if (!bIsCurve && !bTreatAsPolygon) return;

		TArray<int64> PrimPointIndices = GetPrimPoints(VCI, PrimIndex);
		TArray<FVector> PrimPoints = GetP_Batch(VCI, PrimPointIndices);
		const bool bClosed = (PrimType == EVexKit_PrimitiveType::POLYGON) || (PrimPoints.Num() > 2 && PrimPoints[0].Equals(PrimPoints.Last(), SMALL_NUMBER));

		// Bezier转折线
		TArray<FVector> PointsToResample;
		if (PrimType == EVexKit_PrimitiveType::BEZIER)
		{
			int64 Order = GetPrimAttrib<int64>(VCI, TEXT("order"), PrimIndex);
			FVexKit_Bezier Bezier(PrimPoints, Order);
			int32 SamplesPerSegment = Param.bMaxSegments ? Param.Segments : FMath::Max(10, FMath::CeilToInt(Bezier.ComputeArcLength() / FMath::Max(1.0, Param.Length)));
			PointsToResample = Bezier.ToPolyline(SamplesPerSegment);
		}
		else PointsToResample = PrimPoints;

		// 重采样
		TArray<FVector> NewPoints;
		if (Param.bMaxSegments)
			NewPoints = ResampleBySegments(PointsToResample, Param.Segments, bClosed, Param);
		else if (Param.bMaxSegmentLength)
			NewPoints = ResampleByLength(PointsToResample, Param.Length, bClosed, Param);
		else
			NewPoints = PointsToResample;

		if (NewPoints.Num())
		{
			RemovePrim(VCI, PrimIndex);
			if (Param.bCreateOnlyPoints)
			{
				for (const FVector& Pos : NewPoints) AddPoint(VCI, Pos);
			}
			else
			{
				TArray<int64> NewPointIndices;
				NewPointIndices.Reserve(NewPoints.Num());
				for (const FVector& Pos : NewPoints) NewPointIndices.Add(AddPoint(VCI, Pos));
				if (bClosed && PrimType == EVexKit_PrimitiveType::POLYLINE) NewPointIndices.Add(NewPointIndices[0]);
				AddPrim(VCI, PrimType, NewPointIndices);
			}
		}
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
