#include "Utils/VexKitBezier.h"

UE_DISABLE_OPTIMIZATION
namespace VexKit_Utils
{

// ========== 高斯-勒让德积分节点和权重 (5点) ==========
static const double GaussNodes5[] = { -0.9061798459, -0.5384693101, 0.0, 0.5384693101, 0.9061798459 };
static const double GaussWeights5[] = { 0.2369268851, 0.4786286705, 0.5688888889, 0.4786286705, 0.2369268851 };

// ========== 构造 ==========
FVexKit_Bezier::FVexKit_Bezier(const TArray<FVector>& InControlPoints, int64 InOrder)
	: ControlPoints(InControlPoints), Order(FMath::Max<int64>(1, InOrder))
{
}

// ========== 基础查询 ==========
int32 FVexKit_Bezier::GetNumSegments() const
{
	if (ControlPoints.Num() < 2 || Order < 1) return 0;
	const int32 PointsPerSeg = GetPointsPerSegment();
	if (ControlPoints.Num() <= PointsPerSeg) return 1;
	// 多段: 每段共享端点, 步长为Order
	return (ControlPoints.Num() - 1) / static_cast<int32>(Order);
}

TArray<FVector> FVexKit_Bezier::GetSegmentControlPoints(int32 SegmentIndex) const
{
	TArray<FVector> Result;
	if (!IsValid() || SegmentIndex < 0 || SegmentIndex >= GetNumSegments()) return Result;
	
	const int32 PointsPerSeg = GetPointsPerSegment();
	const int32 StartIdx = SegmentIndex * static_cast<int32>(Order);
	
	for (int32 I = 0; I < PointsPerSeg && StartIdx + I < ControlPoints.Num(); I++)
		Result.Add(ControlPoints[StartIdx + I]);
	
	// 如果点数不足，用最后一个点填充
	while (Result.Num() < PointsPerSeg && Result.Num() > 0)
		Result.Add(Result.Last());
	
	return Result;
}

// ========== 单段Bezier求值 (De Casteljau) ==========
FVector FVexKit_Bezier::EvaluateSingleSegment(const TArray<FVector>& SegmentPoints, double T)
{
	if (SegmentPoints.Num() == 0) return FVector::ZeroVector;
	if (SegmentPoints.Num() == 1) return SegmentPoints[0];
	
	TArray<FVector> Points = SegmentPoints;
	for (int32 R = 1; R < Points.Num(); R++)
		for (int32 I = 0; I < Points.Num() - R; I++)
			Points[I] = FMath::Lerp(Points[I], Points[I + 1], T);
	return Points[0];
}

// ========== 单段Bezier求导 ==========
FVector FVexKit_Bezier::EvaluateSingleSegmentDerivative(const TArray<FVector>& SegmentPoints, double T)
{
	if (SegmentPoints.Num() < 2) return FVector::ZeroVector;
	
	// 导数曲线的控制点: n * (P[i+1] - P[i])
	const int32 N = SegmentPoints.Num() - 1;
	TArray<FVector> DerivPoints;
	for (int32 I = 0; I < N; I++)
		DerivPoints.Add(N * (SegmentPoints[I + 1] - SegmentPoints[I]));
	
	return EvaluateSingleSegment(DerivPoints, T);
}

// ========== 单段Bezier二阶导 ==========
FVector FVexKit_Bezier::EvaluateSingleSegmentSecondDerivative(const TArray<FVector>& SegmentPoints, double T)
{
	if (SegmentPoints.Num() < 3) return FVector::ZeroVector;
	
	// 一阶导数控制点
	const int32 N = SegmentPoints.Num() - 1;
	TArray<FVector> D1Points;
	for (int32 I = 0; I < N; I++)
		D1Points.Add(N * (SegmentPoints[I + 1] - SegmentPoints[I]));
	
	// 二阶导数控制点
	const int32 M = D1Points.Num() - 1;
	TArray<FVector> D2Points;
	for (int32 I = 0; I < M; I++)
		D2Points.Add(M * (D1Points[I + 1] - D1Points[I]));
	
	return EvaluateSingleSegment(D2Points, T);
}

// ========== 参数化求值 ==========
FVector FVexKit_Bezier::EvaluateByParam(double T) const
{
	if (!IsValid()) return FVector::ZeroVector;
	T = FMath::Clamp(T, 0.0, 1.0);
	
	const int32 NumSegs = GetNumSegments();
	if (NumSegs == 1)
		return EvaluateSingleSegment(ControlPoints, T);
	
	// 多段曲线: 找到对应的段
	const double ScaledT = T * NumSegs;
	const int32 SegIdx = FMath::Clamp(static_cast<int32>(ScaledT), 0, NumSegs - 1);
	const double LocalT = ScaledT - SegIdx;
	
	return EvaluateSingleSegment(GetSegmentControlPoints(SegIdx), LocalT);
}

FVector FVexKit_Bezier::EvaluateTangentByParam(double T) const
{
	if (!IsValid()) return FVector::ForwardVector;
	T = FMath::Clamp(T, 0.0, 1.0);
	
	const int32 NumSegs = GetNumSegments();
	if (NumSegs == 1)
		return EvaluateSingleSegmentDerivative(ControlPoints, T).GetSafeNormal();
	
	const double ScaledT = T * NumSegs;
	const int32 SegIdx = FMath::Clamp(static_cast<int32>(ScaledT), 0, NumSegs - 1);
	const double LocalT = ScaledT - SegIdx;
	
	return EvaluateSingleSegmentDerivative(GetSegmentControlPoints(SegIdx), LocalT).GetSafeNormal();
}

double FVexKit_Bezier::EvaluateCurvatureByParam(double T) const
{
	if (!IsValid()) return 0.0;
	T = FMath::Clamp(T, 0.0, 1.0);
	
	const int32 NumSegs = GetNumSegments();
	TArray<FVector> SegPoints;
	double LocalT;
	
	if (NumSegs == 1)
	{
		SegPoints = ControlPoints;
		LocalT = T;
	}
	else
	{
		const double ScaledT = T * NumSegs;
		const int32 SegIdx = FMath::Clamp(static_cast<int32>(ScaledT), 0, NumSegs - 1);
		SegPoints = GetSegmentControlPoints(SegIdx);
		LocalT = ScaledT - SegIdx;
	}
	
	// 曲率 = |r' × r''| / |r'|^3
	FVector D1 = EvaluateSingleSegmentDerivative(SegPoints, LocalT);
	FVector D2 = EvaluateSingleSegmentSecondDerivative(SegPoints, LocalT);
	double D1Len = D1.Size();
	if (D1Len < SMALL_NUMBER) return 0.0;
	return FVector::CrossProduct(D1, D2).Size() / (D1Len * D1Len * D1Len);
}

// ========== 高斯-勒让德积分计算弧长 ==========
double FVexKit_Bezier::GaussLegendreArcLength(const TArray<FVector>& SegmentPoints, double T0, double T1, int32 NumPoints)
{
	// 变换到 [-1, 1] 区间
	const double HalfRange = (T1 - T0) * 0.5;
	const double MidPoint = (T1 + T0) * 0.5;
	
	double Sum = 0.0;
	for (int32 I = 0; I < 5; I++)
	{
		const double T = MidPoint + HalfRange * GaussNodes5[I];
		const double Speed = EvaluateSingleSegmentDerivative(SegmentPoints, T).Size();
		Sum += GaussWeights5[I] * Speed;
	}
	return Sum * HalfRange;
}

// ========== 弧长参数化 ==========
double FVexKit_Bezier::ComputeSegmentArcLength(int32 SegmentIndex, int32 NumSamples) const
{
	if (!IsValid() || SegmentIndex < 0 || SegmentIndex >= GetNumSegments()) return 0.0;
	
	TArray<FVector> SegPoints = GetSegmentControlPoints(SegmentIndex);
	
	// 分段高斯积分
	double TotalLength = 0.0;
	const double Step = 1.0 / NumSamples;
	for (int32 I = 0; I < NumSamples; I++)
	{
		const double T0 = I * Step;
		const double T1 = (I + 1) * Step;
		TotalLength += GaussLegendreArcLength(SegPoints, T0, T1);
	}
	return TotalLength;
}

double FVexKit_Bezier::ComputeArcLength(int32 NumSamples) const
{
	if (!IsValid()) return 0.0;
	
	double TotalLength = 0.0;
	const int32 NumSegs = GetNumSegments();
	const int32 SamplesPerSeg = FMath::Max(1, NumSamples / NumSegs);
	
	for (int32 I = 0; I < NumSegs; I++)
		TotalLength += ComputeSegmentArcLength(I, SamplesPerSeg);
	
	return TotalLength;
}

double FVexKit_Bezier::ParamToLength(double T, int32 NumSamples) const
{
	if (!IsValid() || T <= 0.0) return 0.0;
	T = FMath::Clamp(T, 0.0, 1.0);
	
	const int32 NumSegs = GetNumSegments();
	
	if (NumSegs == 1)
	{
		// 单段: 直接积分到T
		const int32 Steps = FMath::Max(1, static_cast<int32>(T * NumSamples));
		double Length = 0.0;
		const double Step = T / Steps;
		for (int32 I = 0; I < Steps; I++)
			Length += GaussLegendreArcLength(ControlPoints, I * Step, (I + 1) * Step);
		return Length;
	}
	
	// 多段: 累加完整段 + 部分段
	const double ScaledT = T * NumSegs;
	const int32 FullSegs = FMath::Min(static_cast<int32>(ScaledT), NumSegs - 1);
	const double LocalT = ScaledT - FullSegs;
	
	double Length = 0.0;
	const int32 SamplesPerSeg = FMath::Max(1, NumSamples / NumSegs);
	
	// 完整段
	for (int32 I = 0; I < FullSegs; I++)
		Length += ComputeSegmentArcLength(I, SamplesPerSeg);
	
	// 部分段
	if (LocalT > 0.0)
	{
		TArray<FVector> SegPoints = GetSegmentControlPoints(FullSegs);
		const int32 Steps = FMath::Max(1, static_cast<int32>(LocalT * SamplesPerSeg));
		const double Step = LocalT / Steps;
		for (int32 I = 0; I < Steps; I++)
			Length += GaussLegendreArcLength(SegPoints, I * Step, (I + 1) * Step);
	}
	
	return Length;
}

double FVexKit_Bezier::LengthToParam(double Length, int32 NumSamples) const
{
	if (!IsValid() || Length <= 0.0) return 0.0;
	
	const double TotalLength = ComputeArcLength(NumSamples);
	if (Length >= TotalLength) return 1.0;
	
	// 二分查找
	double Lo = 0.0, Hi = 1.0;
	for (int32 Iter = 0; Iter < 32; Iter++)
	{
		const double Mid = (Lo + Hi) * 0.5;
		const double MidLen = ParamToLength(Mid, NumSamples / 4);
		if (MidLen < Length)
			Lo = Mid;
		else
			Hi = Mid;
		if (FMath::Abs(Hi - Lo) < 1e-8) break;
	}
	return (Lo + Hi) * 0.5;
}

FVector FVexKit_Bezier::EvaluateByLength(double Length, int32 NumSamples) const
{
	return EvaluateByParam(LengthToParam(Length, NumSamples));
}

FVector FVexKit_Bezier::EvaluateByLengthPercent(double Percent, int32 NumSamples) const
{
	const double TotalLength = ComputeArcLength(NumSamples);
	return EvaluateByLength(Percent * TotalLength, NumSamples);
}

// ========== 最近点查询 ==========
double FVexKit_Bezier::NewtonRaphsonFindParam(const TArray<FVector>& SegmentPoints, const FVector& Target, double InitialGuess, int32 MaxIterations)
{
	double T = FMath::Clamp(InitialGuess, 0.0, 1.0);
	
	for (int32 Iter = 0; Iter < MaxIterations; Iter++)
	{
		FVector P = EvaluateSingleSegment(SegmentPoints, T);
		FVector D1 = EvaluateSingleSegmentDerivative(SegmentPoints, T);
		FVector D2 = EvaluateSingleSegmentSecondDerivative(SegmentPoints, T);
		
		FVector Diff = P - Target;
		double Numerator = Diff.Dot(D1);
		double Denominator = D1.Dot(D1) + Diff.Dot(D2);
		
		if (FMath::Abs(Denominator) < SMALL_NUMBER) break;
		
		double NewT = T - Numerator / Denominator;
		NewT = FMath::Clamp(NewT, 0.0, 1.0);
		
		if (FMath::Abs(NewT - T) < 1e-8) break;
		T = NewT;
	}
	return T;
}

FVector FVexKit_Bezier::FindClosestPoint(const FVector& Target, double& OutParam, double& OutDistance, int32 NumSamples) const
{
	if (!IsValid())
	{
		OutParam = 0.0;
		OutDistance = 0.0;
		return FVector::ZeroVector;
	}
	
	const int32 NumSegs = GetNumSegments();
	double BestT = 0.0;
	double BestDist = MAX_dbl;
	
	// 粗略搜索
	for (int32 I = 0; I <= NumSamples; I++)
	{
		const double T = static_cast<double>(I) / NumSamples;
		const FVector P = EvaluateByParam(T);
		const double Dist = FVector::DistSquared(P, Target);
		if (Dist < BestDist)
		{
			BestDist = Dist;
			BestT = T;
		}
	}
	
	// 牛顿迭代精细化
	if (NumSegs == 1)
	{
		BestT = NewtonRaphsonFindParam(ControlPoints, Target, BestT);
	}
	else
	{
		const double ScaledT = BestT * NumSegs;
		const int32 SegIdx = FMath::Clamp(static_cast<int32>(ScaledT), 0, NumSegs - 1);
		const double LocalT = ScaledT - SegIdx;
		
		TArray<FVector> SegPoints = GetSegmentControlPoints(SegIdx);
		double RefinedLocalT = NewtonRaphsonFindParam(SegPoints, Target, LocalT);
		BestT = (SegIdx + RefinedLocalT) / NumSegs;
	}
	
	FVector ClosestPoint = EvaluateByParam(BestT);
	OutParam = BestT;
	OutDistance = FVector::Dist(ClosestPoint, Target);
	return ClosestPoint;
}

FVector FVexKit_Bezier::FindClosestPoint(const FVector& Target) const
{
	double Param, Distance;
	return FindClosestPoint(Target, Param, Distance);
}

// ========== 重采样 ==========
TArray<FVector> FVexKit_Bezier::ResampleByCount(int32 Count) const
{
	TArray<FVector> Result;
	if (!IsValid() || Count < 2) return Result;
	
	const double TotalLength = ComputeArcLength();
	const double Step = TotalLength / (Count - 1);
	
	for (int32 I = 0; I < Count; I++)
	{
		const double Length = I * Step;
		Result.Add(EvaluateByLength(Length));
	}
	return Result;
}

TArray<FVector> FVexKit_Bezier::ResampleByLength(double SegmentLength) const
{
	TArray<FVector> Result;
	if (!IsValid() || SegmentLength <= 0.0) return Result;
	
	const double TotalLength = ComputeArcLength();
	const int32 Count = FMath::Max(2, FMath::CeilToInt(TotalLength / SegmentLength) + 1);
	return ResampleByCount(Count);
}

TArray<FVector> FVexKit_Bezier::ToPolyline(int32 SamplesPerSegment) const
{
	TArray<FVector> Result;
	if (!IsValid()) return Result;
	
	const int32 NumSegs = GetNumSegments();
	const int32 TotalSamples = NumSegs * SamplesPerSegment;
	
	for (int32 I = 0; I <= TotalSamples; I++)
	{
		const double T = static_cast<double>(I) / TotalSamples;
		Result.Add(EvaluateByParam(T));
	}
	return Result;
}

// ========== 最小二乘法拟合 ==========
TArray<FVector> FVexKit_Bezier::LeastSquaresFit(const TArray<FVector>& Points, int64 Order)
{
	TArray<FVector> Result;
	if (Points.Num() < 2 || Order < 1) return Points;
	
	const int32 N = Points.Num();
	const int32 NumCtrl = static_cast<int32>(Order + 1);
	
	// 如果点数不足，直接返回
	if (N <= NumCtrl) return Points;
	
	// 计算累积弦长作为参数
	TArray<double> Params; Params.SetNum(N);
	Params[0] = 0.0;
	double TotalLen = 0.0;
	for (int32 I = 1; I < N; I++)
	{
		TotalLen += FVector::Dist(Points[I - 1], Points[I]);
		Params[I] = TotalLen;
	}
	if (TotalLen > SMALL_NUMBER)
		for (int32 I = 1; I < N; I++)
			Params[I] /= TotalLen;
	
	// 构建伯恩斯坦基函数矩阵 B (N x NumCtrl)
	// B(i,j) = C(n,j) * t^j * (1-t)^(n-j)
	TArray<TArray<double>> B; B.SetNum(N);
	for (int32 I = 0; I < N; I++)
	{
		B[I].SetNum(NumCtrl);
		const double T = Params[I];
		const double U = 1.0 - T;
		
		// 计算二项式系数和伯恩斯坦多项式
		for (int32 J = 0; J < NumCtrl; J++)
		{
			// 二项式系数 C(n,j) = n! / (j! * (n-j)!)
			double Coeff = 1.0;
			for (int32 K = 0; K < J; K++)
				Coeff *= static_cast<double>(Order - K) / (K + 1);
			
			// B(n,j,t) = C(n,j) * t^j * (1-t)^(n-j)
			B[I][J] = Coeff * FMath::Pow(T, J) * FMath::Pow(U, Order - J);
		}
	}
	
	// 固定首尾点
	// 构建约束最小二乘问题: min ||B*P - D||^2, s.t. P[0]=Points[0], P[n]=Points[N-1]
	// 使用拉格朗日乘子或直接代入法
	
	// 这里使用直接代入法: 将首尾点固定，求解中间控制点
	// 修改后的问题: B_mid * P_mid = D - B_end * P_end
	
	// 简化: 使用正规方程 (B^T * B) * P = B^T * D
	// 然后强制首尾点
	
	// 计算 B^T * B (NumCtrl x NumCtrl)
	TArray<TArray<double>> BTB; BTB.SetNum(NumCtrl);
	for (int32 I = 0; I < NumCtrl; I++)
	{
		BTB[I].SetNum(NumCtrl);
		for (int32 J = 0; J < NumCtrl; J++)
		{
			double Sum = 0.0;
			for (int32 K = 0; K < N; K++)
				Sum += B[K][I] * B[K][J];
			BTB[I][J] = Sum;
		}
	}
	
	// 计算 B^T * D (NumCtrl x 3)
	TArray<FVector> BTD; BTD.SetNum(NumCtrl);
	for (int32 I = 0; I < NumCtrl; I++)
	{
		FVector Sum = FVector::ZeroVector;
		for (int32 K = 0; K < N; K++)
			Sum += B[K][I] * Points[K];
		BTD[I] = Sum;
	}
	
	// 强制首尾点约束: 使用大权重法
	const double LargeWeight = 1e10;
	BTB[0][0] += LargeWeight;
	BTD[0] += LargeWeight * Points[0];
	BTB[NumCtrl - 1][NumCtrl - 1] += LargeWeight;
	BTD[NumCtrl - 1] += LargeWeight * Points.Last();
	
	// 高斯消元求解
	// 前向消元
	for (int32 I = 0; I < NumCtrl; I++)
	{
		// 选主元
		int32 MaxRow = I;
		for (int32 K = I + 1; K < NumCtrl; K++)
			if (FMath::Abs(BTB[K][I]) > FMath::Abs(BTB[MaxRow][I]))
				MaxRow = K;
		
		Swap(BTB[I], BTB[MaxRow]);
		Swap(BTD[I], BTD[MaxRow]);
		
		if (FMath::Abs(BTB[I][I]) < SMALL_NUMBER) continue;
		
		for (int32 K = I + 1; K < NumCtrl; K++)
		{
			double Factor = BTB[K][I] / BTB[I][I];
			for (int32 J = I; J < NumCtrl; J++)
				BTB[K][J] -= Factor * BTB[I][J];
			BTD[K] -= Factor * BTD[I];
		}
	}
	
	// 回代
	Result.SetNum(NumCtrl);
	for (int32 I = NumCtrl - 1; I >= 0; I--)
	{
		FVector Sum = BTD[I];
		for (int32 J = I + 1; J < NumCtrl; J++)
			Sum -= BTB[I][J] * Result[J];
		Result[I] = (FMath::Abs(BTB[I][I]) > SMALL_NUMBER) ? Sum / BTB[I][I] : FVector::ZeroVector;
	}
	
	// 确保首尾点精确
	Result[0] = Points[0];
	Result[NumCtrl - 1] = Points.Last();
	
	return Result;
}

FVexKit_Bezier FVexKit_Bezier::FitPoints(const TArray<FVector>& Points, int64 TargetOrder)
{
	TArray<FVector> CtrlPoints = LeastSquaresFit(Points, TargetOrder);
	return FVexKit_Bezier(CtrlPoints, TargetOrder);
}

FVexKit_Bezier FVexKit_Bezier::FitPointsMultiSegment(const TArray<FVector>& Points, int64 TargetOrder, int32 NumSegments)
{
	if (Points.Num() < 2 || TargetOrder < 1 || NumSegments < 1)
		return FVexKit_Bezier(Points, TargetOrder);
	
	NumSegments = FMath::Min(NumSegments, (Points.Num() - 1) / 2);
	if (NumSegments < 1) NumSegments = 1;
	
	// 将点分成多段，每段单独拟合
	const int32 PointsPerSeg = (Points.Num() - 1) / NumSegments + 1;
	
	TArray<FVector> AllCtrlPoints;
	
	for (int32 Seg = 0; Seg < NumSegments; Seg++)
	{
		const int32 StartIdx = Seg * (PointsPerSeg - 1);
		const int32 EndIdx = FMath::Min(StartIdx + PointsPerSeg, Points.Num());
		
		TArray<FVector> SegPoints;
		for (int32 I = StartIdx; I < EndIdx; I++)
			SegPoints.Add(Points[I]);
		
		TArray<FVector> SegCtrl = LeastSquaresFit(SegPoints, TargetOrder);
		
		// 第一段添加所有点，后续段跳过第一个点（与前段共享）
		const int32 StartCtrl = (Seg == 0) ? 0 : 1;
		for (int32 I = StartCtrl; I < SegCtrl.Num(); I++)
			AllCtrlPoints.Add(SegCtrl[I]);
	}
	
	return FVexKit_Bezier(AllCtrlPoints, TargetOrder);
}

// ========== 曲线操作 ==========
void FVexKit_Bezier::SplitAt(double T, FVexKit_Bezier& OutLeft, FVexKit_Bezier& OutRight) const
{
	if (!IsValid() || GetNumSegments() != 1)
	{
		// 多段曲线暂不支持分割
		OutLeft = *this;
		OutRight = FVexKit_Bezier();
		return;
	}
	
	T = FMath::Clamp(T, 0.0, 1.0);
	
	// De Casteljau分割
	TArray<TArray<FVector>> Pyramid;
	Pyramid.Add(ControlPoints);
	
	for (int32 R = 1; R <= Order; R++)
	{
		TArray<FVector> Level;
		for (int32 I = 0; I < Pyramid.Last().Num() - 1; I++)
			Level.Add(FMath::Lerp(Pyramid.Last()[I], Pyramid.Last()[I + 1], T));
		Pyramid.Add(Level);
	}
	
	// 左半部分: 每层的第一个点
	TArray<FVector> LeftPoints;
	for (int32 R = 0; R <= Order; R++)
		LeftPoints.Add(Pyramid[R][0]);
	
	// 右半部分: 每层的最后一个点（逆序）
	TArray<FVector> RightPoints;
	for (int32 R = Order; R >= 0; R--)
		RightPoints.Add(Pyramid[R].Last());
	
	OutLeft = FVexKit_Bezier(LeftPoints, Order);
	OutRight = FVexKit_Bezier(RightPoints, Order);
}

FVexKit_Bezier FVexKit_Bezier::SubCurve(double T0, double T1) const
{
	if (!IsValid() || T0 >= T1) return FVexKit_Bezier();
	
	T0 = FMath::Clamp(T0, 0.0, 1.0);
	T1 = FMath::Clamp(T1, 0.0, 1.0);
	
	// 先在T1处分割，取左半部分
	FVexKit_Bezier Left, Right;
	SplitAt(T1, Left, Right);
	
	// 再在调整后的T0处分割左半部分
	const double AdjustedT0 = T0 / T1;
	FVexKit_Bezier SubLeft, SubRight;
	Left.SplitAt(AdjustedT0, SubLeft, SubRight);
	
	return SubRight;
}

FVexKit_Bezier FVexKit_Bezier::Reverse() const
{
	TArray<FVector> Reversed;
	for (int32 I = ControlPoints.Num() - 1; I >= 0; I--)
		Reversed.Add(ControlPoints[I]);
	return FVexKit_Bezier(Reversed, Order);
}

FVexKit_Bezier FVexKit_Bezier::ElevateOrder() const
{
	if (!IsValid()) return FVexKit_Bezier();
	
	// 升阶公式: Q[i] = (i/(n+1)) * P[i-1] + (1 - i/(n+1)) * P[i]
	const int32 N = static_cast<int32>(Order);
	const int32 NewN = N + 1;
	
	TArray<FVector> NewPoints; NewPoints.SetNum(NewN + 1);
	NewPoints[0] = ControlPoints[0];
	NewPoints[NewN] = ControlPoints.Last();
	
	for (int32 I = 1; I < NewN; I++)
	{
		const double Alpha = static_cast<double>(I) / NewN;
		const int32 Idx = FMath::Min(I, N);
		const int32 PrevIdx = FMath::Max(0, I - 1);
		NewPoints[I] = Alpha * ControlPoints[PrevIdx] + (1.0 - Alpha) * ControlPoints[FMath::Min(Idx, N)];
	}
	
	return FVexKit_Bezier(NewPoints, Order + 1);
}

} // namespace VexKit_Utils
UE_ENABLE_OPTIMIZATION
