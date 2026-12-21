// Copyright Epic Games, Inc. All Rights Reserved.
// VexKit - 曲线和UV函数

#pragma once

#include "CoreMinimal.h"
#include "VexKitFunctionTypes.h"

// ============================================================================
// UV/纹理函数
// ============================================================================

struct TVexUV {
	// uvsample(geo, attrib, primnum, uv) - 在UV空间采样属性
	static void UVSampleF(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Attrib = *static_cast<FString*>(Args[2]);
		const auto& PrimNum = *static_cast<int64*>(Args[3]);
		const auto& UV = *static_cast<FVector2D*>(Args[4]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[5]);
		
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() < 3) { Ret = 0.0; return; }
		
		// 使用重心坐标插值
		double U = UV.X, V = UV.Y, W = 1.0 - U - V;
		double V0 = VexKit_Func::Attribute::GetPointAttrib<double>(VCI, Attrib, Pts[0], Geo);
		double V1 = VexKit_Func::Attribute::GetPointAttrib<double>(VCI, Attrib, Pts.Num() > 1 ? Pts[1] : Pts[0], Geo);
		double V2 = VexKit_Func::Attribute::GetPointAttrib<double>(VCI, Attrib, Pts.Num() > 2 ? Pts[2] : Pts[0], Geo);
		Ret = W * V0 + U * V1 + V * V2;
	}
	
	static void UVSampleV(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Attrib = *static_cast<FString*>(Args[2]);
		const auto& PrimNum = *static_cast<int64*>(Args[3]);
		const auto& UV = *static_cast<FVector2D*>(Args[4]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[5]);
		
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() < 3) { Ret = FVector::ZeroVector; return; }
		
		double U = UV.X, V = UV.Y, W = 1.0 - U - V;
		FVector V0 = VexKit_Func::Attribute::GetPointAttrib<FVector>(VCI, Attrib, Pts[0], Geo);
		FVector V1 = VexKit_Func::Attribute::GetPointAttrib<FVector>(VCI, Attrib, Pts.Num() > 1 ? Pts[1] : Pts[0], Geo);
		FVector V2 = VexKit_Func::Attribute::GetPointAttrib<FVector>(VCI, Attrib, Pts.Num() > 2 ? Pts[2] : Pts[0], Geo);
		Ret = W * V0 + U * V1 + V * V2;
	}
	
	// uvdist(geo, uvattrib, uv) - 找到UV空间中最近的点并返回距离
	static void UVDist(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& UVAttrib = *static_cast<FString*>(Args[2]);
		const auto& UV = *static_cast<FVector2D*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		Ret = TNumericLimits<double>::Max();
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			FVector2D PtUV = VexKit_Func::Attribute::GetPointAttrib<FVector2D>(VCI, UVAttrib, I, Geo);
			double D = FVector2D::Distance(UV, PtUV);
			if (D < Ret) Ret = D;
		}
		if (NumPt == 0) Ret = 0.0;
	}
	
	// uvdist(geo, uvattrib, uv, &primnum, &primuv) - 找到UV空间中最近的prim
	static void UVDistPrim(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& UVAttrib = *static_cast<FString*>(Args[2]);
		const auto& UV = *static_cast<FVector2D*>(Args[3]);
		auto& OutPrimNum = *static_cast<int64*>(Args[4]);
		auto& OutPrimUV = *static_cast<FVector2D*>(Args[5]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[6]);
		
		Ret = TNumericLimits<double>::Max();
		OutPrimNum = -1;
		OutPrimUV = FVector2D::ZeroVector;
		
		int64 NumPrim = VexKit_Func::Topology::GetNumPrim(VCI, Geo);
		for (int64 PrimId = 0; PrimId < NumPrim; ++PrimId) {
			TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimId, Geo);
			if (Pts.Num() < 3) continue;
			
			// 获取prim顶点的UV
			FVector2D UV0 = VexKit_Func::Attribute::GetPointAttrib<FVector2D>(VCI, UVAttrib, Pts[0], Geo);
			FVector2D UV1 = VexKit_Func::Attribute::GetPointAttrib<FVector2D>(VCI, UVAttrib, Pts[1], Geo);
			FVector2D UV2 = VexKit_Func::Attribute::GetPointAttrib<FVector2D>(VCI, UVAttrib, Pts[2], Geo);
			
			// 计算到三角形的最近点
			FVector2D Centroid = (UV0 + UV1 + UV2) / 3.0;
			double D = FVector2D::Distance(UV, Centroid);
			if (D < Ret) {
				Ret = D;
				OutPrimNum = PrimId;
				// 计算重心坐标
				FVector2D V0 = UV1 - UV0, V1 = UV2 - UV0, V2 = UV - UV0;
				double D00 = FVector2D::DotProduct(V0, V0);
				double D01 = FVector2D::DotProduct(V0, V1);
				double D11 = FVector2D::DotProduct(V1, V1);
				double D20 = FVector2D::DotProduct(V2, V0);
				double D21 = FVector2D::DotProduct(V2, V1);
				double Denom = D00 * D11 - D01 * D01;
				if (FMath::Abs(Denom) > SMALL_NUMBER) {
					OutPrimUV.X = (D11 * D20 - D01 * D21) / Denom;
					OutPrimUV.Y = (D00 * D21 - D01 * D20) / Denom;
				}
			}
		}
	}
};

// ============================================================================
// 曲线函数
// ============================================================================

struct TVexCurve {
	// curvature(geo, primnum, u) - 计算曲线在u处的曲率
	static void Curvature(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		const auto& U = *static_cast<double*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() < 3) { Ret = 0.0; return; }
		
		// 找到u对应的位置
		double TotalLen = 0.0;
		TArray<double> SegLens;
		for (int32 I = 0; I < Pts.Num() - 1; ++I) {
			FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[I], Geo);
			FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[I + 1], Geo);
			SegLens.Add(FVector::Dist(P0, P1));
			TotalLen += SegLens.Last();
		}
		
		double TargetLen = FMath::Clamp(U, 0.0, 1.0) * TotalLen;
		double AccLen = 0.0;
		int32 SegIdx = 0;
		for (; SegIdx < SegLens.Num() - 1; ++SegIdx) {
			if (AccLen + SegLens[SegIdx] >= TargetLen) break;
			AccLen += SegLens[SegIdx];
		}
		
		// 使用三点计算曲率
		int32 Idx = FMath::Clamp(SegIdx, 1, Pts.Num() - 2);
		FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[Idx - 1], Geo);
		FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[Idx], Geo);
		FVector P2 = VexKit_Func::Attribute::GetP(VCI, Pts[Idx + 1], Geo);
		
		FVector T1 = (P1 - P0).GetSafeNormal();
		FVector T2 = (P2 - P1).GetSafeNormal();
		FVector DT = T2 - T1;
		double Ds = (FVector::Dist(P0, P1) + FVector::Dist(P1, P2)) * 0.5;
		Ret = (Ds > SMALL_NUMBER) ? DT.Size() / Ds : 0.0;
	}
	
	// curvept(geo, primnum, u) - 获取曲线在u处的点位置
	static void CurvePt(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		const auto& U = *static_cast<double*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() == 0) { Ret = FVector::ZeroVector; return; }
		if (Pts.Num() == 1) { Ret = VexKit_Func::Attribute::GetP(VCI, Pts[0], Geo); return; }
		
		// 计算总弧长
		double TotalLen = 0.0;
		TArray<double> SegLens;
		for (int32 I = 0; I < Pts.Num() - 1; ++I) {
			FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[I], Geo);
			FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[I + 1], Geo);
			SegLens.Add(FVector::Dist(P0, P1));
			TotalLen += SegLens.Last();
		}
		
		double TargetLen = FMath::Clamp(U, 0.0, 1.0) * TotalLen;
		double AccLen = 0.0;
		for (int32 I = 0; I < SegLens.Num(); ++I) {
			if (AccLen + SegLens[I] >= TargetLen) {
				double T = (SegLens[I] > SMALL_NUMBER) ? (TargetLen - AccLen) / SegLens[I] : 0.0;
				FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[I], Geo);
				FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[I + 1], Geo);
				Ret = FMath::Lerp(P0, P1, T);
				return;
			}
			AccLen += SegLens[I];
		}
		Ret = VexKit_Func::Attribute::GetP(VCI, Pts.Last(), Geo);
	}
	
	// bezier(t, p0, p1, p2, p3) - 三次Bezier插值
	static void Bezier4(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& T = *static_cast<double*>(Args[1]);
		const auto& P0 = *static_cast<FVector*>(Args[2]);
		const auto& P1 = *static_cast<FVector*>(Args[3]);
		const auto& P2 = *static_cast<FVector*>(Args[4]);
		const auto& P3 = *static_cast<FVector*>(Args[5]);
		
		double U = 1.0 - T;
		double U2 = U * U, U3 = U2 * U;
		double T2 = T * T, T3 = T2 * T;
		Ret = U3 * P0 + 3.0 * U2 * T * P1 + 3.0 * U * T2 * P2 + T3 * P3;
	}
	
	// bezier(t, pts[]) - 通用Bezier插值
	static void BezierN(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& T = *static_cast<double*>(Args[1]);
		const auto& Pts = *static_cast<TArray<FVector>*>(Args[2]);
		
		if (Pts.Num() == 0) { Ret = FVector::ZeroVector; return; }
		if (Pts.Num() == 1) { Ret = Pts[0]; return; }
		
		// De Casteljau算法
		TArray<FVector> Temp = Pts;
		for (int32 R = 1; R < Pts.Num(); ++R) {
			for (int32 I = 0; I < Pts.Num() - R; ++I) {
				Temp[I] = FMath::Lerp(Temp[I], Temp[I + 1], T);
			}
		}
		Ret = Temp[0];
	}
	
	// curvetan(geo, primnum, u) - 获取曲线在u处的切线
	static void CurveTan(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		const auto& U = *static_cast<double*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() < 2) { Ret = FVector::ForwardVector; return; }
		
		// 计算总弧长
		double TotalLen = 0.0;
		TArray<double> SegLens;
		for (int32 I = 0; I < Pts.Num() - 1; ++I) {
			FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[I], Geo);
			FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[I + 1], Geo);
			SegLens.Add(FVector::Dist(P0, P1));
			TotalLen += SegLens.Last();
		}
		
		double TargetLen = FMath::Clamp(U, 0.0, 1.0) * TotalLen;
		double AccLen = 0.0;
		for (int32 I = 0; I < SegLens.Num(); ++I) {
			if (AccLen + SegLens[I] >= TargetLen || I == SegLens.Num() - 1) {
				FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[I], Geo);
				FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[I + 1], Geo);
				Ret = (P1 - P0).GetSafeNormal();
				return;
			}
			AccLen += SegLens[I];
		}
		Ret = FVector::ForwardVector;
	}
};
