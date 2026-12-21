#pragma once
#include "CoreMinimal.h"

namespace VexKit_Utils
{
class VexKit_Math
{
public:
	// 质心计算
	static FVector GetCenterPoint(const TArray<FVector>& InPositions, const TArray<int64>& InIndices);
	static FVector GetCenterPoint(const TArray<FVector>& InPositions);
	
	// 法线计算 (Newell方法)
	static FVector GetPrimNormal(const TArray<FVector>& InPositions);
	
	// 面积计算
	static double GetTriangleArea(const FVector& A, const FVector& B, const FVector& C);
	static double GetPrimArea(const TArray<FVector>& InPositions);
	
	// 周长计算
	static double GetPrimPerimeter(const TArray<FVector>& InPositions, bool bClose=false);
	
	// 三角化 (耳切法)
	static TArray<int64> Triangulate(const TArray<FVector>& InPositions);
	
	// 绕数
	static double WindingNumber(const TArray<FVector>& InPositions, const FVector& P);
	
	// 边界框计算
	static FBox GetBounds(const TArray<FVector>& InPositions);
	static FBox GetBounds(const TArray<FVector>& InPositions, const TArray<int64>& InIndices);
	static FBox2D GetBounds2D(const TArray<FVector2D>& InPositions);
	
	// 角度计算
	static double ComputeAngle(const FVector& A, const FVector& B, const FVector& C);
	static double ComputeDihedralAngle(const FVector& N0, const FVector& N1);
	static double AngleBetweenVectors(const FVector& V1, const FVector& V2);
	
	// 余切权重 (用于Laplacian)
	static double ComputeCotangentWeight(const FVector& Pi, const FVector& Pj, const FVector& Pk);
	
	// 三角形质量评估 (0-1, 等边三角形=1)
	static double GetTriangleQuality(const FVector& V0, const FVector& V1, const FVector& V2);
	
	// 几何谓词
	static double Orient2D(const FVector2D& A, const FVector2D& B, const FVector2D& C);
	static double Orient3D(const FVector& A, const FVector& B, const FVector& C, const FVector& D);
	static double InCircle(const FVector2D& A, const FVector2D& B, const FVector2D& C, const FVector2D& D);
	
	// 2D/3D投影
	static FVector2D ProjectTo2D(const FVector& P, const FVector& Origin, const FVector& UAxis, const FVector& VAxis);
	static FVector UnprojectFrom2D(const FVector2D& P2D, const FVector& Origin, const FVector& UAxis, const FVector& VAxis);
	
	// 线段相交
	static bool SegmentIntersection2D(const FVector2D& A0, const FVector2D& A1, const FVector2D& B0, const FVector2D& B1, FVector2D& OutIntersection);
	static bool LineIntersection2D(const FVector2D& A0, const FVector2D& A1, const FVector2D& B0, const FVector2D& B1, FVector2D& OutIntersection);
	
	// 点在三角形内检测
	static bool IsPointInTriangle2D(const FVector2D& P, const FVector2D& A, const FVector2D& B, const FVector2D& C);
	static bool IsPointInTriangle3D(const FVector& P, const FVector& A, const FVector& B, const FVector& C);
	
	// ========== 样条曲线 ==========
	// Catmull-Rom样条插值
	static FVector EvaluateCatmullRom(const FVector& P0, const FVector& P1, const FVector& P2, const FVector& P3, double T, double Tension = 0.5);
	// Cardinal样条插值
	static FVector EvaluateCardinal(const FVector& P0, const FVector& P1, const FVector& P2, const FVector& P3, double T, double Tension = 0.5);
	// B-Spline插值
	static FVector EvaluateBSpline(const FVector& P0, const FVector& P1, const FVector& P2, const FVector& P3, double T);
	// 二次Bezier插值
	static FVector EvaluateQuadraticBezier(const FVector& P0, const FVector& P1, const FVector& P2, double T);
	// 三次Bezier插值
	static FVector EvaluateCubicBezier(const FVector& P0, const FVector& P1, const FVector& P2, const FVector& P3, double T);
	
	// ========== 曲线重采样 ==========
	// 计算曲线总弧长
	static double ComputeArcLength(const TArray<FVector>& Points, bool bClosed = false);
	// 按长度重采样
	static TArray<FVector> ResampleByLength(const TArray<FVector>& Points, double SegmentLength, bool bClosed = false);
	// 按点数重采样
	static TArray<FVector> ResampleByCount(const TArray<FVector>& Points, int32 Count, bool bClosed = false);
};
}
