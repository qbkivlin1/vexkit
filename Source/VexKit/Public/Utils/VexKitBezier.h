#pragma once
#include "CoreMinimal.h"

namespace VexKit_Utils
{

/**
 * Bezier曲线工具结构体
 * 
 * Houdini Bezier规范:
 * - Order N 表示 N 阶贝塞尔曲线，需要 N+1 个控制点
 * - 多段Bezier: 每段共享端点，步长为 Order (即每段 Order+1 个点，首尾重叠)
 * - 例如 Order=3 (三次): 第一段[0,1,2,3], 第二段[3,4,5,6], ...
 * 
 * 使用示例:
 *   TArray<FVector> ControlPoints = GetPrimPoints(VCI);
 *   int64 Order = GetPrimAttrib<int64>(VCI, TEXT("order"), PrimId);
 *   FVexKit_Bezier Bezier(ControlPoints, Order);
 *   FVector Point = Bezier.EvaluateByParam(0.5);
 *   FVector PointByLen = Bezier.EvaluateByLength(100.0);
 */
struct FVexKit_Bezier
{
	TArray<FVector> ControlPoints;  // 控制点
	int64 Order = 3;                // 阶数 (默认三次)
	
	// ========== 构造 ==========
	FVexKit_Bezier() = default;
	FVexKit_Bezier(const TArray<FVector>& InControlPoints, int64 InOrder = 3);
	
	// ========== 基础查询 ==========
	// 获取段数
	int32 GetNumSegments() const;
	// 获取每段的控制点数 (Order+1)
	int32 GetPointsPerSegment() const { return static_cast<int32>(Order + 1); }
	// 获取指定段的控制点
	TArray<FVector> GetSegmentControlPoints(int32 SegmentIndex) const;
	// 是否有效
	bool IsValid() const { return ControlPoints.Num() >= 2 && Order >= 1; }
	
	// ========== 参数化求值 (t ∈ [0,1]) ==========
	// 按参数t求点位置 (De Casteljau算法)
	FVector EvaluateByParam(double T) const;
	// 按参数t求切线方向
	FVector EvaluateTangentByParam(double T) const;
	// 按参数t求曲率
	double EvaluateCurvatureByParam(double T) const;
	
	// ========== 弧长参数化 ==========
	// 计算总弧长 (高斯积分)
	double ComputeArcLength(int32 NumSamples = 64) const;
	// 计算指定段的弧长
	double ComputeSegmentArcLength(int32 SegmentIndex, int32 NumSamples = 16) const;
	// 按弧长求点位置
	FVector EvaluateByLength(double Length, int32 NumSamples = 64) const;
	// 按弧长百分比求点位置
	FVector EvaluateByLengthPercent(double Percent, int32 NumSamples = 64) const;
	// 弧长到参数t的转换 (牛顿迭代)
	double LengthToParam(double Length, int32 NumSamples = 64) const;
	// 参数t到弧长的转换
	double ParamToLength(double T, int32 NumSamples = 64) const;
	
	// ========== 最近点查询 ==========
	// 查找距离目标点最近的曲线上的点
	FVector FindClosestPoint(const FVector& Target, double& OutParam, double& OutDistance, int32 NumSamples = 64) const;
	// 查找距离目标点最近的曲线上的点 (简化版)
	FVector FindClosestPoint(const FVector& Target) const;
	
	// ========== 重采样 ==========
	// 按点数重采样
	TArray<FVector> ResampleByCount(int32 Count) const;
	// 按弧长间隔重采样
	TArray<FVector> ResampleByLength(double SegmentLength) const;
	// 转换为折线 (每段固定采样数)
	TArray<FVector> ToPolyline(int32 SamplesPerSegment = 20) const;
	
	// ========== 曲线拟合 (静态方法) ==========
	// 最小二乘法拟合: 将一批点拟合为指定Order的Bezier曲线
	static FVexKit_Bezier FitPoints(const TArray<FVector>& Points, int64 TargetOrder = 3);
	// 最小二乘法拟合: 拟合为多段Bezier (每段指定Order)
	static FVexKit_Bezier FitPointsMultiSegment(const TArray<FVector>& Points, int64 TargetOrder = 3, int32 NumSegments = 1);
	
	// ========== 曲线操作 ==========
	// 分割曲线 (在参数t处)
	void SplitAt(double T, FVexKit_Bezier& OutLeft, FVexKit_Bezier& OutRight) const;
	// 提取子曲线 [T0, T1]
	FVexKit_Bezier SubCurve(double T0, double T1) const;
	// 反转曲线方向
	FVexKit_Bezier Reverse() const;
	// 升阶 (提高Order)
	FVexKit_Bezier ElevateOrder() const;
	
private:
	// 单段Bezier求值 (De Casteljau)
	static FVector EvaluateSingleSegment(const TArray<FVector>& SegmentPoints, double T);
	// 单段Bezier求导
	static FVector EvaluateSingleSegmentDerivative(const TArray<FVector>& SegmentPoints, double T);
	// 单段Bezier二阶导
	static FVector EvaluateSingleSegmentSecondDerivative(const TArray<FVector>& SegmentPoints, double T);
	// 高斯-勒让德积分计算弧长
	static double GaussLegendreArcLength(const TArray<FVector>& SegmentPoints, double T0, double T1, int32 NumPoints = 5);
	// 牛顿迭代求参数
	static double NewtonRaphsonFindParam(const TArray<FVector>& SegmentPoints, const FVector& Target, double InitialGuess, int32 MaxIterations = 10);
	// 最小二乘法核心实现
	static TArray<FVector> LeastSquaresFit(const TArray<FVector>& Points, int64 Order);
};

} // namespace VexKit_Utils
