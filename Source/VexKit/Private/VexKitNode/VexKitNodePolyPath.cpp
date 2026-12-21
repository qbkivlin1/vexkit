// Fill out your copyright notice in the Description page of Project Settings.

#include "VexKitNode/VexKitNodePolyPath.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"
#include "Utils/VexKitBezier.h"

TArray<FVector2D> UVexKitNodePolyPath::GenerateCircleProfile(double Radius, int32 Divisions)
{
	TArray<FVector2D> Profile;
	Profile.Reserve(Divisions);
	
	for (int32 I = 0; I < Divisions; I++)
	{
		const double Angle = 2.0 * PI * I / Divisions;
		Profile.Add(FVector2D(FMath::Cos(Angle) * Radius, FMath::Sin(Angle) * Radius));
	}
	
	return Profile;
}

TArray<FVector2D> UVexKitNodePolyPath::GenerateSquareProfile(double Radius)
{
	TArray<FVector2D> Profile;
	Profile.Reserve(4);
	
	Profile.Add(FVector2D(-Radius, -Radius));
	Profile.Add(FVector2D(Radius, -Radius));
	Profile.Add(FVector2D(Radius, Radius));
	Profile.Add(FVector2D(-Radius, Radius));
	
	return Profile;
}

void UVexKitNodePolyPath::CalculateFrame(const FVector& Tangent, const FVector& PrevNormal, FVector& OutNormal, FVector& OutBinormal)
{
	// 使用最小旋转框架（Rotation Minimizing Frame）
	// 避免Frenet框架在曲率为零时的问题
	
	FVector T = Tangent.GetSafeNormal();
	
	// 如果有前一个法线，尝试保持连续性
	if (!PrevNormal.IsNearlyZero())
	{
		// 投影前一个法线到当前切线的垂直平面
		OutNormal = PrevNormal - (FVector::DotProduct(PrevNormal, T) * T);
		if (OutNormal.SizeSquared() > SMALL_NUMBER)
		{
			OutNormal.Normalize();
		}
		else
		{
			// 退化情况，使用默认法线
			OutNormal = FVector::CrossProduct(T, FVector::UpVector);
			if (OutNormal.SizeSquared() < SMALL_NUMBER)
			{
				OutNormal = FVector::CrossProduct(T, FVector::RightVector);
			}
			OutNormal.Normalize();
		}
	}
	else
	{
		// 初始法线
		OutNormal = FVector::CrossProduct(T, FVector::UpVector);
		if (OutNormal.SizeSquared() < SMALL_NUMBER)
		{
			OutNormal = FVector::CrossProduct(T, FVector::RightVector);
		}
		OutNormal.Normalize();
	}
	
	OutBinormal = FVector::CrossProduct(T, OutNormal).GetSafeNormal();
}

void UVexKitNodePolyPath::SweepAlongPath(
	const TArray<FVector>& PathPoints,
	const TArray<FVector2D>& ProfilePoints,
	const FVexKitNodePolyPathParameter& Parameter,
	TArray<FVector>& OutVertices,
	TArray<TArray<int64>>& OutFaces,
	bool bClosedPath)
{
	if (PathPoints.Num() < 2 || ProfilePoints.Num() < 3)
	{
		return;
	}

	const int32 NumPathPoints = PathPoints.Num();
	const int32 NumProfilePoints = ProfilePoints.Num();
	
	OutVertices.Reserve(NumPathPoints * NumProfilePoints);
	
	FVector PrevNormal = FVector::ZeroVector;
	
	// 为路径上的每个点生成截面
	for (int32 PathIndex = 0; PathIndex < NumPathPoints; PathIndex++)
	{
		const FVector& CurrentPoint = PathPoints[PathIndex];
		
		// 计算切线
		FVector Tangent;
		if (PathIndex == 0)
		{
			Tangent = (PathPoints[1] - PathPoints[0]).GetSafeNormal();
		}
		else if (PathIndex == NumPathPoints - 1)
		{
			if (bClosedPath)
			{
				Tangent = (PathPoints[0] - PathPoints[PathIndex - 1]).GetSafeNormal();
			}
			else
			{
				Tangent = (PathPoints[PathIndex] - PathPoints[PathIndex - 1]).GetSafeNormal();
			}
		}
		else
		{
			Tangent = (PathPoints[PathIndex + 1] - PathPoints[PathIndex - 1]).GetSafeNormal();
		}
		
		// 计算框架
		FVector Normal, Binormal;
		CalculateFrame(Tangent, PrevNormal, Normal, Binormal);
		PrevNormal = Normal;
		
		// 计算沿路径的参数t (0-1)
		const double T = static_cast<double>(PathIndex) / FMath::Max(1, NumPathPoints - 1);
		
		// 计算缩放
		double Scale = 1.0;
		if (Parameter.bScaleAlongPath)
		{
			Scale = FMath::Lerp(Parameter.StartScale, Parameter.EndScale, T);
		}
		
		// 计算扭转
		double Twist = 0.0;
		if (Parameter.bTwistAlongPath)
		{
			Twist = FMath::DegreesToRadians(Parameter.TwistAngle * T);
		}
		
		// 生成截面顶点
		for (int32 ProfileIndex = 0; ProfileIndex < NumProfilePoints; ProfileIndex++)
		{
			FVector2D ProfilePoint = ProfilePoints[ProfileIndex] * Scale;
			
			// 应用扭转
			if (Twist != 0.0)
			{
				const double CosT = FMath::Cos(Twist);
				const double SinT = FMath::Sin(Twist);
				ProfilePoint = FVector2D(
					ProfilePoint.X * CosT - ProfilePoint.Y * SinT,
					ProfilePoint.X * SinT + ProfilePoint.Y * CosT
				);
			}
			
			// 转换到世界空间
			const FVector WorldPos = CurrentPoint + Normal * ProfilePoint.X + Binormal * ProfilePoint.Y;
			OutVertices.Add(WorldPos);
		}
	}
	
	// 生成面
	const int32 NumRings = bClosedPath ? NumPathPoints : NumPathPoints - 1;
	
	for (int32 RingIndex = 0; RingIndex < NumRings; RingIndex++)
	{
		const int32 NextRingIndex = (RingIndex + 1) % NumPathPoints;
		
		for (int32 ProfileIndex = 0; ProfileIndex < NumProfilePoints; ProfileIndex++)
		{
			const int32 NextProfileIndex = (ProfileIndex + 1) % NumProfilePoints;
			
			// 当前环的顶点索引
			const int64 V0 = RingIndex * NumProfilePoints + ProfileIndex;
			const int64 V1 = RingIndex * NumProfilePoints + NextProfileIndex;
			// 下一环的顶点索引
			const int64 V2 = NextRingIndex * NumProfilePoints + NextProfileIndex;
			const int64 V3 = NextRingIndex * NumProfilePoints + ProfileIndex;
			
			// 创建四边形面（两个三角形）
			TArray<int64> Face;
			Face.Add(V0);
			Face.Add(V1);
			Face.Add(V2);
			Face.Add(V3);
			Face.Add(V0); // 闭合
			OutFaces.Add(MoveTemp(Face));
		}
	}
	
	// 生成端盖
	if (Parameter.bCaps && !bClosedPath)
	{
		// 起始端盖
		{
			TArray<int64> StartCap;
			for (int32 I = NumProfilePoints - 1; I >= 0; I--)
			{
				StartCap.Add(I);
			}
			StartCap.Add(NumProfilePoints - 1); // 闭合
			OutFaces.Add(MoveTemp(StartCap));
		}
		
		// 结束端盖
		{
			TArray<int64> EndCap;
			const int32 BaseIndex = (NumPathPoints - 1) * NumProfilePoints;
			for (int32 I = 0; I < NumProfilePoints; I++)
			{
				EndCap.Add(BaseIndex + I);
			}
			EndCap.Add(BaseIndex); // 闭合
			OutFaces.Add(MoveTemp(EndCap));
		}
	}
}

bool UVexKitNodePolyPath::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const FVexKitNodePolyPathParameter& Parameter = InNode.Parameter.Get<FVexKitNodePolyPathParameter>();

	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if (!ParseGroup(Parameter.Group, GroupPatternDatas, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	Ctx.GeoInput.CopyInputsToOutputs();

	const FVexKit_Geo& PathGeo = InNode.GeoInput.Inputs[0];

	TArray<FVector2D> ProfilePoints;
	if (Parameter.Shape == EVexKit_PolyPathShape::CIRCLE)
		ProfilePoints = GenerateCircleProfile(Parameter.Radius, FMath::Max(3, Parameter.Divisions));
	else
		ProfilePoints = GenerateSquareProfile(Parameter.Radius);

	struct FPathData { TArray<FVector> Points; bool bClosed; };
	TArray<FPathData> Paths;

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		const int64 NumPrims = GetNumPrim(VCI);
		for (int64 PrimIndex = 0; PrimIndex < NumPrims; PrimIndex++)
		{
			const EVexKit_PrimitiveType PrimType = GetPrimType(VCI, PrimIndex);
			
			// 处理曲线类型：POLYLINE、POLYGON、BEZIER
			if (PrimType != EVexKit_PrimitiveType::POLYLINE && 
				PrimType != EVexKit_PrimitiveType::POLYGON &&
				PrimType != EVexKit_PrimitiveType::BEZIER)
			{
				continue;
			}
			
			TArray<int64> PrimPointIndices = GetPrimPoints(VCI, PrimIndex);
			if (PrimPointIndices.Num() < 2)
			{
				continue;
			}
			
			FPathData PathData;
			PathData.bClosed = (PrimType == EVexKit_PrimitiveType::POLYGON);
			
			// 获取原始点
			TArray<FVector> RawPoints;
			for (int64 PointIndex : PrimPointIndices)
			{
				RawPoints.Add(GetP(VCI, PointIndex));
			}
			
			// 如果是Bezier曲线，转换为折线
			if (PrimType == EVexKit_PrimitiveType::BEZIER)
			{
				int64 Order = GetPrimAttrib<int64>(VCI, TEXT("order"), PrimIndex);
				PathData.Points = FVexKit_Bezier(RawPoints, Order).ToPolyline(20);
			}
			else
			{
				PathData.Points = MoveTemp(RawPoints);
			}
			
			Paths.Add(MoveTemp(PathData));
		}
	
	});

	if (Paths.Num() == 0)
	{
		InNode.Log += TEXT("No valid path curves found\n");
		return true;
	}

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (const FPathData& Path : Paths)
		{
			TArray<FVector> Vertices;
			TArray<TArray<int64>> Faces;
			SweepAlongPath(Path.Points, ProfilePoints, Parameter, Vertices, Faces, Path.bClosed);
			if (Vertices.Num() == 0) continue;
			
			TArray<int64> PointIndices;
			PointIndices.Reserve(Vertices.Num());
			for (const FVector& Pos : Vertices)
				PointIndices.Add(AddPoint(VCI, Pos));
			
			for (const TArray<int64>& Face : Faces)
			{
				TArray<int64> FacePoints;
				FacePoints.Reserve(Face.Num());
				for (int64 LocalIndex : Face)
					if (LocalIndex >= 0 && LocalIndex < PointIndices.Num())
						FacePoints.Add(PointIndices[LocalIndex]);
				if (FacePoints.Num() >= 3)
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, FacePoints);
			}
		}
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
