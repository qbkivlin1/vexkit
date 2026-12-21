// Copyright VexKit. All Rights Reserved.
#pragma once

#include "VexKitFunctionTypes.h"

// ============================================================================
// 数学函数模板
// ============================================================================

template<typename T>
struct TVexMath {
	static void Abs(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, int64>) Ret = FMath::Abs(X);
		else if constexpr (std::is_same_v<T, double>) Ret = FMath::Abs(X);
		else if constexpr (std::is_same_v<T, FVector>) Ret = X.GetAbs();
		else if constexpr (std::is_same_v<T, FVector2D>) Ret = X.GetAbs();
		else if constexpr (std::is_same_v<T, FVector4>) Ret = FVector4(FMath::Abs(X.X), FMath::Abs(X.Y), FMath::Abs(X.Z), FMath::Abs(X.W));
	}
	
	static void Sign(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, int64>) Ret = FMath::Sign(X);
		else if constexpr (std::is_same_v<T, double>) Ret = FMath::Sign(X);
	}
	
	static void Floor(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::Floor(X);
		else if constexpr (std::is_same_v<T, FVector>) Ret = FVector(FMath::Floor(X.X), FMath::Floor(X.Y), FMath::Floor(X.Z));
	}
	
	static void Ceil(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::CeilToDouble(X);
		else if constexpr (std::is_same_v<T, FVector>) Ret = FVector(FMath::CeilToDouble(X.X), FMath::CeilToDouble(X.Y), FMath::CeilToDouble(X.Z));
	}
	
	static void Round(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::RoundToDouble(X);
		else if constexpr (std::is_same_v<T, FVector>) Ret = FVector(FMath::RoundToDouble(X.X), FMath::RoundToDouble(X.Y), FMath::RoundToDouble(X.Z));
	}
	
	static void Trunc(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::TruncToDouble(X);
	}
	
	static void Frac(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::Frac(X);
		else if constexpr (std::is_same_v<T, FVector>) Ret = FVector(FMath::Frac(X.X), FMath::Frac(X.Y), FMath::Frac(X.Z));
	}
	
	static void Sqrt(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::Sqrt(X);
	}
	
	static void Exp(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::Exp(X);
	}
	
	static void Log(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::Loge(X);
	}
	
	static void Log10(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::LogX(10.0, X);
	}
	
	static void Log2(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::Log2(X);
	}
	
	static void Sin(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::Sin(X);
	}
	
	static void Cos(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::Cos(X);
	}
	
	static void Tan(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::Tan(X);
	}
	
	static void Asin(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::Asin(X);
	}
	
	static void Acos(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::Acos(X);
	}
	
	static void Atan(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::Atan(X);
	}
	
	static void Sinh(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::Sinh(X);
	}
	
	static void Cosh(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::Cosh(X);
	}
	
	static void Tanh(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = std::tanh(X);
	}
	
	static void Degrees(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::RadiansToDegrees(X);
	}
	
	static void Radians(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::DegreesToRadians(X);
	}
	
	static void Cbrt(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::Pow(FMath::Abs(X), 1.0/3.0) * FMath::Sign(X);
	}
	
	static void Exp2(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::Exp2(X);
	}
	
	static void IsNan(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::IsNaN(X) ? 1 : 0;
	}
	
	static void IsInf(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = !FMath::IsFinite(X) ? 1 : 0;
	}
	
	static void Saturate(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::Clamp(X, 0.0, 1.0);
		else if constexpr (std::is_same_v<T, FVector>) Ret = FVector(FMath::Clamp(X.X, 0.0, 1.0), FMath::Clamp(X.Y, 0.0, 1.0), FMath::Clamp(X.Z, 0.0, 1.0));
	}
	
	static void Erf(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = std::erf(X);
	}
	
	static void Rint(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& X = *static_cast<T*>(Args[1]);
		if constexpr (std::is_same_v<T, double>) Ret = FMath::RoundToDouble(X);
	}
	
	static void Step(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& Edge = *static_cast<T*>(Args[1]);
		const auto& X = *static_cast<T*>(Args[2]);
		if constexpr (std::is_same_v<T, double>) Ret = X < Edge ? 0.0 : 1.0;
	}
};

// 额外数学函数
struct TVexMathExtra {
	static void SmoothStep(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Edge0 = *static_cast<double*>(Args[1]);
		const auto& Edge1 = *static_cast<double*>(Args[2]);
		const auto& X = *static_cast<double*>(Args[3]);
		double t = FMath::Clamp((X - Edge0) / (Edge1 - Edge0), 0.0, 1.0);
		Ret = t * t * (3.0 - 2.0 * t);
	}
	
	static void Bias(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& B = *static_cast<double*>(Args[1]);
		const auto& X = *static_cast<double*>(Args[2]);
		Ret = FMath::Pow(X, FMath::Loge(B) / FMath::Loge(0.5));
	}
	
	static void Gain(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& G = *static_cast<double*>(Args[1]);
		const auto& X = *static_cast<double*>(Args[2]);
		if (X < 0.5) {
			double b = FMath::Pow(2.0 * X, FMath::Loge(1.0 - G) / FMath::Loge(0.5));
			Ret = 0.5 * b;
		} else {
			double b = FMath::Pow(2.0 * (1.0 - X), FMath::Loge(1.0 - G) / FMath::Loge(0.5));
			Ret = 1.0 - 0.5 * b;
		}
	}
	
	static void Spline(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& T = *static_cast<double*>(Args[1]);
		const auto& Values = *static_cast<TArray<double>*>(Args[2]);
		if (Values.Num() < 4) { Ret = Values.Num() > 0 ? Values[0] : 0.0; return; }
		double t = FMath::Clamp(T, 0.0, 1.0) * (Values.Num() - 3);
		int64 i = FMath::Clamp(static_cast<int64>(t), (int64)0, (int64)(Values.Num() - 4));
		double f = t - i;
		double p0 = Values[i], p1 = Values[i+1], p2 = Values[i+2], p3 = Values[i+3];
		Ret = 0.5 * ((2.0*p1) + (-p0+p2)*f + (2.0*p0-5.0*p1+4.0*p2-p3)*f*f + (-p0+3.0*p1-3.0*p2+p3)*f*f*f);
	}
	
	static void SplineV(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& T = *static_cast<double*>(Args[1]);
		const auto& Values = *static_cast<TArray<FVector>*>(Args[2]);
		if (Values.Num() < 4) { Ret = Values.Num() > 0 ? Values[0] : FVector::ZeroVector; return; }
		double t = FMath::Clamp(T, 0.0, 1.0) * (Values.Num() - 3);
		int64 i = FMath::Clamp(static_cast<int64>(t), (int64)0, (int64)(Values.Num() - 4));
		double f = t - i;
		FVector p0 = Values[i], p1 = Values[i+1], p2 = Values[i+2], p3 = Values[i+3];
		Ret = 0.5 * ((2.0*p1) + (-p0+p2)*f + (2.0*p0-5.0*p1+4.0*p2-p3)*f*f + (-p0+3.0*p1-3.0*p2+p3)*f*f*f);
	}
};

// 二元数学函数
template<typename TRet, typename T1, typename T2>
struct TVexMath2 {
	static void Pow(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& X = *static_cast<T1*>(Args[1]);
		const auto& Y = *static_cast<T2*>(Args[2]);
		if constexpr (std::is_same_v<TRet, double>) Ret = FMath::Pow(static_cast<double>(X), static_cast<double>(Y));
	}
	
	static void Atan2(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& Y = *static_cast<T1*>(Args[1]);
		const auto& X = *static_cast<T2*>(Args[2]);
		if constexpr (std::is_same_v<TRet, double>) Ret = FMath::Atan2(static_cast<double>(Y), static_cast<double>(X));
	}
	
	static void Min(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& A = *static_cast<T1*>(Args[1]);
		const auto& B = *static_cast<T2*>(Args[2]);
		if constexpr (std::is_arithmetic_v<T1> && std::is_arithmetic_v<T2>) {
			Ret = FMath::Min(static_cast<TRet>(A), static_cast<TRet>(B));
		} else if constexpr (std::is_same_v<T1, FVector> && std::is_same_v<T2, FVector>) {
			Ret = FVector(FMath::Min(A.X, B.X), FMath::Min(A.Y, B.Y), FMath::Min(A.Z, B.Z));
		}
	}
	
	static void Max(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& A = *static_cast<T1*>(Args[1]);
		const auto& B = *static_cast<T2*>(Args[2]);
		if constexpr (std::is_arithmetic_v<T1> && std::is_arithmetic_v<T2>) {
			Ret = FMath::Max(static_cast<TRet>(A), static_cast<TRet>(B));
		} else if constexpr (std::is_same_v<T1, FVector> && std::is_same_v<T2, FVector>) {
			Ret = FVector(FMath::Max(A.X, B.X), FMath::Max(A.Y, B.Y), FMath::Max(A.Z, B.Z));
		}
	}
	
	static void Fmod(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& X = *static_cast<T1*>(Args[1]);
		const auto& Y = *static_cast<T2*>(Args[2]);
		if constexpr (std::is_same_v<TRet, double>) Ret = FMath::Fmod(static_cast<double>(X), static_cast<double>(Y));
	}
};

// 三元数学函数
template<typename TRet, typename T1, typename T2, typename T3>
struct TVexMath3 {
	static void Clamp(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& X = *static_cast<T1*>(Args[1]);
		const auto& Min = *static_cast<T2*>(Args[2]);
		const auto& Max = *static_cast<T3*>(Args[3]);
		if constexpr (std::is_arithmetic_v<T1>) {
			Ret = FMath::Clamp(static_cast<TRet>(X), static_cast<TRet>(Min), static_cast<TRet>(Max));
		} else if constexpr (std::is_same_v<T1, FVector>) {
			Ret = X.ComponentMin(FVector(Max)).ComponentMax(FVector(Min));
		}
	}
	
	static void Lerp(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& A = *static_cast<T1*>(Args[1]);
		const auto& B = *static_cast<T2*>(Args[2]);
		const auto& T = *static_cast<T3*>(Args[3]);
		if constexpr (std::is_same_v<TRet, double>) {
			Ret = FMath::Lerp(static_cast<double>(A), static_cast<double>(B), static_cast<double>(T));
		} else if constexpr (std::is_same_v<TRet, FVector>) {
			Ret = FMath::Lerp(A, B, static_cast<double>(T));
		} else if constexpr (std::is_same_v<TRet, FVector4>) {
			double t = static_cast<double>(T);
			Ret = FVector4(FMath::Lerp(A.X, B.X, t), FMath::Lerp(A.Y, B.Y, t), FMath::Lerp(A.Z, B.Z, t), FMath::Lerp(A.W, B.W, t));
		}
	}
	
	static void Smooth(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& X = *static_cast<T1*>(Args[1]);
		const auto& Min = *static_cast<T2*>(Args[2]);
		const auto& Max = *static_cast<T3*>(Args[3]);
		if constexpr (std::is_same_v<TRet, double>) {
			double t = FMath::Clamp((static_cast<double>(X) - static_cast<double>(Min)) / (static_cast<double>(Max) - static_cast<double>(Min)), 0.0, 1.0);
			Ret = t * t * (3.0 - 2.0 * t);
		}
	}
};

// fit 函数 (5参数)
template<typename TRet, typename TVal, typename TSrcMin, typename TSrcMax, typename TDstMin, typename TDstMax>
struct TVexFit {
	static void Fit(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& Val = *static_cast<TVal*>(Args[1]);
		const auto& SrcMin = *static_cast<TSrcMin*>(Args[2]);
		const auto& SrcMax = *static_cast<TSrcMax*>(Args[3]);
		const auto& DstMin = *static_cast<TDstMin*>(Args[4]);
		const auto& DstMax = *static_cast<TDstMax*>(Args[5]);
		
		double v = static_cast<double>(Val);
		double smin = static_cast<double>(SrcMin);
		double smax = static_cast<double>(SrcMax);
		double dmin = static_cast<double>(DstMin);
		double dmax = static_cast<double>(DstMax);
		
		double t = (smax != smin) ? (v - smin) / (smax - smin) : 0.0;
		Ret = static_cast<TRet>(dmin + t * (dmax - dmin));
	}
	
	static void Fit01(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& Val = *static_cast<TVal*>(Args[1]);
		const auto& DstMin = *static_cast<TDstMin*>(Args[2]);
		const auto& DstMax = *static_cast<TDstMax*>(Args[3]);
		
		double v = FMath::Clamp(static_cast<double>(Val), 0.0, 1.0);
		double dmin = static_cast<double>(DstMin);
		double dmax = static_cast<double>(DstMax);
		Ret = static_cast<TRet>(dmin + v * (dmax - dmin));
	}
};

// 向量函数
template<typename TRet, typename TVec>
struct TVexVec {
	static void Length(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& V = *static_cast<TVec*>(Args[1]);
		if constexpr (std::is_same_v<TVec, FVector>) Ret = V.Size();
		else if constexpr (std::is_same_v<TVec, FVector2D>) Ret = V.Size();
		else if constexpr (std::is_same_v<TVec, FVector4>) Ret = FMath::Sqrt(V.X*V.X + V.Y*V.Y + V.Z*V.Z + V.W*V.W);
	}
	
	static void Length2(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& V = *static_cast<TVec*>(Args[1]);
		if constexpr (std::is_same_v<TVec, FVector>) Ret = V.SizeSquared();
		else if constexpr (std::is_same_v<TVec, FVector2D>) Ret = V.SizeSquared();
		else if constexpr (std::is_same_v<TVec, FVector4>) Ret = V.X*V.X + V.Y*V.Y + V.Z*V.Z + V.W*V.W;
	}
	
	static void Normalize(TArray<void*>& Args) {
		auto& Ret = *static_cast<TVec*>(Args[0]);
		const auto& V = *static_cast<TVec*>(Args[1]);
		if constexpr (std::is_same_v<TVec, FVector>) Ret = V.GetSafeNormal();
		else if constexpr (std::is_same_v<TVec, FVector2D>) Ret = V.GetSafeNormal();
		else if constexpr (std::is_same_v<TVec, FVector4>) {
			double Len = FMath::Sqrt(V.X*V.X + V.Y*V.Y + V.Z*V.Z + V.W*V.W);
			Ret = (Len > SMALL_NUMBER) ? V / Len : FVector4(0,0,0,0);
		}
	}
};

template<typename TRet, typename TVec1, typename TVec2>
struct TVexVec2 {
	static void Dot(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& A = *static_cast<TVec1*>(Args[1]);
		const auto& B = *static_cast<TVec2*>(Args[2]);
		if constexpr (std::is_same_v<TVec1, FVector>) Ret = FVector::DotProduct(A, B);
		else if constexpr (std::is_same_v<TVec1, FVector2D>) Ret = FVector2D::DotProduct(A, B);
		else if constexpr (std::is_same_v<TVec1, FVector4>) Ret = A.X*B.X + A.Y*B.Y + A.Z*B.Z + A.W*B.W;
	}
	
	static void Cross(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& A = *static_cast<TVec1*>(Args[1]);
		const auto& B = *static_cast<TVec2*>(Args[2]);
		if constexpr (std::is_same_v<TVec1, FVector>) Ret = FVector::CrossProduct(A, B);
	}
	
	static void Distance(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& A = *static_cast<TVec1*>(Args[1]);
		const auto& B = *static_cast<TVec2*>(Args[2]);
		if constexpr (std::is_same_v<TVec1, FVector>) Ret = FVector::Dist(A, B);
		else if constexpr (std::is_same_v<TVec1, FVector2D>) Ret = FVector2D::Distance(A, B);
	}
	
	static void Distance2(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& A = *static_cast<TVec1*>(Args[1]);
		const auto& B = *static_cast<TVec2*>(Args[2]);
		if constexpr (std::is_same_v<TVec1, FVector>) Ret = FVector::DistSquared(A, B);
		else if constexpr (std::is_same_v<TVec1, FVector2D>) Ret = FVector2D::DistSquared(A, B);
	}
	
	static void Reflect(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& I = *static_cast<TVec1*>(Args[1]);
		const auto& N = *static_cast<TVec2*>(Args[2]);
		if constexpr (std::is_same_v<TVec1, FVector>) {
			Ret = I - 2.0 * FVector::DotProduct(I, N) * N;
		}
	}
};

// 更多向量函数
struct TVexVecExtra {
	static void Refract(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& I = *static_cast<FVector*>(Args[1]);
		const auto& N = *static_cast<FVector*>(Args[2]);
		const auto& Eta = *static_cast<double*>(Args[3]);
		
		FVector In = I.GetSafeNormal();
		FVector Nn = N.GetSafeNormal();
		double CosI = -FVector::DotProduct(In, Nn);
		double Sin2T = Eta * Eta * (1.0 - CosI * CosI);
		if (Sin2T > 1.0) {
			Ret = FVector::ZeroVector;
		} else {
			double CosT = FMath::Sqrt(1.0 - Sin2T);
			Ret = Eta * In + (Eta * CosI - CosT) * Nn;
		}
	}
	
	static void Project(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& V = *static_cast<FVector*>(Args[1]);
		const auto& Onto = *static_cast<FVector*>(Args[2]);
		double Len2 = Onto.SizeSquared();
		if (Len2 > SMALL_NUMBER) {
			Ret = Onto * (FVector::DotProduct(V, Onto) / Len2);
		} else {
			Ret = FVector::ZeroVector;
		}
	}
	
	static void Angle(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& A = *static_cast<FVector*>(Args[1]);
		const auto& B = *static_cast<FVector*>(Args[2]);
		FVector An = A.GetSafeNormal();
		FVector Bn = B.GetSafeNormal();
		double Dot = FMath::Clamp(FVector::DotProduct(An, Bn), -1.0, 1.0);
		Ret = FMath::Acos(Dot);
	}
};

// 向量构造函数
struct TVexSet {
	static void Vec2(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector2D*>(Args[0]);
		const auto& X = *static_cast<double*>(Args[1]);
		const auto& Y = *static_cast<double*>(Args[2]);
		Ret = FVector2D(X, Y);
	}
	
	static void Vec3(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& X = *static_cast<double*>(Args[1]);
		const auto& Y = *static_cast<double*>(Args[2]);
		const auto& Z = *static_cast<double*>(Args[3]);
		Ret = FVector(X, Y, Z);
	}
	
	static void Vec4(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector4*>(Args[0]);
		const auto& X = *static_cast<double*>(Args[1]);
		const auto& Y = *static_cast<double*>(Args[2]);
		const auto& Z = *static_cast<double*>(Args[3]);
		const auto& W = *static_cast<double*>(Args[4]);
		Ret = FVector4(X, Y, Z, W);
	}
};

// 向量分量访问
struct TVexGetComp {
	static void Vec2(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& V = *static_cast<FVector2D*>(Args[1]);
		const auto& I = *static_cast<int64*>(Args[2]);
		Ret = (I == 0) ? V.X : V.Y;
	}
	
	static void Vec3(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& V = *static_cast<FVector*>(Args[1]);
		const auto& I = *static_cast<int64*>(Args[2]);
		Ret = (I == 0) ? V.X : (I == 1) ? V.Y : V.Z;
	}
	
	static void Vec4(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& V = *static_cast<FVector4*>(Args[1]);
		const auto& I = *static_cast<int64*>(Args[2]);
		Ret = (I == 0) ? V.X : (I == 1) ? V.Y : (I == 2) ? V.Z : V.W;
	}
};

struct TVexSetComp {
	static void Vec2(TArray<void*>& Args) {
		auto& V = *static_cast<FVector2D*>(Args[0]);
		const auto& I = *static_cast<int64*>(Args[1]);
		const auto& Val = *static_cast<double*>(Args[2]);
		if (I == 0) V.X = Val; else V.Y = Val;
	}
	
	static void Vec3(TArray<void*>& Args) {
		auto& V = *static_cast<FVector*>(Args[0]);
		const auto& I = *static_cast<int64*>(Args[1]);
		const auto& Val = *static_cast<double*>(Args[2]);
		if (I == 0) V.X = Val; else if (I == 1) V.Y = Val; else V.Z = Val;
	}
	
	static void Vec4(TArray<void*>& Args) {
		auto& V = *static_cast<FVector4*>(Args[0]);
		const auto& I = *static_cast<int64*>(Args[1]);
		const auto& Val = *static_cast<double*>(Args[2]);
		if (I == 0) V.X = Val; else if (I == 1) V.Y = Val; else if (I == 2) V.Z = Val; else V.W = Val;
	}
};

// 随机函数
struct TVexRandom {
	static void RandFromSeed(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Seed = *static_cast<int64*>(Args[1]);
		FRandomStream Stream(static_cast<int32>(Seed));
		Ret = Stream.FRand();
	}
	
	static void RandFromFloat(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Seed = *static_cast<double*>(Args[1]);
		FRandomStream Stream(static_cast<int32>(Seed * 1000000.0));
		Ret = Stream.FRand();
	}
	
	static void RandFromVec(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& V = *static_cast<FVector*>(Args[1]);
		int32 Seed = static_cast<int32>(V.X * 73856093.0) ^ static_cast<int32>(V.Y * 19349663.0) ^ static_cast<int32>(V.Z * 83492791.0);
		FRandomStream Stream(Seed);
		Ret = Stream.FRand();
	}
	
	static void Fit01(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Val = *static_cast<double*>(Args[1]);
		const auto& NewMin = *static_cast<double*>(Args[2]);
		const auto& NewMax = *static_cast<double*>(Args[3]);
		Ret = NewMin + FMath::Clamp(Val, 0.0, 1.0) * (NewMax - NewMin);
	}
	
	static void Fit3(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Val = *static_cast<double*>(Args[1]);
		const auto& OldMin = *static_cast<double*>(Args[2]);
		const auto& OldMax = *static_cast<double*>(Args[3]);
		double t = (OldMax != OldMin) ? (Val - OldMin) / (OldMax - OldMin) : 0.0;
		Ret = t;
	}
};

// ============================================================================
// 采样函数
// ============================================================================

struct TVexSample {
	// sample_sphere_uniform(u, v) - 均匀采样球面
	static void SampleSphereUniform(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& U = *static_cast<double*>(Args[1]);
		const auto& V = *static_cast<double*>(Args[2]);
		double Phi = 2.0 * PI * U;
		double CosTheta = 1.0 - 2.0 * V;
		double SinTheta = FMath::Sqrt(FMath::Max(0.0, 1.0 - CosTheta * CosTheta));
		Ret = FVector(SinTheta * FMath::Cos(Phi), SinTheta * FMath::Sin(Phi), CosTheta);
	}
	
	// sample_hemisphere(u, v, normal) - 均匀采样半球面
	static void SampleHemisphere(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& U = *static_cast<double*>(Args[1]);
		const auto& V = *static_cast<double*>(Args[2]);
		const auto& Normal = *static_cast<FVector*>(Args[3]);
		
		double Phi = 2.0 * PI * U;
		double CosTheta = V;
		double SinTheta = FMath::Sqrt(FMath::Max(0.0, 1.0 - CosTheta * CosTheta));
		FVector LocalDir(SinTheta * FMath::Cos(Phi), SinTheta * FMath::Sin(Phi), CosTheta);
		
		// 构建切空间
		FVector N = Normal.GetSafeNormal();
		FVector T = (FMath::Abs(N.X) > 0.9) ? FVector(0, 1, 0) : FVector(1, 0, 0);
		T = FVector::CrossProduct(N, T).GetSafeNormal();
		FVector B = FVector::CrossProduct(N, T);
		
		Ret = LocalDir.X * T + LocalDir.Y * B + LocalDir.Z * N;
	}
	
	// sample_cosine_hemisphere(u, v, normal) - 余弦加权采样半球面
	static void SampleCosineHemisphere(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& U = *static_cast<double*>(Args[1]);
		const auto& V = *static_cast<double*>(Args[2]);
		const auto& Normal = *static_cast<FVector*>(Args[3]);
		
		double Phi = 2.0 * PI * U;
		double R = FMath::Sqrt(V);
		double X = R * FMath::Cos(Phi);
		double Y = R * FMath::Sin(Phi);
		double Z = FMath::Sqrt(FMath::Max(0.0, 1.0 - V));
		FVector LocalDir(X, Y, Z);
		
		// 构建切空间
		FVector N = Normal.GetSafeNormal();
		FVector T = (FMath::Abs(N.X) > 0.9) ? FVector(0, 1, 0) : FVector(1, 0, 0);
		T = FVector::CrossProduct(N, T).GetSafeNormal();
		FVector B = FVector::CrossProduct(N, T);
		
		Ret = LocalDir.X * T + LocalDir.Y * B + LocalDir.Z * N;
	}
	
	// sample_circle_uniform(u) - 均匀采样圆周
	static void SampleCircleUniform(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector2D*>(Args[0]);
		const auto& U = *static_cast<double*>(Args[1]);
		double Angle = 2.0 * PI * U;
		Ret = FVector2D(FMath::Cos(Angle), FMath::Sin(Angle));
	}
	
	// sample_disk_uniform(u, v) - 均匀采样圆盘
	static void SampleDiskUniform(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector2D*>(Args[0]);
		const auto& U = *static_cast<double*>(Args[1]);
		const auto& V = *static_cast<double*>(Args[2]);
		double R = FMath::Sqrt(U);
		double Theta = 2.0 * PI * V;
		Ret = FVector2D(R * FMath::Cos(Theta), R * FMath::Sin(Theta));
	}
	
	// sample_direction_cone(u, v, dir, angle) - 在锥形范围内采样方向
	static void SampleDirectionCone(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& U = *static_cast<double*>(Args[1]);
		const auto& V = *static_cast<double*>(Args[2]);
		const auto& Dir = *static_cast<FVector*>(Args[3]);
		const auto& Angle = *static_cast<double*>(Args[4]);
		
		double Phi = 2.0 * PI * U;
		double CosTheta = 1.0 - V * (1.0 - FMath::Cos(Angle));
		double SinTheta = FMath::Sqrt(FMath::Max(0.0, 1.0 - CosTheta * CosTheta));
		FVector LocalDir(SinTheta * FMath::Cos(Phi), SinTheta * FMath::Sin(Phi), CosTheta);
		
		FVector N = Dir.GetSafeNormal();
		FVector T = (FMath::Abs(N.X) > 0.9) ? FVector(0, 1, 0) : FVector(1, 0, 0);
		T = FVector::CrossProduct(N, T).GetSafeNormal();
		FVector B = FVector::CrossProduct(N, T);
		
		Ret = LocalDir.X * T + LocalDir.Y * B + LocalDir.Z * N;
	}
	
	// sample_hypersphere_uniform(u, v, w) - 4D超球面采样
	static void SampleHypersphereUniform(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector4*>(Args[0]);
		const auto& U = *static_cast<double*>(Args[1]);
		const auto& V = *static_cast<double*>(Args[2]);
		const auto& W = *static_cast<double*>(Args[3]);
		
		// 使用Box-Muller变换生成4D单位向量
		double Theta1 = 2.0 * PI * U;
		double Theta2 = 2.0 * PI * V;
		double R1 = FMath::Sqrt(-2.0 * FMath::Loge(FMath::Max(W, 0.0001)));
		double R2 = FMath::Sqrt(-2.0 * FMath::Loge(FMath::Max(1.0 - W, 0.0001)));
		
		FVector4 V4(R1 * FMath::Cos(Theta1), R1 * FMath::Sin(Theta1), R2 * FMath::Cos(Theta2), R2 * FMath::Sin(Theta2));
		double Len = FMath::Sqrt(V4.X*V4.X + V4.Y*V4.Y + V4.Z*V4.Z + V4.W*V4.W);
		Ret = (Len > SMALL_NUMBER) ? V4 / Len : FVector4(1, 0, 0, 0);
	}
};

// ============================================================================
// 高级数学函数
// ============================================================================

struct TVexMathAdvanced {
	// solvecubic(a, b, c, d) - 解三次方程 ax^3 + bx^2 + cx + d = 0
	static void SolveCubic(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<double>*>(Args[0]);
		const auto& A = *static_cast<double*>(Args[1]);
		const auto& B = *static_cast<double*>(Args[2]);
		const auto& C = *static_cast<double*>(Args[3]);
		const auto& D = *static_cast<double*>(Args[4]);
		
		Ret.Empty();
		if (FMath::Abs(A) < SMALL_NUMBER) {
			// 退化为二次方程
			if (FMath::Abs(B) < SMALL_NUMBER) {
				if (FMath::Abs(C) > SMALL_NUMBER) Ret.Add(-D / C);
			} else {
				double Disc = C * C - 4.0 * B * D;
				if (Disc >= 0) {
					double SqrtDisc = FMath::Sqrt(Disc);
					Ret.Add((-C + SqrtDisc) / (2.0 * B));
					Ret.Add((-C - SqrtDisc) / (2.0 * B));
				}
			}
			return;
		}
		
		// Cardano公式
		double P = (3.0 * A * C - B * B) / (3.0 * A * A);
		double Q = (2.0 * B * B * B - 9.0 * A * B * C + 27.0 * A * A * D) / (27.0 * A * A * A);
		double Disc = Q * Q / 4.0 + P * P * P / 27.0;
		
		if (Disc > SMALL_NUMBER) {
			double SqrtDisc = FMath::Sqrt(Disc);
			double U = FMath::Pow(FMath::Abs(-Q / 2.0 + SqrtDisc), 1.0 / 3.0) * FMath::Sign(-Q / 2.0 + SqrtDisc);
			double V = FMath::Pow(FMath::Abs(-Q / 2.0 - SqrtDisc), 1.0 / 3.0) * FMath::Sign(-Q / 2.0 - SqrtDisc);
			Ret.Add(U + V - B / (3.0 * A));
		} else {
			double M = 2.0 * FMath::Sqrt(-P / 3.0);
			double Theta = FMath::Acos(3.0 * Q / (P * M)) / 3.0;
			Ret.Add(M * FMath::Cos(Theta) - B / (3.0 * A));
			Ret.Add(M * FMath::Cos(Theta - 2.0 * PI / 3.0) - B / (3.0 * A));
			Ret.Add(M * FMath::Cos(Theta - 4.0 * PI / 3.0) - B / (3.0 * A));
		}
	}
	
	// solvequadratic(a, b, c) - 解二次方程
	static void SolveQuadratic(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<double>*>(Args[0]);
		const auto& A = *static_cast<double*>(Args[1]);
		const auto& B = *static_cast<double*>(Args[2]);
		const auto& C = *static_cast<double*>(Args[3]);
		
		Ret.Empty();
		if (FMath::Abs(A) < SMALL_NUMBER) {
			if (FMath::Abs(B) > SMALL_NUMBER) Ret.Add(-C / B);
			return;
		}
		double Disc = B * B - 4.0 * A * C;
		if (Disc >= 0) {
			double SqrtDisc = FMath::Sqrt(Disc);
			Ret.Add((-B + SqrtDisc) / (2.0 * A));
			Ret.Add((-B - SqrtDisc) / (2.0 * A));
		}
	}
	
	// planesphereintersect(plane_origin, plane_normal, sphere_center, sphere_radius) - 平面与球相交
	static void PlaneSphereIntersect(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& PlaneO = *static_cast<FVector*>(Args[1]);
		const auto& PlaneN = *static_cast<FVector*>(Args[2]);
		const auto& SphereC = *static_cast<FVector*>(Args[3]);
		const auto& SphereR = *static_cast<double*>(Args[4]);
		
		FVector N = PlaneN.GetSafeNormal();
		double Dist = FMath::Abs(FVector::DotProduct(SphereC - PlaneO, N));
		Ret = (Dist <= SphereR) ? 1 : 0;
	}
	
	// planerayintersect(plane_origin, plane_normal, ray_origin, ray_dir) - 平面与射线相交
	static void PlaneRayIntersect(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& PlaneO = *static_cast<FVector*>(Args[1]);
		const auto& PlaneN = *static_cast<FVector*>(Args[2]);
		const auto& RayO = *static_cast<FVector*>(Args[3]);
		const auto& RayD = *static_cast<FVector*>(Args[4]);
		
		FVector N = PlaneN.GetSafeNormal();
		double Denom = FVector::DotProduct(RayD, N);
		if (FMath::Abs(Denom) < SMALL_NUMBER) { Ret = -1.0; return; }
		Ret = FVector::DotProduct(PlaneO - RayO, N) / Denom;
	}
	
	// raysphereintersect(ray_origin, ray_dir, sphere_center, sphere_radius) - 射线与球相交
	static void RaySphereIntersect(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& RayO = *static_cast<FVector*>(Args[1]);
		const auto& RayD = *static_cast<FVector*>(Args[2]);
		const auto& SphereC = *static_cast<FVector*>(Args[3]);
		const auto& SphereR = *static_cast<double*>(Args[4]);
		
		FVector D = RayD.GetSafeNormal();
		FVector OC = RayO - SphereC;
		double A = 1.0;
		double B = 2.0 * FVector::DotProduct(OC, D);
		double C = OC.SizeSquared() - SphereR * SphereR;
		double Disc = B * B - 4.0 * A * C;
		
		if (Disc < 0) { Ret = -1.0; return; }
		double SqrtDisc = FMath::Sqrt(Disc);
		double T1 = (-B - SqrtDisc) / (2.0 * A);
		double T2 = (-B + SqrtDisc) / (2.0 * A);
		Ret = (T1 > 0) ? T1 : (T2 > 0 ? T2 : -1.0);
	}
	
	// hsvtorgb(h, s, v) - HSV转RGB
	static void HSVToRGB(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& H = *static_cast<double*>(Args[1]);
		const auto& S = *static_cast<double*>(Args[2]);
		const auto& V = *static_cast<double*>(Args[3]);
		
		FLinearColor Color = FLinearColor::MakeFromHSV8(
			static_cast<uint8>(FMath::Clamp(H * 255.0, 0.0, 255.0)),
			static_cast<uint8>(FMath::Clamp(S * 255.0, 0.0, 255.0)),
			static_cast<uint8>(FMath::Clamp(V * 255.0, 0.0, 255.0))
		);
		Ret = FVector(Color.R, Color.G, Color.B);
	}
	
	// rgbtohsv(r, g, b) - RGB转HSV
	static void RGBToHSV(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& R = *static_cast<double*>(Args[1]);
		const auto& G = *static_cast<double*>(Args[2]);
		const auto& B = *static_cast<double*>(Args[3]);
		
		FLinearColor Color(R, G, B);
		FLinearColor HSV = Color.LinearRGBToHSV();
		Ret = FVector(HSV.R / 360.0, HSV.G, HSV.B);
	}
	
	// hsvtorgb(hsv) - HSV向量转RGB
	static void HSVToRGBV(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& HSV = *static_cast<FVector*>(Args[1]);
		
		FLinearColor Color = FLinearColor::MakeFromHSV8(
			static_cast<uint8>(FMath::Clamp(HSV.X * 255.0, 0.0, 255.0)),
			static_cast<uint8>(FMath::Clamp(HSV.Y * 255.0, 0.0, 255.0)),
			static_cast<uint8>(FMath::Clamp(HSV.Z * 255.0, 0.0, 255.0))
		);
		Ret = FVector(Color.R, Color.G, Color.B);
	}
	
	// rgbtohsv(rgb) - RGB向量转HSV
	static void RGBToHSVV(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& RGB = *static_cast<FVector*>(Args[1]);
		
		FLinearColor Color(RGB.X, RGB.Y, RGB.Z);
		FLinearColor HSV = Color.LinearRGBToHSV();
		Ret = FVector(HSV.R / 360.0, HSV.G, HSV.B);
	}
	
	// luminance(rgb) - 计算亮度
	static void Luminance(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& RGB = *static_cast<FVector*>(Args[1]);
		Ret = 0.2126 * RGB.X + 0.7152 * RGB.Y + 0.0722 * RGB.Z;
	}
	
	// complement(rgb) - 互补色
	static void Complement(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& RGB = *static_cast<FVector*>(Args[1]);
		Ret = FVector(1.0 - RGB.X, 1.0 - RGB.Y, 1.0 - RGB.Z);
	}
};
