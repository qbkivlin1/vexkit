// Fill out your copyright notice in the Description page of Project Settings.

#include "VexKitNode/VexKitNodeRay.h"
#include "VexKitFunctionInternal.h"

FVector UVexKitNodeRay::ClosestPointOnTriangle(const FVector& Point, const FVector& A, const FVector& B, const FVector& C, double& OutDistance)
{
	// 使用UE内置函数
	FVector ClosestPoint = FMath::ClosestPointOnTriangleToPoint(Point, A, B, C);
	OutDistance = FVector::Distance(Point, ClosestPoint);
	return ClosestPoint;
}

bool UVexKitNodeRay::RayTriangleIntersection(const FVector& RayOrigin, const FVector& RayDir, 
	const FVector& V0, const FVector& V1, const FVector& V2, 
	double& OutT, FVector& OutHitPoint, FVector& OutNormal)
{
	// Möller–Trumbore 射线-三角形相交算法
	const FVector Edge1 = V1 - V0;
	const FVector Edge2 = V2 - V0;
	const FVector H = FVector::CrossProduct(RayDir, Edge2);
	const double A = FVector::DotProduct(Edge1, H);
	
	if (FMath::IsNearlyZero(A))
	{
		return false; // 射线与三角形平行
	}
	
	const double F = 1.0 / A;
	const FVector S = RayOrigin - V0;
	const double U = F * FVector::DotProduct(S, H);
	
	if (U < 0.0 || U > 1.0)
	{
		return false;
	}
	
	const FVector Q = FVector::CrossProduct(S, Edge1);
	const double V = F * FVector::DotProduct(RayDir, Q);
	
	if (V < 0.0 || U + V > 1.0)
	{
		return false;
	}
	
	const double T = F * FVector::DotProduct(Edge2, Q);
	
	if (T > KINDA_SMALL_NUMBER)
	{
		OutT = T;
		OutHitPoint = RayOrigin + RayDir * T;
		OutNormal = FVector::CrossProduct(Edge1, Edge2).GetSafeNormal();
		return true;
	}
	
	return false;
}

bool UVexKitNodeRay::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const FVexKitNodeRayParameter& Parameter = InNode.Parameter.Get<FVexKitNodeRayParameter>();
	
	if (InNode.GeoInput.Inputs.Num() < 2) return false;
	
	FVexKit_Geo& SourceGeo = InNode.GeoInput.Inputs[0];
	FVexKit_Geo& TargetGeo = InNode.GeoInput.Inputs[1];
	
	struct FTriangle { FVector V0, V1, V2, Normal; };
	TArray<FTriangle> Triangles;
	
	FVexKit_VexContext TargetCtx;
	TargetCtx.GeoInput.Inputs = {TargetGeo};
	TargetCtx.GeoInput.CopyInputsToOutputs();
	
	TargetCtx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		const int64 NumTargetPrims = GetNumPrim(VCI);
		for (int64 PrimIndex = 0; PrimIndex < NumTargetPrims; PrimIndex++)
		{
			TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
			if (PrimPoints.Num() < 3) continue;
			
			TArray<FVector> Positions = GetP_Batch(VCI, PrimPoints);
			const FVector& P0 = Positions[0];
			for (int32 I = 1; I < Positions.Num() - 1; I++)
			{
				FTriangle Tri;
				Tri.V0 = P0; Tri.V1 = Positions[I]; Tri.V2 = Positions[I + 1];
				Tri.Normal = FVector::CrossProduct(Tri.V1 - Tri.V0, Tri.V2 - Tri.V0).GetSafeNormal();
				Triangles.Add(Tri);
			}
		}
	});
	TargetCtx.Commit();
	
	if (Triangles.Num() == 0)
	{
		InNode.GeoInput.Outputs = { SourceGeo };
		return true;
	}
	
	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Inputs = {SourceGeo};
	Ctx.GeoInput.CopyInputsToOutputs();
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		if (Parameter.bCreateDistanceAttribute) AddAttrib(VCI, EVexKit_AttribOwner::POINT, Parameter.DistanceAttributeName, 0.0);
		if (Parameter.bCreateHitAttribute) AddAttrib(VCI, EVexKit_AttribOwner::POINT, TEXT("hit"), int64(0));
	});
	Ctx.Commit();
	
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		const int64 PointNum = VCI.SourceElem;
		FVector PointPos = GetP(VCI, PointNum);
		
		FVector RayDir;
		bool bHit = false;
		FVector HitPoint = PointPos;
		FVector HitNormal = FVector::UpVector;
		double HitDistance = Parameter.MaxDistance;
		
		// 获取法线
		FVector SourceNormal = GetPointAttrib<FVector>(VCI, TEXT("N"), PointNum);
		bool bHasNormal = !SourceNormal.IsNearlyZero();
		
		// 确定射线方向
		switch (Parameter.Method)
		{
		case EVexKitRayMethod::MinimumDistance:
			{
				// 找最近点
				double MinDist = Parameter.MaxDistance;
				for (const FTriangle& Tri : Triangles)
				{
					double Dist;
					FVector ClosestPt = ClosestPointOnTriangle(PointPos, Tri.V0, Tri.V1, Tri.V2, Dist);
					if (Dist < MinDist)
					{
						MinDist = Dist;
						HitPoint = ClosestPt;
						HitNormal = Tri.Normal;
						bHit = true;
					}
				}
				HitDistance = MinDist;
			}
			break;
			
		case EVexKitRayMethod::AlongNormal:
			{
				// 沿法线方向
				if (bHasNormal)
				{
					RayDir = SourceNormal.GetSafeNormal();
				}
				else
				{
					RayDir = FVector::UpVector;
				}
				
				if (Parameter.bReverse)
				{
					RayDir = -RayDir;
				}
				
				// 射线投射
				double MinT = Parameter.MaxDistance;
				for (const FTriangle& Tri : Triangles)
				{
					double T;
					FVector HitPt, Normal;
					if (RayTriangleIntersection(PointPos, RayDir, Tri.V0, Tri.V1, Tri.V2, T, HitPt, Normal))
					{
						if (T < MinT && T > 0)
						{
							MinT = T;
							HitPoint = HitPt;
							HitNormal = Tri.Normal;
							bHit = true;
						}
					}
				}
				
				// 双向投射
				if (Parameter.bBidirectional && !bHit)
				{
					for (const FTriangle& Tri : Triangles)
					{
						double T;
						FVector HitPt, Normal;
						if (RayTriangleIntersection(PointPos, -RayDir, Tri.V0, Tri.V1, Tri.V2, T, HitPt, Normal))
						{
							if (T < MinT && T > 0)
							{
								MinT = T;
								HitPoint = HitPt;
								HitNormal = Tri.Normal;
								bHit = true;
							}
						}
					}
				}
				HitDistance = MinT;
			}
			break;
			
		case EVexKitRayMethod::AlongDirection:
			{
				RayDir = Parameter.Direction.GetSafeNormal();
				if (Parameter.bReverse)
				{
					RayDir = -RayDir;
				}
				
				double MinT = Parameter.MaxDistance;
				for (const FTriangle& Tri : Triangles)
				{
					double T;
					FVector HitPt, Normal;
					if (RayTriangleIntersection(PointPos, RayDir, Tri.V0, Tri.V1, Tri.V2, T, HitPt, Normal))
					{
						if (T < MinT && T > 0)
						{
							MinT = T;
							HitPoint = HitPt;
							HitNormal = Tri.Normal;
							bHit = true;
						}
					}
				}
				
				if (Parameter.bBidirectional && !bHit)
				{
					for (const FTriangle& Tri : Triangles)
					{
						double T;
						FVector HitPt, Normal;
						if (RayTriangleIntersection(PointPos, -RayDir, Tri.V0, Tri.V1, Tri.V2, T, HitPt, Normal))
						{
							if (T < MinT && T > 0)
							{
								MinT = T;
								HitPoint = HitPt;
								HitNormal = Tri.Normal;
								bHit = true;
							}
						}
					}
				}
				HitDistance = MinT;
			}
			break;
		}
		
		// 应用结果
		if (bHit)
		{
			// 应用偏移
			FVector FinalPos = HitPoint + HitNormal * Parameter.Offset;
			SetP(VCI, PointNum, FinalPos);
			
			// 变换法线
			if (Parameter.bTransformNormals)
			{
				SetPointAttrib(VCI, TEXT("N"), PointNum, HitNormal);
			}
		}
		
		// 写入距离属性
		if (Parameter.bCreateDistanceAttribute)
		{
			SetPointAttrib(VCI, Parameter.DistanceAttributeName, PointNum, bHit ? HitDistance : -1.0);
		}
		
		if (Parameter.bCreateHitAttribute)
			SetPointAttrib(VCI, TEXT("hit"), PointNum, bHit ? int64(1) : int64(0));
	});
	
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
