// Copyright VexKit. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"

// ============================================================================
// 噪声函数
// ============================================================================

struct TVexNoise {
	static void Noise1D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& X = *static_cast<double*>(Args[1]);
		int32 Xi = FMath::FloorToInt(X);
		double Xf = X - Xi;
		double u = Xf * Xf * (3.0 - 2.0 * Xf);
		FRandomStream S0(Xi), S1(Xi + 1);
		Ret = FMath::Lerp(S0.FRand(), S1.FRand(), u);
	}
	
	static void Noise2D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& P = *static_cast<FVector2D*>(Args[1]);
		int32 Xi = FMath::FloorToInt(P.X), Yi = FMath::FloorToInt(P.Y);
		double Xf = P.X - Xi, Yf = P.Y - Yi;
		double u = Xf * Xf * (3.0 - 2.0 * Xf);
		double v = Yf * Yf * (3.0 - 2.0 * Yf);
		auto Hash = [](int32 x, int32 y) { return (x * 73856093) ^ (y * 19349663); };
		FRandomStream S00(Hash(Xi,Yi)), S10(Hash(Xi+1,Yi)), S01(Hash(Xi,Yi+1)), S11(Hash(Xi+1,Yi+1));
		double n00 = S00.FRand(), n10 = S10.FRand(), n01 = S01.FRand(), n11 = S11.FRand();
		Ret = FMath::Lerp(FMath::Lerp(n00, n10, u), FMath::Lerp(n01, n11, u), v);
	}
	
	static void Noise3D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& P = *static_cast<FVector*>(Args[1]);
		int32 Xi = FMath::FloorToInt(P.X), Yi = FMath::FloorToInt(P.Y), Zi = FMath::FloorToInt(P.Z);
		double Xf = P.X - Xi, Yf = P.Y - Yi, Zf = P.Z - Zi;
		double u = Xf * Xf * (3.0 - 2.0 * Xf);
		double v = Yf * Yf * (3.0 - 2.0 * Yf);
		double w = Zf * Zf * (3.0 - 2.0 * Zf);
		auto Hash = [](int32 x, int32 y, int32 z) { return (x * 73856093) ^ (y * 19349663) ^ (z * 83492791); };
		double n[8];
		for (int i = 0; i < 8; ++i) {
			FRandomStream S(Hash(Xi + (i&1), Yi + ((i>>1)&1), Zi + ((i>>2)&1)));
			n[i] = S.FRand();
		}
		double n00 = FMath::Lerp(n[0], n[1], u), n10 = FMath::Lerp(n[2], n[3], u);
		double n01 = FMath::Lerp(n[4], n[5], u), n11 = FMath::Lerp(n[6], n[7], u);
		Ret = FMath::Lerp(FMath::Lerp(n00, n10, v), FMath::Lerp(n01, n11, v), w);
	}
	
	static void Noise4D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& P = *static_cast<FVector4*>(Args[1]);
		FVector P3(P.X + P.W * 0.1, P.Y + P.W * 0.2, P.Z + P.W * 0.3);
		TArray<void*> Args3 = { &Ret, &P3 };
		Noise3D(Args3);
	}
	
	static void CurlNoise1D(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& X = *static_cast<double*>(Args[1]);
		const double Eps = 0.001;
		double N0, N1;
		TArray<void*> A0 = { &N0, const_cast<double*>(&X) };
		double X1 = X + Eps;
		TArray<void*> A1 = { &N1, &X1 };
		Noise1D(A0); Noise1D(A1);
		double Dx = (N1 - N0) / Eps;
		Ret = FVector(-Dx, Dx, 0.0).GetSafeNormal();
	}
	
	static void CurlNoise3D(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& P = *static_cast<FVector*>(Args[1]);
		const double Eps = 0.001;
		auto SampleNoise = [](const FVector& Pos) {
			double R;
			TArray<void*> A = { &R, const_cast<FVector*>(&Pos) };
			Noise3D(A);
			return R;
		};
		double DnDy = (SampleNoise(P + FVector(0,Eps,0)) - SampleNoise(P - FVector(0,Eps,0))) / (2*Eps);
		double DnDz = (SampleNoise(P + FVector(0,0,Eps)) - SampleNoise(P - FVector(0,0,Eps))) / (2*Eps);
		double DnDx = (SampleNoise(P + FVector(Eps,0,0)) - SampleNoise(P - FVector(Eps,0,0))) / (2*Eps);
		Ret = FVector(DnDz - DnDy, DnDx - DnDz, DnDy - DnDx);
	}
	
	static void PNoise1D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& X = *static_cast<double*>(Args[1]);
		const auto& Period = *static_cast<double*>(Args[2]);
		double Xp = (Period > 0) ? FMath::Fmod(X, Period) : X;
		TArray<void*> A = { &Ret, &Xp };
		Noise1D(A);
	}
	
	static void PNoise2D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& P = *static_cast<FVector2D*>(Args[1]);
		const auto& Period = *static_cast<FVector2D*>(Args[2]);
		FVector2D Pp(
			(Period.X > 0) ? FMath::Fmod(P.X, Period.X) : P.X,
			(Period.Y > 0) ? FMath::Fmod(P.Y, Period.Y) : P.Y
		);
		TArray<void*> A = { &Ret, &Pp };
		Noise2D(A);
	}
	
	static void PNoise3D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& P = *static_cast<FVector*>(Args[1]);
		const auto& Period = *static_cast<FVector*>(Args[2]);
		FVector Pp(
			(Period.X > 0) ? FMath::Fmod(P.X, Period.X) : P.X,
			(Period.Y > 0) ? FMath::Fmod(P.Y, Period.Y) : P.Y,
			(Period.Z > 0) ? FMath::Fmod(P.Z, Period.Z) : P.Z
		);
		TArray<void*> A = { &Ret, &Pp };
		Noise3D(A);
	}
	
	static void VNoise2D(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& P = *static_cast<FVector2D*>(Args[1]);
		double N1, N2, N3;
		FVector2D P1 = P, P2 = P + FVector2D(17.3, 31.7), P3 = P + FVector2D(47.1, 83.9);
		TArray<void*> A1 = { &N1, &P1 }, A2 = { &N2, &P2 }, A3 = { &N3, &P3 };
		Noise2D(A1); Noise2D(A2); Noise2D(A3);
		Ret = FVector(N1, N2, N3);
	}
	
	static void VNoise3D(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& P = *static_cast<FVector*>(Args[1]);
		double N1, N2, N3;
		FVector P1 = P, P2 = P + FVector(17.3, 31.7, 47.1), P3 = P + FVector(83.9, 97.3, 113.7);
		TArray<void*> A1 = { &N1, &P1 }, A2 = { &N2, &P2 }, A3 = { &N3, &P3 };
		Noise3D(A1); Noise3D(A2); Noise3D(A3);
		Ret = FVector(N1, N2, N3);
	}
	
	static void SNoise2D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& P = *static_cast<FVector2D*>(Args[1]);
		const double F2 = 0.5 * (FMath::Sqrt(3.0) - 1.0);
		double S = (P.X + P.Y) * F2;
		FVector2D Skewed(P.X + S, P.Y + S);
		TArray<void*> A = { &Ret, &Skewed };
		Noise2D(A);
		Ret = Ret * 2.0 - 1.0;
	}
	
	static void SNoise3D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& P = *static_cast<FVector*>(Args[1]);
		const double F3 = 1.0 / 3.0;
		double S = (P.X + P.Y + P.Z) * F3;
		FVector Skewed(P.X + S, P.Y + S, P.Z + S);
		TArray<void*> A = { &Ret, &Skewed };
		Noise3D(A);
		Ret = Ret * 2.0 - 1.0;
	}
	
	static void WNoise2D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& P = *static_cast<FVector2D*>(Args[1]);
		
		int32 Xi = FMath::FloorToInt(P.X), Yi = FMath::FloorToInt(P.Y);
		double MinDist = TNumericLimits<double>::Max();
		
		for (int32 Dx = -1; Dx <= 1; ++Dx) {
			for (int32 Dy = -1; Dy <= 1; ++Dy) {
				int32 Cx = Xi + Dx, Cy = Yi + Dy;
				int32 Hash = (Cx * 73856093) ^ (Cy * 19349663);
				FRandomStream S(Hash);
				FVector2D CellPt(Cx + S.FRand(), Cy + S.FRand());
				double D = FVector2D::DistSquared(P, CellPt);
				if (D < MinDist) MinDist = D;
			}
		}
		Ret = FMath::Sqrt(MinDist);
	}
	
	static void WNoise3D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& P = *static_cast<FVector*>(Args[1]);
		
		int32 Xi = FMath::FloorToInt(P.X), Yi = FMath::FloorToInt(P.Y), Zi = FMath::FloorToInt(P.Z);
		double MinDist = TNumericLimits<double>::Max();
		
		for (int32 Dx = -1; Dx <= 1; ++Dx) {
			for (int32 Dy = -1; Dy <= 1; ++Dy) {
				for (int32 Dz = -1; Dz <= 1; ++Dz) {
					int32 Cx = Xi + Dx, Cy = Yi + Dy, Cz = Zi + Dz;
					int32 Hash = (Cx * 73856093) ^ (Cy * 19349663) ^ (Cz * 83492791);
					FRandomStream S(Hash);
					FVector CellPt(Cx + S.FRand(), Cy + S.FRand(), Cz + S.FRand());
					double D = FVector::DistSquared(P, CellPt);
					if (D < MinDist) MinDist = D;
				}
			}
		}
		Ret = FMath::Sqrt(MinDist);
	}
	
	static void ONoise2D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& P = *static_cast<FVector2D*>(Args[1]);
		const auto& Octaves = *static_cast<int64*>(Args[2]);
		
		Ret = 0.0;
		double Amp = 1.0, Freq = 1.0, TotalAmp = 0.0;
		for (int64 I = 0; I < Octaves; ++I) {
			FVector2D Pp = P * Freq;
			double N;
			TArray<void*> A = { &N, &Pp };
			Noise2D(A);
			Ret += N * Amp;
			TotalAmp += Amp;
			Amp *= 0.5;
			Freq *= 2.0;
		}
		if (TotalAmp > 0) Ret /= TotalAmp;
	}
	
	static void ONoise3D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& P = *static_cast<FVector*>(Args[1]);
		const auto& Octaves = *static_cast<int64*>(Args[2]);
		
		Ret = 0.0;
		double Amp = 1.0, Freq = 1.0, TotalAmp = 0.0;
		for (int64 I = 0; I < Octaves; ++I) {
			FVector Pp = P * Freq;
			double N;
			TArray<void*> A = { &N, &Pp };
			Noise3D(A);
			Ret += N * Amp;
			TotalAmp += Amp;
			Amp *= 0.5;
			Freq *= 2.0;
		}
		if (TotalAmp > 0) Ret /= TotalAmp;
	}
	
	static void FlowNoise2D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& P = *static_cast<FVector2D*>(Args[1]);
		const auto& Flow = *static_cast<double*>(Args[2]);
		
		FVector2D Pp(P.X + FMath::Cos(Flow * PI * 2.0) * 0.5, P.Y + FMath::Sin(Flow * PI * 2.0) * 0.5);
		TArray<void*> A = { &Ret, &Pp };
		Noise2D(A);
	}
	
	static void FlowNoise3D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& P = *static_cast<FVector*>(Args[1]);
		const auto& Flow = *static_cast<double*>(Args[2]);
		
		double Angle = Flow * PI * 2.0;
		FVector Pp(P.X + FMath::Cos(Angle) * 0.5, P.Y + FMath::Sin(Angle) * 0.5, P.Z + Flow * 0.3);
		TArray<void*> A = { &Ret, &Pp };
		Noise3D(A);
	}
	
	static void Turbulence2D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& P = *static_cast<FVector2D*>(Args[1]);
		const auto& Octaves = *static_cast<int64*>(Args[2]);
		
		Ret = 0.0;
		double Amp = 1.0, Freq = 1.0, TotalAmp = 0.0;
		for (int64 I = 0; I < Octaves; ++I) {
			FVector2D Pp = P * Freq;
			double N;
			TArray<void*> A = { &N, &Pp };
			Noise2D(A);
			Ret += FMath::Abs(N * 2.0 - 1.0) * Amp;
			TotalAmp += Amp;
			Amp *= 0.5;
			Freq *= 2.0;
		}
		if (TotalAmp > 0) Ret /= TotalAmp;
	}
	
	static void Turbulence3D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& P = *static_cast<FVector*>(Args[1]);
		const auto& Octaves = *static_cast<int64*>(Args[2]);
		
		Ret = 0.0;
		double Amp = 1.0, Freq = 1.0, TotalAmp = 0.0;
		for (int64 I = 0; I < Octaves; ++I) {
			FVector Pp = P * Freq;
			double N;
			TArray<void*> A = { &N, &Pp };
			Noise3D(A);
			Ret += FMath::Abs(N * 2.0 - 1.0) * Amp;
			TotalAmp += Amp;
			Amp *= 0.5;
			Freq *= 2.0;
		}
		if (TotalAmp > 0) Ret /= TotalAmp;
	}
	
	// xnoise - Simplex noise (更快的噪声)
	static void XNoise2D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& P = *static_cast<FVector2D*>(Args[1]);
		// 使用SNoise作为实现
		TArray<void*> A = { &Ret, const_cast<FVector2D*>(&P) };
		SNoise2D(A);
		Ret = Ret * 0.5 + 0.5; // 归一化到0-1
	}
	
	static void XNoise3D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& P = *static_cast<FVector*>(Args[1]);
		TArray<void*> A = { &Ret, const_cast<FVector*>(&P) };
		SNoise3D(A);
		Ret = Ret * 0.5 + 0.5;
	}
	
	// anoise - 抗锯齿噪声 (使用多重采样)
	static void ANoise2D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& P = *static_cast<FVector2D*>(Args[1]);
		const auto& Width = *static_cast<double*>(Args[2]);
		
		if (Width < 0.001) {
			TArray<void*> A = { &Ret, const_cast<FVector2D*>(&P) };
			Noise2D(A);
			return;
		}
		
		// 4x采样
		double Sum = 0.0;
		double Offsets[] = { -0.25, 0.25 };
		for (int32 I = 0; I < 2; ++I) {
			for (int32 J = 0; J < 2; ++J) {
				FVector2D Pp(P.X + Offsets[I] * Width, P.Y + Offsets[J] * Width);
				double N;
				TArray<void*> A = { &N, &Pp };
				Noise2D(A);
				Sum += N;
			}
		}
		Ret = Sum * 0.25;
	}
	
	static void ANoise3D(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& P = *static_cast<FVector*>(Args[1]);
		const auto& Width = *static_cast<double*>(Args[2]);
		
		if (Width < 0.001) {
			TArray<void*> A = { &Ret, const_cast<FVector*>(&P) };
			Noise3D(A);
			return;
		}
		
		// 8x采样
		double Sum = 0.0;
		double Offsets[] = { -0.25, 0.25 };
		for (int32 I = 0; I < 2; ++I) {
			for (int32 J = 0; J < 2; ++J) {
				for (int32 K = 0; K < 2; ++K) {
					FVector Pp(P.X + Offsets[I] * Width, P.Y + Offsets[J] * Width, P.Z + Offsets[K] * Width);
					double N;
					TArray<void*> A = { &N, &Pp };
					Noise3D(A);
					Sum += N;
				}
			}
		}
		Ret = Sum * 0.125;
	}
	
	// mwnoise - 多权重Worley噪声 (返回最近两个距离)
	static void MWNoise2D(TArray<void*>& Args) {
		auto& Ret1 = *static_cast<double*>(Args[0]);
		auto& Ret2 = *static_cast<double*>(Args[1]);
		const auto& P = *static_cast<FVector2D*>(Args[2]);
		
		int32 Xi = FMath::FloorToInt(P.X), Yi = FMath::FloorToInt(P.Y);
		double Dist1 = TNumericLimits<double>::Max();
		double Dist2 = TNumericLimits<double>::Max();
		
		for (int32 Dx = -1; Dx <= 1; ++Dx) {
			for (int32 Dy = -1; Dy <= 1; ++Dy) {
				int32 Cx = Xi + Dx, Cy = Yi + Dy;
				int32 Hash = (Cx * 73856093) ^ (Cy * 19349663);
				FRandomStream S(Hash);
				FVector2D CellPt(Cx + S.FRand(), Cy + S.FRand());
				double D = FVector2D::DistSquared(P, CellPt);
				if (D < Dist1) { Dist2 = Dist1; Dist1 = D; }
				else if (D < Dist2) { Dist2 = D; }
			}
		}
		Ret1 = FMath::Sqrt(Dist1);
		Ret2 = FMath::Sqrt(Dist2);
	}
	
	static void MWNoise3D(TArray<void*>& Args) {
		auto& Ret1 = *static_cast<double*>(Args[0]);
		auto& Ret2 = *static_cast<double*>(Args[1]);
		const auto& P = *static_cast<FVector*>(Args[2]);
		
		int32 Xi = FMath::FloorToInt(P.X), Yi = FMath::FloorToInt(P.Y), Zi = FMath::FloorToInt(P.Z);
		double Dist1 = TNumericLimits<double>::Max();
		double Dist2 = TNumericLimits<double>::Max();
		
		for (int32 Dx = -1; Dx <= 1; ++Dx) {
			for (int32 Dy = -1; Dy <= 1; ++Dy) {
				for (int32 Dz = -1; Dz <= 1; ++Dz) {
					int32 Cx = Xi + Dx, Cy = Yi + Dy, Cz = Zi + Dz;
					int32 Hash = (Cx * 73856093) ^ (Cy * 19349663) ^ (Cz * 83492791);
					FRandomStream S(Hash);
					FVector CellPt(Cx + S.FRand(), Cy + S.FRand(), Cz + S.FRand());
					double D = FVector::DistSquared(P, CellPt);
					if (D < Dist1) { Dist2 = Dist1; Dist1 = D; }
					else if (D < Dist2) { Dist2 = D; }
				}
			}
		}
		Ret1 = FMath::Sqrt(Dist1);
		Ret2 = FMath::Sqrt(Dist2);
	}
};