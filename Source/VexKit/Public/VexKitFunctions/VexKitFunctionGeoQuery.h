// Copyright Epic Games, Inc. All Rights Reserved.
// VexKit - 几何查询函数

#pragma once

#include "CoreMinimal.h"
#include "VexKitFunctionTypes.h"

// ============================================================================
// 几何查询函数
// ============================================================================

struct TVexGeoQuery {
	// nearpoint(geo, pos) - 找到最近的点
	static void NearPoint(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Pos = *static_cast<FVector*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		Ret = -1;
		double MinDist2 = TNumericLimits<double>::Max();
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			const FVector& P = VexKit_Func::Attribute::GetP(VCI, I, Geo);
			double D2 = FVector::DistSquared(Pos, P);
			if (D2 < MinDist2) { MinDist2 = D2; Ret = I; }
		}
	}
	
	// nearpoints(geo, pos, maxdist, maxpts) - 找到最近的多个点
	static void NearPoints(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<int64>*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Pos = *static_cast<FVector*>(Args[2]);
		const auto& MaxDist = *static_cast<double*>(Args[3]);
		const auto& MaxPts = *static_cast<int64*>(Args[4]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[5]);
		
		Ret.Empty();
		TArray<TPair<double, int64>> Distances;
		double MaxDist2 = MaxDist * MaxDist;
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			const FVector& P = VexKit_Func::Attribute::GetP(VCI, I, Geo);
			double D2 = FVector::DistSquared(Pos, P);
			if (D2 <= MaxDist2) Distances.Add({D2, I});
		}
		Distances.Sort([](const auto& A, const auto& B) { return A.Key < B.Key; });
		int64 Count = FMath::Min(MaxPts, static_cast<int64>(Distances.Num()));
		for (int64 I = 0; I < Count; ++I) Ret.Add(Distances[I].Value);
	}
	
	// xyzdist(geo, pos) - 到几何体最近表面的距离
	static void XYZDist(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Pos = *static_cast<FVector*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		Ret = TNumericLimits<double>::Max();
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			const FVector& P = VexKit_Func::Attribute::GetP(VCI, I, Geo);
			double D = FVector::Dist(Pos, P);
			if (D < Ret) Ret = D;
		}
	}
	
	// minpos(geo, pos) - 几何体上最近的点位置
	static void MinPos(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Pos = *static_cast<FVector*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		Ret = FVector::ZeroVector;
		double MinDist2 = TNumericLimits<double>::Max();
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			const FVector& P = VexKit_Func::Attribute::GetP(VCI, I, Geo);
			double D2 = FVector::DistSquared(Pos, P);
			if (D2 < MinDist2) { MinDist2 = D2; Ret = P; }
		}
	}
	
	// planepointdistance(plane_origin, plane_normal, point) - 点到平面距离
	static void PlanePointDistance(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Origin = *static_cast<FVector*>(Args[1]);
		const auto& Normal = *static_cast<FVector*>(Args[2]);
		const auto& Point = *static_cast<FVector*>(Args[3]);
		FVector N = Normal.GetSafeNormal();
		Ret = FVector::DotProduct(Point - Origin, N);
	}
	
	// ptlined(pos, lineP0, lineP1) - 点到线段的最近距离
	static void PtLineDist(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Pos = *static_cast<FVector*>(Args[1]);
		const auto& P0 = *static_cast<FVector*>(Args[2]);
		const auto& P1 = *static_cast<FVector*>(Args[3]);
		FVector Line = P1 - P0;
		double Len2 = Line.SizeSquared();
		if (Len2 < SMALL_NUMBER) { Ret = FVector::Dist(Pos, P0); return; }
		double T = FMath::Clamp(FVector::DotProduct(Pos - P0, Line) / Len2, 0.0, 1.0);
		FVector Closest = P0 + T * Line;
		Ret = FVector::Dist(Pos, Closest);
	}
	
	// getbbox(geo) - 获取包围盒 (返回min和max)
	static void GetBBox(TArray<void*>& Args) {
		auto& RetMin = *static_cast<FVector*>(Args[0]);
		auto& RetMax = *static_cast<FVector*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		RetMin = FVector(TNumericLimits<double>::Max());
		RetMax = FVector(TNumericLimits<double>::Lowest());
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			const FVector& P = VexKit_Func::Attribute::GetP(VCI, I, Geo);
			RetMin = RetMin.ComponentMin(P);
			RetMax = RetMax.ComponentMax(P);
		}
		if (NumPt == 0) { RetMin = RetMax = FVector::ZeroVector; }
	}
	
	// getbbox_center(geo) - 获取包围盒中心
	static void GetBBoxCenter(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		
		FVector Min(TNumericLimits<double>::Max()), Max(TNumericLimits<double>::Lowest());
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			const FVector& P = VexKit_Func::Attribute::GetP(VCI, I, Geo);
			Min = Min.ComponentMin(P); Max = Max.ComponentMax(P);
		}
		Ret = (NumPt > 0) ? (Min + Max) * 0.5 : FVector::ZeroVector;
	}
	
	// getbbox_size(geo) - 获取包围盒尺寸
	static void GetBBoxSize(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		
		FVector Min(TNumericLimits<double>::Max()), Max(TNumericLimits<double>::Lowest());
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			const FVector& P = VexKit_Func::Attribute::GetP(VCI, I, Geo);
			Min = Min.ComponentMin(P); Max = Max.ComponentMax(P);
		}
		Ret = (NumPt > 0) ? (Max - Min) : FVector::ZeroVector;
	}
	
	// getbbox_min(geo) - 获取包围盒最小点
	static void GetBBoxMin(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		
		Ret = FVector(TNumericLimits<double>::Max());
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			const FVector& P = VexKit_Func::Attribute::GetP(VCI, I, Geo);
			Ret = Ret.ComponentMin(P);
		}
		if (NumPt == 0) Ret = FVector::ZeroVector;
	}
	
	// getbbox_max(geo) - 获取包围盒最大点
	static void GetBBoxMax(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		
		Ret = FVector(TNumericLimits<double>::Lowest());
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			const FVector& P = VexKit_Func::Attribute::GetP(VCI, I, Geo);
			Ret = Ret.ComponentMax(P);
		}
		if (NumPt == 0) Ret = FVector::ZeroVector;
	}
	
	// relbbox(geo, pos) - 相对包围盒位置 (0-1范围)
	static void RelBBox(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Pos = *static_cast<FVector*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		FVector Min(TNumericLimits<double>::Max()), Max(TNumericLimits<double>::Lowest());
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			const FVector& P = VexKit_Func::Attribute::GetP(VCI, I, Geo);
			Min = Min.ComponentMin(P); Max = Max.ComponentMax(P);
		}
		FVector Size = Max - Min;
		Ret.X = (Size.X > SMALL_NUMBER) ? (Pos.X - Min.X) / Size.X : 0.5;
		Ret.Y = (Size.Y > SMALL_NUMBER) ? (Pos.Y - Min.Y) / Size.Y : 0.5;
		Ret.Z = (Size.Z > SMALL_NUMBER) ? (Pos.Z - Min.Z) / Size.Z : 0.5;
	}
	
	// intersect(geo, rayO, rayD) - 射线与几何体相交，返回primnum (-1表示未命中)
	static void Intersect(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& RayO = *static_cast<FVector*>(Args[2]);
		const auto& RayD = *static_cast<FVector*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		Ret = -1;
		double MinT = TNumericLimits<double>::Max();
		FVector Dir = RayD.GetSafeNormal();
		int64 NumPrim = VexKit_Func::Topology::GetNumPrim(VCI, Geo);
		
		for (int64 PrimId = 0; PrimId < NumPrim; ++PrimId) {
			TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimId, Geo);
			if (Pts.Num() < 3) continue;
			
			// 三角形扇形化测试
			FVector V0 = VexKit_Func::Attribute::GetP(VCI, Pts[0], Geo);
			for (int32 I = 1; I < Pts.Num() - 1; ++I) {
				FVector V1 = VexKit_Func::Attribute::GetP(VCI, Pts[I], Geo);
				FVector V2 = VexKit_Func::Attribute::GetP(VCI, Pts[I + 1], Geo);
				
				// Möller–Trumbore 算法
				FVector E1 = V1 - V0, E2 = V2 - V0;
				FVector H = FVector::CrossProduct(Dir, E2);
				double A = FVector::DotProduct(E1, H);
				if (FMath::Abs(A) < SMALL_NUMBER) continue;
				
				double F = 1.0 / A;
				FVector S = RayO - V0;
				double U = F * FVector::DotProduct(S, H);
				if (U < 0.0 || U > 1.0) continue;
				
				FVector Q = FVector::CrossProduct(S, E1);
				double V = F * FVector::DotProduct(Dir, Q);
				if (V < 0.0 || U + V > 1.0) continue;
				
				double T = F * FVector::DotProduct(E2, Q);
				if (T > SMALL_NUMBER && T < MinT) { MinT = T; Ret = PrimId; }
			}
		}
	}
	
	// primuv(geo, attrib, primnum, uv) - 获取prim上UV位置的属性值
	static void PrimUVF(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Attrib = *static_cast<FString*>(Args[2]);
		const auto& PrimNum = *static_cast<int64*>(Args[3]);
		const auto& UV = *static_cast<FVector2D*>(Args[4]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[5]);
		
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() < 3) { Ret = 0.0; return; }
		// 使用重心坐标插值 (u, v, 1-u-v)
		double U = UV.X, V = UV.Y, W = 1.0 - U - V;
		double V0 = VexKit_Func::Attribute::GetPointAttrib<double>(VCI, Attrib, Pts[0], Geo);
		double V1 = VexKit_Func::Attribute::GetPointAttrib<double>(VCI, Attrib, Pts.Num() > 1 ? Pts[1] : Pts[0], Geo);
		double V2 = VexKit_Func::Attribute::GetPointAttrib<double>(VCI, Attrib, Pts.Num() > 2 ? Pts[2] : Pts[0], Geo);
		Ret = W * V0 + U * V1 + V * V2;
	}
	
	static void PrimUVV(TArray<void*>& Args) {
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
	
	// prim_normal(geo, primnum) - 获取prim的法线
	static void PrimNormal(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() < 3) { Ret = FVector::UpVector; return; }
		FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[0], Geo);
		FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[1], Geo);
		FVector P2 = VexKit_Func::Attribute::GetP(VCI, Pts[2], Geo);
		Ret = FVector::CrossProduct(P1 - P0, P2 - P0).GetSafeNormal();
	}
	
	// curvearclen(geo, primnum, ustart, ustop) - 曲线弧长
	static void CurveArcLen(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		const auto& UStart = *static_cast<double*>(Args[3]);
		const auto& UStop = *static_cast<double*>(Args[4]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[5]);
		
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() < 2) { Ret = 0.0; return; }
		
		// 计算总弧长
		double TotalLen = 0.0;
		TArray<double> SegLens;
		for (int32 I = 0; I < Pts.Num() - 1; ++I) {
			FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[I], Geo);
			FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[I + 1], Geo);
			double SegLen = FVector::Dist(P0, P1);
			SegLens.Add(SegLen);
			TotalLen += SegLen;
		}
		
		// 计算ustart到ustop之间的弧长
		double U0 = FMath::Clamp(UStart, 0.0, 1.0);
		double U1 = FMath::Clamp(UStop, 0.0, 1.0);
		if (U0 > U1) Swap(U0, U1);
		
		double StartDist = U0 * TotalLen;
		double EndDist = U1 * TotalLen;
		Ret = EndDist - StartDist;
	}
	
	// primarea(geo, primnum) - 计算primitive面积
	static void PrimArea(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() < 3) { Ret = 0.0; return; }
		
		// 使用Shoelace公式的3D扩展 (投影到主平面)
		Ret = 0.0;
		FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[0], Geo);
		for (int32 I = 1; I < Pts.Num() - 1; ++I) {
			FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[I], Geo);
			FVector P2 = VexKit_Func::Attribute::GetP(VCI, Pts[I + 1], Geo);
			FVector Cross = FVector::CrossProduct(P1 - P0, P2 - P0);
			Ret += Cross.Size() * 0.5;
		}
	}
	
	// perimeter(geo, primnum) - 计算primitive周长
	static void Perimeter(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() < 2) { Ret = 0.0; return; }
		
		Ret = 0.0;
		for (int32 I = 0; I < Pts.Num() - 1; ++I) {
			FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[I], Geo);
			FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[I + 1], Geo);
			Ret += FVector::Dist(P0, P1);
		}
		// 如果闭合则加上首尾距离
		if (Pts.Num() > 2 && Pts[0] != Pts.Last()) {
			FVector First = VexKit_Func::Attribute::GetP(VCI, Pts[0], Geo);
			FVector Last = VexKit_Func::Attribute::GetP(VCI, Pts.Last(), Geo);
			Ret += FVector::Dist(Last, First);
		}
	}
	
	// prim_barycentre(geo, primnum) - 计算primitive质心
	static void PrimBaryCentre(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() == 0) { Ret = FVector::ZeroVector; return; }
		
		Ret = FVector::ZeroVector;
		for (int64 PtId : Pts) {
			Ret += VexKit_Func::Attribute::GetP(VCI, PtId, Geo);
		}
		Ret /= static_cast<double>(Pts.Num());
	}
	
	// pointnormal(geo, ptnum) - 计算点法线 (平均相邻面法线)
	static void PointNormal(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PtNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		TArray<int64> Prims = VexKit_Func::Topology::GetPointPrims(VCI, PtNum, Geo);
		if (Prims.Num() == 0) { Ret = FVector::UpVector; return; }
		
		Ret = FVector::ZeroVector;
		for (int64 PrimId : Prims) {
			TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimId, Geo);
			if (Pts.Num() < 3) continue;
			FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[0], Geo);
			FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[1], Geo);
			FVector P2 = VexKit_Func::Attribute::GetP(VCI, Pts[2], Geo);
			Ret += FVector::CrossProduct(P1 - P0, P2 - P0).GetSafeNormal();
		}
		Ret = Ret.GetSafeNormal();
		if (Ret.IsNearlyZero()) Ret = FVector::UpVector;
	}
	
	// vertexnormal(geo, vtxnum) - 计算顶点法线
	static void VertexNormal(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& VtxNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		int64 PrimNum = VexKit_Func::Topology::GetVertexPrim(VCI, VtxNum, Geo);
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() < 3) { Ret = FVector::UpVector; return; }
		FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[0], Geo);
		FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[1], Geo);
		FVector P2 = VexKit_Func::Attribute::GetP(VCI, Pts[2], Geo);
		Ret = FVector::CrossProduct(P1 - P0, P2 - P0).GetSafeNormal();
		if (Ret.IsNearlyZero()) Ret = FVector::UpVector;
	}
	
	// pointedge(geo, pt0, pt1) - 获取两点之间的边 (返回半边索引)
	static void PointEdge(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Pt0 = *static_cast<int64*>(Args[2]);
		const auto& Pt1 = *static_cast<int64*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		Ret = -1;
		TArray<int64> Prims0 = VexKit_Func::Topology::GetPointPrims(VCI, Pt0, Geo);
		for (int64 PrimId : Prims0) {
			TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimId, Geo);
			for (int32 I = 0; I < Pts.Num(); ++I) {
				int32 Next = (I + 1) % Pts.Num();
				if ((Pts[I] == Pt0 && Pts[Next] == Pt1) || (Pts[I] == Pt1 && Pts[Next] == Pt0)) {
					Ret = VexKit_Func::Topology::GetPrimVertex(VCI, PrimId, I, Geo);
					return;
				}
			}
		}
	}
	
	// vertexnext(geo, vtxnum) - 获取prim中下一个顶点
	static void VertexNext(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& VtxNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::GetVertexHedgeNext(VCI, VtxNum, Geo);
	}
	
	// vertexprev(geo, vtxnum) - 获取prim中上一个顶点
	static void VertexPrev(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& VtxNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Topology::GetVertexHedgePrev(VCI, VtxNum, Geo);
	}
	
	// nearprim(geo, pos) - 找到最近的primitive
	static void NearPrim(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Pos = *static_cast<FVector*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		Ret = -1;
		double MinDist2 = TNumericLimits<double>::Max();
		int64 NumPrim = VexKit_Func::Topology::GetNumPrim(VCI, Geo);
		for (int64 PrimId = 0; PrimId < NumPrim; ++PrimId) {
			TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimId, Geo);
			if (Pts.Num() == 0) continue;
			// 计算prim质心
			FVector Centroid = FVector::ZeroVector;
			for (int64 PtId : Pts) Centroid += VexKit_Func::Attribute::GetP(VCI, PtId, Geo);
			Centroid /= static_cast<double>(Pts.Num());
			double D2 = FVector::DistSquared(Pos, Centroid);
			if (D2 < MinDist2) { MinDist2 = D2; Ret = PrimId; }
		}
	}
	
	// primuv_pos(geo, primnum, uv) - 获取prim上UV位置的P属性
	static void PrimUVPos(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		const auto& UV = *static_cast<FVector2D*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() < 3) { 
			Ret = (Pts.Num() > 0) ? VexKit_Func::Attribute::GetP(VCI, Pts[0], Geo) : FVector::ZeroVector;
			return; 
		}
		double U = UV.X, V = UV.Y, W = 1.0 - U - V;
		FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[0], Geo);
		FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[1], Geo);
		FVector P2 = VexKit_Func::Attribute::GetP(VCI, Pts[2], Geo);
		Ret = W * P0 + U * P1 + V * P2;
	}
	
	// edgelength(geo, pt0, pt1) - 获取两点之间的边长
	static void EdgeLength(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Pt0 = *static_cast<int64*>(Args[2]);
		const auto& Pt1 = *static_cast<int64*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pt0, Geo);
		FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pt1, Geo);
		Ret = FVector::Dist(P0, P1);
	}
	
	// avgpoint(geo, primnum) - 获取primitive的平均点位置
	static void AvgPoint(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() == 0) { Ret = FVector::ZeroVector; return; }
		Ret = FVector::ZeroVector;
		for (int64 PtId : Pts) Ret += VexKit_Func::Attribute::GetP(VCI, PtId, Geo);
		Ret /= static_cast<double>(Pts.Num());
	}
};

// ============================================================================
// 点云查询函数
// ============================================================================

struct TVexPointCloud {
	// pcfind(geo, pos, radius, maxpts) - 在半径内查找最近的点
	static void PCFind(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<int64>*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Pos = *static_cast<FVector*>(Args[2]);
		const auto& Radius = *static_cast<double*>(Args[3]);
		const auto& MaxPts = *static_cast<int64*>(Args[4]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[5]);
		
		Ret.Empty();
		double Radius2 = Radius * Radius;
		TArray<TPair<double, int64>> Distances;
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			const FVector& P = VexKit_Func::Attribute::GetP(VCI, I, Geo);
			double D2 = FVector::DistSquared(Pos, P);
			if (D2 <= Radius2) Distances.Add({D2, I});
		}
		Distances.Sort([](const auto& A, const auto& B) { return A.Key < B.Key; });
		int64 Count = FMath::Min(MaxPts, static_cast<int64>(Distances.Num()));
		for (int64 I = 0; I < Count; ++I) Ret.Add(Distances[I].Value);
	}
	
	// pcfind_radius(geo, pos, radii, maxpts) - 使用每点不同半径查找
	static void PCFindRadius(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<int64>*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Pos = *static_cast<FVector*>(Args[2]);
		const auto& Radii = *static_cast<TArray<double>*>(Args[3]);
		const auto& MaxPts = *static_cast<int64*>(Args[4]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[5]);
		
		Ret.Empty();
		TArray<TPair<double, int64>> Distances;
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			double R = (I < Radii.Num()) ? Radii[I] : (Radii.Num() > 0 ? Radii.Last() : 1.0);
			const FVector& P = VexKit_Func::Attribute::GetP(VCI, I, Geo);
			double D2 = FVector::DistSquared(Pos, P);
			if (D2 <= R * R) Distances.Add({D2, I});
		}
		Distances.Sort([](const auto& A, const auto& B) { return A.Key < B.Key; });
		int64 Count = FMath::Min(MaxPts, static_cast<int64>(Distances.Num()));
		for (int64 I = 0; I < Count; ++I) Ret.Add(Distances[I].Value);
	}
	
	// pgfind(geo, pos, radius, maxpts, attrib) - 按组过滤的点云查找
	static void PGFind(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<int64>*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Pos = *static_cast<FVector*>(Args[2]);
		const auto& Radius = *static_cast<double*>(Args[3]);
		const auto& MaxPts = *static_cast<int64*>(Args[4]);
		const auto& Group = *static_cast<FString*>(Args[5]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[6]);
		
		Ret.Empty();
		double Radius2 = Radius * Radius;
		TArray<TPair<double, int64>> Distances;
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			if (!VexKit_Func::Attribute::GetPointGroup(VCI, Group, I, Geo)) continue;
			const FVector& P = VexKit_Func::Attribute::GetP(VCI, I, Geo);
			double D2 = FVector::DistSquared(Pos, P);
			if (D2 <= Radius2) Distances.Add({D2, I});
		}
		Distances.Sort([](const auto& A, const auto& B) { return A.Key < B.Key; });
		int64 Count = FMath::Min(MaxPts, static_cast<int64>(Distances.Num()));
		for (int64 I = 0; I < Count; ++I) Ret.Add(Distances[I].Value);
	}
};

// ============================================================================
// 射线/相交函数
// ============================================================================

struct TVexIntersect {
	// intersect_all(geo, rayO, rayD) - 获取射线与所有prim的交点
	static void IntersectAll(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<int64>*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& RayO = *static_cast<FVector*>(Args[2]);
		const auto& RayD = *static_cast<FVector*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		Ret.Empty();
		FVector Dir = RayD.GetSafeNormal();
		int64 NumPrim = VexKit_Func::Topology::GetNumPrim(VCI, Geo);
		
		for (int64 PrimId = 0; PrimId < NumPrim; ++PrimId) {
			TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimId, Geo);
			if (Pts.Num() < 3) continue;
			
			FVector V0 = VexKit_Func::Attribute::GetP(VCI, Pts[0], Geo);
			for (int32 I = 1; I < Pts.Num() - 1; ++I) {
				FVector V1 = VexKit_Func::Attribute::GetP(VCI, Pts[I], Geo);
				FVector V2 = VexKit_Func::Attribute::GetP(VCI, Pts[I + 1], Geo);
				
				FVector E1 = V1 - V0, E2 = V2 - V0;
				FVector H = FVector::CrossProduct(Dir, E2);
				double A = FVector::DotProduct(E1, H);
				if (FMath::Abs(A) < SMALL_NUMBER) continue;
				
				double F = 1.0 / A;
				FVector S = RayO - V0;
				double U = F * FVector::DotProduct(S, H);
				if (U < 0.0 || U > 1.0) continue;
				
				FVector Q = FVector::CrossProduct(S, E1);
				double V = F * FVector::DotProduct(Dir, Q);
				if (V < 0.0 || U + V > 1.0) continue;
				
				double T = F * FVector::DotProduct(E2, Q);
				if (T > SMALL_NUMBER) { Ret.AddUnique(PrimId); break; }
			}
		}
	}
	
	// uvintersect(geo, uvattrib, rayO, rayD) - UV空间射线相交
	static void UVIntersect(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& UVAttrib = *static_cast<FString*>(Args[2]);
		const auto& UV = *static_cast<FVector2D*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		Ret = -1;
		int64 NumPrim = VexKit_Func::Topology::GetNumPrim(VCI, Geo);
		for (int64 PrimId = 0; PrimId < NumPrim; ++PrimId) {
			TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimId, Geo);
			if (Pts.Num() < 3) continue;
			
			FVector2D UV0 = VexKit_Func::Attribute::GetPointAttrib<FVector2D>(VCI, UVAttrib, Pts[0], Geo);
			FVector2D UV1 = VexKit_Func::Attribute::GetPointAttrib<FVector2D>(VCI, UVAttrib, Pts[1], Geo);
			FVector2D UV2 = VexKit_Func::Attribute::GetPointAttrib<FVector2D>(VCI, UVAttrib, Pts[2], Geo);
			
			// 检查点是否在三角形内
			FVector2D V0 = UV1 - UV0, V1 = UV2 - UV0, V2 = UV - UV0;
			double D00 = FVector2D::DotProduct(V0, V0);
			double D01 = FVector2D::DotProduct(V0, V1);
			double D11 = FVector2D::DotProduct(V1, V1);
			double D20 = FVector2D::DotProduct(V2, V0);
			double D21 = FVector2D::DotProduct(V2, V1);
			double Denom = D00 * D11 - D01 * D01;
			if (FMath::Abs(Denom) < SMALL_NUMBER) continue;
			
			double U = (D11 * D20 - D01 * D21) / Denom;
			double V = (D00 * D21 - D01 * D20) / Denom;
			if (U >= 0 && V >= 0 && U + V <= 1) { Ret = PrimId; return; }
		}
	}
	
	// primfind(geo, min, max) - 查找与包围盒相交的primitives
	static void PrimFind(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<int64>*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Min = *static_cast<FVector*>(Args[2]);
		const auto& Max = *static_cast<FVector*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		Ret.Empty();
		int64 NumPrim = VexKit_Func::Topology::GetNumPrim(VCI, Geo);
		for (int64 PrimId = 0; PrimId < NumPrim; ++PrimId) {
			TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimId, Geo);
			bool bIntersects = false;
			for (int64 PtId : Pts) {
				FVector P = VexKit_Func::Attribute::GetP(VCI, PtId, Geo);
				if (P.X >= Min.X && P.X <= Max.X && P.Y >= Min.Y && P.Y <= Max.Y && P.Z >= Min.Z && P.Z <= Max.Z) {
					bIntersects = true; break;
				}
			}
			if (bIntersects) Ret.Add(PrimId);
		}
	}
	
	// pointfind(geo, min, max) - 查找包围盒内的点
	static void PointFind(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<int64>*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Min = *static_cast<FVector*>(Args[2]);
		const auto& Max = *static_cast<FVector*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		Ret.Empty();
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			FVector P = VexKit_Func::Attribute::GetP(VCI, I, Geo);
			if (P.X >= Min.X && P.X <= Max.X && P.Y >= Min.Y && P.Y <= Max.Y && P.Z >= Min.Z && P.Z <= Max.Z) {
				Ret.Add(I);
			}
		}
	}
};

// ============================================================================
// 距离/测量函数
// ============================================================================

struct TVexMeasure {
	// surfacedist(geo, start, end) - 沿表面的测地距离 (简化版)
	static void SurfaceDist(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Start = *static_cast<int64*>(Args[2]);
		const auto& End = *static_cast<int64*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		// 简化实现: 使用Dijkstra算法
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		if (Start < 0 || Start >= NumPt || End < 0 || End >= NumPt) { Ret = -1.0; return; }
		
		TArray<double> Dist; Dist.SetNum(NumPt);
		TArray<bool> Visited; Visited.SetNum(NumPt);
		for (int64 I = 0; I < NumPt; ++I) { Dist[I] = TNumericLimits<double>::Max(); Visited[I] = false; }
		Dist[Start] = 0.0;
		
		for (int64 Iter = 0; Iter < NumPt; ++Iter) {
			int64 U = -1;
			double MinD = TNumericLimits<double>::Max();
			for (int64 I = 0; I < NumPt; ++I) {
				if (!Visited[I] && Dist[I] < MinD) { MinD = Dist[I]; U = I; }
			}
			if (U < 0 || U == End) break;
			Visited[U] = true;
			
			TArray<int64> Neighbors = VexKit_Func::Topology::GetPointNeighborPoints(VCI, U, Geo);
			FVector PU = VexKit_Func::Attribute::GetP(VCI, U, Geo);
			for (int64 V : Neighbors) {
				if (Visited[V]) continue;
				FVector PV = VexKit_Func::Attribute::GetP(VCI, V, Geo);
				double D = Dist[U] + FVector::Dist(PU, PV);
				if (D < Dist[V]) Dist[V] = D;
			}
		}
		Ret = Dist[End];
	}
	
	// primduv(geo, primnum, u, v, du, dv) - 计算prim上UV处的偏导数
	static void PrimDUV(TArray<void*>& Args) {
		auto& RetDU = *static_cast<FVector*>(Args[0]);
		auto& RetDV = *static_cast<FVector*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		const auto& PrimNum = *static_cast<int64*>(Args[3]);
		const auto& UV = *static_cast<FVector2D*>(Args[4]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[5]);
		
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() < 3) { RetDU = RetDV = FVector::ZeroVector; return; }
		
		FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[0], Geo);
		FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[1], Geo);
		FVector P2 = VexKit_Func::Attribute::GetP(VCI, Pts[2], Geo);
		
		RetDU = P1 - P0;
		RetDV = P2 - P0;
	}
	
	// solidangle(geo, pos) - 计算从pos看geo的立体角
	static void SolidAngle(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Pos = *static_cast<FVector*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		Ret = 0.0;
		int64 NumPrim = VexKit_Func::Topology::GetNumPrim(VCI, Geo);
		for (int64 PrimId = 0; PrimId < NumPrim; ++PrimId) {
			TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimId, Geo);
			if (Pts.Num() < 3) continue;
			
			FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[0], Geo);
			for (int32 I = 1; I < Pts.Num() - 1; ++I) {
				FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[I], Geo);
				FVector P2 = VexKit_Func::Attribute::GetP(VCI, Pts[I + 1], Geo);
				
				FVector A = (P0 - Pos).GetSafeNormal();
				FVector B = (P1 - Pos).GetSafeNormal();
				FVector C = (P2 - Pos).GetSafeNormal();
				
				// 球面三角形立体角
				double AB = FMath::Acos(FMath::Clamp(FVector::DotProduct(A, B), -1.0, 1.0));
				double BC = FMath::Acos(FMath::Clamp(FVector::DotProduct(B, C), -1.0, 1.0));
				double CA = FMath::Acos(FMath::Clamp(FVector::DotProduct(C, A), -1.0, 1.0));
				double S = (AB + BC + CA) * 0.5;
				double Tan4 = FMath::Tan(S * 0.5) * FMath::Tan((S - AB) * 0.5) * FMath::Tan((S - BC) * 0.5) * FMath::Tan((S - CA) * 0.5);
				if (Tan4 > 0) Ret += 4.0 * FMath::Atan(FMath::Sqrt(Tan4));
			}
		}
	}
};

// ============================================================================
// 曲线/多边形辅助函数
// ============================================================================

struct TVexPolyHelper {
	// polyneighbours(geo, primnum) - 获取相邻的primitives
	static void PolyNeighbours(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<int64>*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		Ret.Empty();
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		TSet<int64> NeighborSet;
		for (int64 PtId : Pts) {
			TArray<int64> PtPrims = VexKit_Func::Topology::GetPointPrims(VCI, PtId, Geo);
			for (int64 P : PtPrims) {
				if (P != PrimNum) NeighborSet.Add(P);
			}
		}
		Ret = NeighborSet.Array();
	}
	
	// primuvconvert(geo, primnum, uv, mode) - UV坐标转换
	static void PrimUVConvert(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector2D*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		const auto& UV = *static_cast<FVector2D*>(Args[3]);
		const auto& Mode = *static_cast<int64*>(Args[4]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[5]);
		
		// Mode: 0=unit to real, 1=real to unit
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() < 2) { Ret = UV; return; }
		
		// 计算曲线总长度
		double TotalLen = 0.0;
		for (int32 I = 0; I < Pts.Num() - 1; ++I) {
			FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[I], Geo);
			FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[I + 1], Geo);
			TotalLen += FVector::Dist(P0, P1);
		}
		
		if (Mode == 0) {
			// Unit to real
			Ret = FVector2D(UV.X * TotalLen, UV.Y);
		} else {
			// Real to unit
			Ret = FVector2D(TotalLen > 0 ? UV.X / TotalLen : 0, UV.Y);
		}
	}
	
	// curvelength(geo, primnum) - 曲线总长度
	static void CurveLength(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		Ret = 0.0;
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		for (int32 I = 0; I < Pts.Num() - 1; ++I) {
			FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[I], Geo);
			FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[I + 1], Geo);
			Ret += FVector::Dist(P0, P1);
		}
	}
	
	// vertexindex(geo, primnum, vtxnum) - 获取全局顶点索引
	static void VertexIndex(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		const auto& VtxNum = *static_cast<int64*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		Ret = VexKit_Func::Topology::GetPrimVertex(VCI, PrimNum, VtxNum, Geo);
	}
	
	// vertexcurveparam(geo, vtxnum) - 获取顶点在曲线上的参数
	static void VertexCurveParam(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& VtxNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		int64 PrimNum = VexKit_Func::Topology::GetVertexPrim(VCI, VtxNum, Geo);
		TArray<int64> Vtxs = VexKit_Func::Topology::GetPrimVertices(VCI, PrimNum, Geo);
		
		if (Vtxs.Num() <= 1) { Ret = 0.0; return; }
		
		// 找到顶点在prim中的索引
		int32 VtxIdx = Vtxs.Find(VtxNum);
		if (VtxIdx < 0) { Ret = 0.0; return; }
		
		Ret = static_cast<double>(VtxIdx) / static_cast<double>(Vtxs.Num() - 1);
	}
};

// ============================================================================
// 额外几何函数
// ============================================================================

struct TVexGeoExtra {
	// curvept(geo, primnum, u) - 获取曲线上参数u处的位置
	static void CurvePt(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		const auto& U = *static_cast<double*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() == 0) { Ret = FVector::ZeroVector; return; }
		if (Pts.Num() == 1) { Ret = VexKit_Func::Attribute::GetP(VCI, Pts[0], Geo); return; }
		
		// 计算累积弧长
		TArray<double> ArcLens; ArcLens.Add(0.0);
		double TotalLen = 0.0;
		for (int32 I = 0; I < Pts.Num() - 1; ++I) {
			FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[I], Geo);
			FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[I + 1], Geo);
			TotalLen += FVector::Dist(P0, P1);
			ArcLens.Add(TotalLen);
		}
		
		double TargetLen = FMath::Clamp(U, 0.0, 1.0) * TotalLen;
		for (int32 I = 0; I < ArcLens.Num() - 1; ++I) {
			if (TargetLen >= ArcLens[I] && TargetLen <= ArcLens[I + 1]) {
				double SegLen = ArcLens[I + 1] - ArcLens[I];
				double T = (SegLen > SMALL_NUMBER) ? (TargetLen - ArcLens[I]) / SegLen : 0.0;
				FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[I], Geo);
				FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[I + 1], Geo);
				Ret = FMath::Lerp(P0, P1, T);
				return;
			}
		}
		Ret = VexKit_Func::Attribute::GetP(VCI, Pts.Last(), Geo);
	}
	
	// curvetan(geo, primnum, u) - 获取曲线上参数u处的切线
	static void CurveTan(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		const auto& U = *static_cast<double*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() < 2) { Ret = FVector::ForwardVector; return; }
		
		// 计算累积弧长找到所在段
		TArray<double> ArcLens; ArcLens.Add(0.0);
		double TotalLen = 0.0;
		for (int32 I = 0; I < Pts.Num() - 1; ++I) {
			FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[I], Geo);
			FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[I + 1], Geo);
			TotalLen += FVector::Dist(P0, P1);
			ArcLens.Add(TotalLen);
		}
		
		double TargetLen = FMath::Clamp(U, 0.0, 1.0) * TotalLen;
		for (int32 I = 0; I < ArcLens.Num() - 1; ++I) {
			if (TargetLen >= ArcLens[I] && TargetLen <= ArcLens[I + 1]) {
				FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[I], Geo);
				FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[I + 1], Geo);
				Ret = (P1 - P0).GetSafeNormal();
				return;
			}
		}
		FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[Pts.Num() - 2], Geo);
		FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts.Last(), Geo);
		Ret = (P1 - P0).GetSafeNormal();
	}
	
	// primduv(geo, primnum, uv) - 获取prim上的UV偏导数
	static void PrimDUV(TArray<void*>& Args) {
		auto& RetDU = *static_cast<FVector*>(Args[0]);
		auto& RetDV = *static_cast<FVector*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		const auto& PrimNum = *static_cast<int64*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() < 3) { RetDU = RetDV = FVector::ZeroVector; return; }
		
		FVector P0 = VexKit_Func::Attribute::GetP(VCI, Pts[0], Geo);
		FVector P1 = VexKit_Func::Attribute::GetP(VCI, Pts[1], Geo);
		FVector P2 = VexKit_Func::Attribute::GetP(VCI, Pts[2], Geo);
		
		RetDU = P1 - P0;
		RetDV = P2 - P0;
	}
	
	// inprimgroup(geo, groupname, primnum) - 检查prim是否在组中
	static void InPrimGroup(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& GroupName = *static_cast<FString*>(Args[2]);
		const auto& PrimNum = *static_cast<int64*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		Ret = VexKit_Func::Attribute::GetPrimGroup(VCI, GroupName, PrimNum, Geo);
	}
	
	// inpointgroup(geo, groupname, ptnum) - 检查点是否在组中
	static void InPointGroup(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& GroupName = *static_cast<FString*>(Args[2]);
		const auto& PtNum = *static_cast<int64*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		Ret = VexKit_Func::Attribute::GetPointGroup(VCI, GroupName, PtNum, Geo);
	}
	
	// findattribval(geo, class, attrib, value) - 查找具有特定属性值的元素
	static void FindAttribValI(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Class = *static_cast<FString*>(Args[2]);
		const auto& Attrib = *static_cast<FString*>(Args[3]);
		const auto& Value = *static_cast<int64*>(Args[4]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[5]);
		
		Ret = -1;
		if (Class == TEXT("point")) {
			int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
			for (int64 I = 0; I < NumPt; ++I) {
				if (VexKit_Func::Attribute::GetPointAttrib<int64>(VCI, Attrib, I, Geo) == Value) { Ret = I; return; }
			}
		} else if (Class == TEXT("prim")) {
			int64 NumPrim = VexKit_Func::Topology::GetNumPrim(VCI, Geo);
			for (int64 I = 0; I < NumPrim; ++I) {
				if (VexKit_Func::Attribute::GetPrimAttrib<int64>(VCI, Attrib, I, Geo) == Value) { Ret = I; return; }
			}
		}
	}
	
	static void FindAttribValS(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Class = *static_cast<FString*>(Args[2]);
		const auto& Attrib = *static_cast<FString*>(Args[3]);
		const auto& Value = *static_cast<FString*>(Args[4]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[5]);
		
		Ret = -1;
		if (Class == TEXT("point")) {
			int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
			for (int64 I = 0; I < NumPt; ++I) {
				if (VexKit_Func::Attribute::GetPointAttrib<FString>(VCI, Attrib, I, Geo) == Value) { Ret = I; return; }
			}
		} else if (Class == TEXT("prim")) {
			int64 NumPrim = VexKit_Func::Topology::GetNumPrim(VCI, Geo);
			for (int64 I = 0; I < NumPrim; ++I) {
				if (VexKit_Func::Attribute::GetPrimAttrib<FString>(VCI, Attrib, I, Geo) == Value) { Ret = I; return; }
			}
		}
	}
	
	// findattribvalcount(geo, class, attrib, value) - 查找具有特定属性值的元素数量
	static void FindAttribValCountI(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Class = *static_cast<FString*>(Args[2]);
		const auto& Attrib = *static_cast<FString*>(Args[3]);
		const auto& Value = *static_cast<int64*>(Args[4]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[5]);
		
		Ret = 0;
		if (Class == TEXT("point")) {
			int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
			for (int64 I = 0; I < NumPt; ++I) {
				if (VexKit_Func::Attribute::GetPointAttrib<int64>(VCI, Attrib, I, Geo) == Value) ++Ret;
			}
		} else if (Class == TEXT("prim")) {
			int64 NumPrim = VexKit_Func::Topology::GetNumPrim(VCI, Geo);
			for (int64 I = 0; I < NumPrim; ++I) {
				if (VexKit_Func::Attribute::GetPrimAttrib<int64>(VCI, Attrib, I, Geo) == Value) ++Ret;
			}
		}
	}
	
	// getpointbbox(geo, ptnum) - 获取单点的包围盒 (返回点位置)
	static void GetPointBBox(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PtNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Attribute::GetP(VCI, PtNum, Geo);
	}
	
	// getprimbbox(geo, primnum) - 获取prim的包围盒中心
	static void GetPrimBBoxCenter(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() == 0) { Ret = FVector::ZeroVector; return; }
		
		FVector Min(TNumericLimits<double>::Max()), Max(TNumericLimits<double>::Lowest());
		for (int64 PtId : Pts) {
			FVector P = VexKit_Func::Attribute::GetP(VCI, PtId, Geo);
			Min = Min.ComponentMin(P);
			Max = Max.ComponentMax(P);
		}
		Ret = (Min + Max) * 0.5;
	}
	
	// getprimbbox_size(geo, primnum) - 获取prim的包围盒尺寸
	static void GetPrimBBoxSize(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		TArray<int64> Pts = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (Pts.Num() == 0) { Ret = FVector::ZeroVector; return; }
		
		FVector Min(TNumericLimits<double>::Max()), Max(TNumericLimits<double>::Lowest());
		for (int64 PtId : Pts) {
			FVector P = VexKit_Func::Attribute::GetP(VCI, PtId, Geo);
			Min = Min.ComponentMin(P);
			Max = Max.ComponentMax(P);
		}
		Ret = Max - Min;
	}
	
	// centroid(geo) - 获取几何体质心
	static void Centroid(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		
		Ret = FVector::ZeroVector;
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		if (NumPt == 0) return;
		
		for (int64 I = 0; I < NumPt; ++I) {
			Ret += VexKit_Func::Attribute::GetP(VCI, I, Geo);
		}
		Ret /= static_cast<double>(NumPt);
	}
	
	// isconnected(geo, pt0, pt1) - 检查两点是否直接相连
	static void IsConnected(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Pt0 = *static_cast<int64*>(Args[2]);
		const auto& Pt1 = *static_cast<int64*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		TArray<int64> Neighbors = VexKit_Func::Topology::GetPointNeighborPoints(VCI, Pt0, Geo);
		Ret = Neighbors.Contains(Pt1) ? 1 : 0;
	}
	
	// getbbox_D(geo) - 获取包围盒对角线长度
	static void GetBBoxD(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		
		FVector Min(TNumericLimits<double>::Max()), Max(TNumericLimits<double>::Lowest());
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			FVector P = VexKit_Func::Attribute::GetP(VCI, I, Geo);
			Min = Min.ComponentMin(P);
			Max = Max.ComponentMax(P);
		}
		Ret = (NumPt > 0) ? FVector::Dist(Min, Max) : 0.0;
	}
};
