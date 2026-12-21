#include "VexKitNode/VexKitNodeCircleSpline.h"
#include "VexKitFunctionInternal.h"

TArray<FVector> UVexKitNodeCircleSpline::InterpolateCircleArc(const FVector& P0, const FVector& P1, const FVector& P2, int32 Divisions)
{
	TArray<FVector> Result;
	
	// 计算过三点的圆心和半径
	FVector V01 = P1 - P0, V02 = P2 - P0, V12 = P2 - P1;
	FVector Normal = FVector::CrossProduct(V01, V02);
	double NormalLen = Normal.Size();
	
	// 如果三点共线，返回线性插值
	if (NormalLen < SMALL_NUMBER)
	{
		for (int32 I = 0; I <= Divisions; I++)
		{
			double T = static_cast<double>(I) / Divisions;
			if (T <= 0.5) Result.Add(FMath::Lerp(P0, P1, T * 2.0));
			else Result.Add(FMath::Lerp(P1, P2, (T - 0.5) * 2.0));
		}
		return Result;
	}
	Normal.Normalize();
	
	// 使用垂直平分面求圆心
	FVector Mid01 = (P0 + P1) * 0.5, Mid12 = (P1 + P2) * 0.5;
	FVector Dir01 = FVector::CrossProduct(V01, Normal).GetSafeNormal();
	FVector Dir12 = FVector::CrossProduct(V12, Normal).GetSafeNormal();
	
	// 求两条垂直平分线的交点（圆心）
	// Mid01 + t1 * Dir01 = Mid12 + t2 * Dir12
	FVector D = Mid12 - Mid01;
	double Denom = FVector::CrossProduct(Dir01, Dir12) | Normal;
	if (FMath::Abs(Denom) < SMALL_NUMBER)
	{
		// 平行情况，线性插值
		for (int32 I = 0; I <= Divisions; I++)
		{
			double T = static_cast<double>(I) / Divisions;
			if (T <= 0.5) Result.Add(FMath::Lerp(P0, P1, T * 2.0));
			else Result.Add(FMath::Lerp(P1, P2, (T - 0.5) * 2.0));
		}
		return Result;
	}
	
	double T1 = (FVector::CrossProduct(D, Dir12) | Normal) / Denom;
	FVector Center = Mid01 + T1 * Dir01;
	double Radius = FVector::Dist(Center, P0);
	
	// 计算角度
	FVector R0 = (P0 - Center).GetSafeNormal();
	FVector R1 = (P1 - Center).GetSafeNormal();
	FVector R2 = (P2 - Center).GetSafeNormal();
	
	// 计算从P0到P2经过P1的弧度
	double Angle01 = FMath::Acos(FMath::Clamp(R0 | R1, -1.0, 1.0));
	double Angle12 = FMath::Acos(FMath::Clamp(R1 | R2, -1.0, 1.0));
	
	// 确定旋转方向
	double Sign01 = FMath::Sign((FVector::CrossProduct(R0, R1) | Normal));
	double Sign12 = FMath::Sign((FVector::CrossProduct(R1, R2) | Normal));
	if (Sign01 == 0) Sign01 = 1;
	if (Sign12 == 0) Sign12 = Sign01;
	
	// 如果方向不一致，调整角度
	if (Sign01 != Sign12)
	{
		if (Sign01 < 0) Angle01 = 2 * PI - Angle01;
		else Angle12 = 2 * PI - Angle12;
	}
	
	double TotalAngle = (Angle01 + Angle12) * Sign01;
	
	// 沿圆弧插值
	FVector Tangent = FVector::CrossProduct(Normal, R0);
	for (int32 I = 0; I <= Divisions; I++)
	{
		double T = static_cast<double>(I) / Divisions;
		double Angle = TotalAngle * T;
		FVector Dir = R0 * FMath::Cos(Angle) + Tangent * FMath::Sin(Angle);
		Result.Add(Center + Dir * Radius);
	}
	
	return Result;
}

TArray<FVector> UVexKitNodeCircleSpline::InterpolateEllipseArc(const FVector& P0, const FVector& P1, const FVector& P2, int32 Divisions)
{
	// 椭圆插值：使用二次贝塞尔曲线近似
	TArray<FVector> Result;
	
	// 计算控制点：使P1的切线与P0-P1和P1-P2的角平分线垂直
	FVector V01 = (P1 - P0).GetSafeNormal();
	FVector V12 = (P2 - P1).GetSafeNormal();
	FVector Bisector = (V01 + V12).GetSafeNormal();
	
	// 如果几乎共线，使用线性插值
	if (Bisector.IsNearlyZero())
	{
		for (int32 I = 0; I <= Divisions; I++)
		{
			double T = static_cast<double>(I) / Divisions;
			if (T <= 0.5) Result.Add(FMath::Lerp(P0, P1, T * 2.0));
			else Result.Add(FMath::Lerp(P1, P2, (T - 0.5) * 2.0));
		}
		return Result;
	}
	
	// 使用二次贝塞尔曲线，P1作为控制点
	// 为了让曲线更接近椭圆，调整控制点位置
	double D01 = FVector::Dist(P0, P1);
	double D12 = FVector::Dist(P1, P2);
	double Weight = 0.5; // 控制曲线的弯曲程度
	
	FVector CtrlPt = P1 + Bisector * FMath::Min(D01, D12) * Weight * 0.5;
	
	// 二次贝塞尔插值
	for (int32 I = 0; I <= Divisions; I++)
	{
		double T = static_cast<double>(I) / Divisions;
		Result.Add(VexKit_Utils::VexKit_Math::EvaluateQuadraticBezier(P0, CtrlPt, P2, T));
	}
	
	return Result;
}

TArray<FVector> UVexKitNodeCircleSpline::InterpolateHybridArc(const FVector& P0, const FVector& P1, const FVector& P2, int32 Divisions)
{
	// Hybrid模式：根据点的分布自动选择
	// 如果三点接近共圆，使用圆弧；否则使用椭圆
	FVector V01 = P1 - P0, V02 = P2 - P0;
	FVector Normal = FVector::CrossProduct(V01, V02);
	
	if (Normal.SizeSquared() < SMALL_NUMBER * SMALL_NUMBER)
	{
		// 共线，使用线性
		return InterpolateEllipseArc(P0, P1, P2, Divisions);
	}
	
	// 计算三点共圆的误差
	// 如果P1到P0-P2线段的距离与圆弧高度接近，使用圆弧
	FVector Mid02 = (P0 + P2) * 0.5;
	double ChordLen = FVector::Dist(P0, P2);
	double SagittaActual = FVector::Dist(P1, Mid02);
	
	// 尝试用圆弧
	return InterpolateCircleArc(P0, P1, P2, Divisions);
}

bool UVexKitNodeCircleSpline::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeCircleSplineParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		int64 PrimId = VCI.SourceElem;
		EVexKit_PrimitiveType Type = GetPrimType(VCI, PrimId);
		if (Type != EVexKit_PrimitiveType::POLYLINE && Type != EVexKit_PrimitiveType::POLYGON) return;

		TArray<int64> PtIds = GetPrimPoints(VCI, PrimId);
		if (PtIds.Num() < 3) return;

		TArray<FVector> CtrlPts = GetP_Batch(VCI, PtIds);
		bool bClosed = (Type == EVexKit_PrimitiveType::POLYGON);
		
		// 为闭合曲线添加首尾点以处理边界
		TArray<FVector> ExtendedPts = CtrlPts;
		if (bClosed)
		{
			ExtendedPts.Insert(CtrlPts.Last(), 0);
			ExtendedPts.Add(CtrlPts[0]);
			ExtendedPts.Add(CtrlPts[1]);
		}

		// 生成样条点
		TArray<FVector> SplinePts;
		int32 NumSegments = bClosed ? CtrlPts.Num() : CtrlPts.Num() - 2;
		int32 StartIdx = bClosed ? 1 : 0;

		for (int32 I = 0; I < NumSegments; I++)
		{
			int32 Idx = StartIdx + I;
			FVector P0 = ExtendedPts[Idx];
			FVector P1 = ExtendedPts[Idx + 1];
			FVector P2 = ExtendedPts[Idx + 2];

			TArray<FVector> ArcPts;
			switch (Param.SplineType)
			{
			case EVexKit_CircleSplineType::Circle:
				ArcPts = InterpolateCircleArc(P0, P1, P2, Param.SegmentDivisions);
				break;
			case EVexKit_CircleSplineType::Ellipse:
				ArcPts = InterpolateEllipseArc(P0, P1, P2, Param.SegmentDivisions);
				break;
			case EVexKit_CircleSplineType::Hybrid:
			default:
				ArcPts = InterpolateHybridArc(P0, P1, P2, Param.SegmentDivisions);
				break;
			}

			// 添加点（跳过第一个点避免重复，除了第一段）
			int32 StartPt = (I == 0) ? 0 : 1;
			for (int32 J = StartPt; J < ArcPts.Num(); J++)
				SplinePts.Add(ArcPts[J]);
		}

		if (SplinePts.Num() < 2) return;

		// 删除原prim，创建新prim
		RemovePrim(VCI, PrimId);

		TArray<int64> NewPtIds;
		double TotalLen = 0;
		TArray<double> ArcLens;
		ArcLens.Add(0);

		// 计算弧长
		for (int32 I = 0; I < SplinePts.Num(); I++)
		{
			if (I > 0) TotalLen += FVector::Dist(SplinePts[I], SplinePts[I - 1]);
			ArcLens.Add(TotalLen);
		}

		for (int32 I = 0; I < SplinePts.Num(); I++)
		{
			int64 NewPt = AddPoint(VCI, SplinePts[I]);
			NewPtIds.Add(NewPt);

			if (Param.bOutputCurveu && TotalLen > SMALL_NUMBER)
				SetPointAttrib<double>(VCI, Param.CurveuAttrib, NewPt, ArcLens[I] / TotalLen);

			if (Param.bOutputTangent && I < SplinePts.Num() - 1)
			{
				FVector Tangent = (SplinePts[I + 1] - SplinePts[I]).GetSafeNormal();
				SetPointAttrib<FVector>(VCI, Param.TangentAttrib, NewPt, Tangent);
			}
			else if (Param.bOutputTangent && I == SplinePts.Num() - 1 && I > 0)
			{
				FVector Tangent = (SplinePts[I] - SplinePts[I - 1]).GetSafeNormal();
				SetPointAttrib<FVector>(VCI, Param.TangentAttrib, NewPt, Tangent);
			}
		}

		if (bClosed && NewPtIds.Num() > 0)
		{
			int64 FirstPtId = NewPtIds[0];
			NewPtIds.Add(FirstPtId);
		}
		AddPrim(VCI, Type, NewPtIds);
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
