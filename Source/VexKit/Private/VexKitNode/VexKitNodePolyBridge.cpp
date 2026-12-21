// Fill out your copyright notice in the Description page of Project Settings.

#include "VexKitNode/VexKitNodePolyBridge.h"
#include "VexKitFunctionInternal.h"

TArray<TPair<int64, int64>> UVexKitNodePolyBridge::GetEdgesFromGroup(FVexKit_Geo& Geo, const FString& GroupName, FVexKit_VexContextInstance& VCI)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	TArray<TPair<int64, int64>> Edges;
	
	// 尝试从边缘组获取边缘
	FVexKit_Attribute* EdgeGroupAttrib = Geo.GetAttrib(EVexKit_AttribOwner::EDGE_GROUP, FName(*GroupName));
	if (EdgeGroupAttrib)
	{
		// 边缘组存在，从中获取边缘
		const int64 NumPoints = GetNumPoint(VCI);
		
		for (int64 I = 0; I < NumPoints; I++)
		{
			int64 GroupValue = (*EdgeGroupAttrib)[I].GetMutableRef<int64>();
			if (GroupValue > 0)
			{
				// 找到与此点相连的边缘
				// 简化实现：假设组值存储的是目标点索引
				if (GroupValue < NumPoints)
				{
					Edges.Add(TPair<int64, int64>(I, GroupValue));
				}
			}
		}
	}
	
	// 如果没有边缘组，尝试从点组获取边界边缘
	if (Edges.Num() == 0)
	{
		FVexKit_Attribute* PointGroupAttrib = Geo.GetAttrib(EVexKit_AttribOwner::POINT_GROUP, FName(*GroupName));
		if (PointGroupAttrib)
		{
			TArray<int64> GroupPoints;
			const int64 NumPoints = GetNumPoint(VCI);
			
			for (int64 I = 0; I < NumPoints; I++)
			{
				int64 GroupValue = (*PointGroupAttrib)[I].GetMutableRef<int64>();
				if (GroupValue > 0)
				{
					GroupPoints.Add(I);
				}
			}
			
			// 创建边缘（假设点是有序的）
			for (int32 I = 0; I < GroupPoints.Num(); I++)
			{
				const int32 NextI = (I + 1) % GroupPoints.Num();
				Edges.Add(TPair<int64, int64>(GroupPoints[I], GroupPoints[NextI]));
			}
		}
	}
	
	return Edges;
}

TArray<int64> UVexKitNodePolyBridge::GetOrderedPointsFromEdges(const TArray<TPair<int64, int64>>& Edges)
{
	TArray<int64> OrderedPoints;
	
	if (Edges.Num() == 0)
	{
		return OrderedPoints;
	}
	
	// 构建邻接表
	TMap<int64, TArray<int64>> Adjacency;
	for (const auto& Edge : Edges)
	{
		Adjacency.FindOrAdd(Edge.Key).Add(Edge.Value);
		Adjacency.FindOrAdd(Edge.Value).Add(Edge.Key);
	}
	
	// 找到起始点（度为1的点，或者任意点如果是闭合的）
	int64 StartPoint = Edges[0].Key;
	for (const auto& Pair : Adjacency)
	{
		if (Pair.Value.Num() == 1)
		{
			StartPoint = Pair.Key;
			break;
		}
	}
	
	// 遍历边缘
	TSet<int64> Visited;
	int64 CurrentPoint = StartPoint;
	
	while (!Visited.Contains(CurrentPoint))
	{
		OrderedPoints.Add(CurrentPoint);
		Visited.Add(CurrentPoint);
		
		const TArray<int64>* Neighbors = Adjacency.Find(CurrentPoint);
		if (!Neighbors)
		{
			break;
		}
		
		int64 NextPoint = -1;
		for (int64 Neighbor : *Neighbors)
		{
			if (!Visited.Contains(Neighbor))
			{
				NextPoint = Neighbor;
				break;
			}
		}
		
		if (NextPoint < 0)
		{
			break;
		}
		
		CurrentPoint = NextPoint;
	}
	
	return OrderedPoints;
}

void UVexKitNodePolyBridge::CreateBridgeFaces(FVexKit_VexContextInstance& VCI, const TArray<int64>& SourcePoints, 
	const TArray<int64>& DestPoints, int32 Divisions, bool bClosed)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	if (SourcePoints.Num() < 2 || DestPoints.Num() < 2)
	{
		return;
	}
	
	const int32 NumSourcePoints = SourcePoints.Num();
	const int32 NumDestPoints = DestPoints.Num();
	
	// 如果点数不匹配，使用较小的数量
	const int32 NumSegments = FMath::Min(NumSourcePoints, NumDestPoints) - (bClosed ? 0 : 1);
	
	// 创建中间点（如果有细分）
	TArray<TArray<int64>> IntermediatePoints;
	IntermediatePoints.SetNum(Divisions + 2); // 包括源和目标
	
	// 第一层是源点
	IntermediatePoints[0] = SourcePoints;
	// 最后一层是目标点
	IntermediatePoints[Divisions + 1] = DestPoints;
	
	// 获取源和目标点的位置
	TArray<FVector> SourcePositions = GetP_Batch(VCI, SourcePoints);
	TArray<FVector> DestPositions = GetP_Batch(VCI, DestPoints);
	
	// 创建中间层的点
	for (int32 DivIndex = 1; DivIndex <= Divisions; DivIndex++)
	{
		const double T = static_cast<double>(DivIndex) / (Divisions + 1);
		
		for (int32 PointIndex = 0; PointIndex < FMath::Min(NumSourcePoints, NumDestPoints); PointIndex++)
		{
			const FVector& SourcePos = SourcePositions[PointIndex];
			const FVector& DestPos = DestPositions[PointIndex];
			
			// 线性插值
			const FVector InterpPos = FMath::Lerp(SourcePos, DestPos, T);
			
			// 创建新点
			const int64 NewPointIndex = AddPoint(VCI, InterpPos);
			
			IntermediatePoints[DivIndex].Add(NewPointIndex);
		}
	}
	
	// 创建桥接面
	for (int32 LayerIndex = 0; LayerIndex < Divisions + 1; LayerIndex++)
	{
		const TArray<int64>& CurrentLayer = IntermediatePoints[LayerIndex];
		const TArray<int64>& NextLayer = IntermediatePoints[LayerIndex + 1];
		
		const int32 NumCurrentPoints = CurrentLayer.Num();
		const int32 NumNextPoints = NextLayer.Num();
		const int32 NumFaces = FMath::Min(NumCurrentPoints, NumNextPoints) - (bClosed ? 0 : 1);
		
		for (int32 FaceIndex = 0; FaceIndex < NumFaces; FaceIndex++)
		{
			const int32 NextFaceIndex = (FaceIndex + 1) % FMath::Min(NumCurrentPoints, NumNextPoints);
			
			// 创建四边形面 (或三角形如果点数不匹配)
			TArray<int64> FacePointIndices;
			
			// 当前层的两个点
			FacePointIndices.Add(CurrentLayer[FaceIndex]);
			FacePointIndices.Add(CurrentLayer[NextFaceIndex]);
			
			// 下一层的两个点（反向以保持正确的面朝向）
			FacePointIndices.Add(NextLayer[NextFaceIndex]);
			FacePointIndices.Add(NextLayer[FaceIndex]);
			
			// 创建面
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, FacePointIndices);
		}
	}
}

bool UVexKitNodePolyBridge::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const FVexKitNodePolyBridgeParameter& Parameter = InNode.Parameter.Get<FVexKitNodePolyBridgeParameter>();
	
	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Inputs = InNode.GeoInput.Inputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	
	FVexKit_Geo& OutGeo = Ctx.GeoInput.Outputs[0];
	
	TArray<TPair<int64, int64>> SourceEdges, DestEdges;
	TArray<int64> SourcePoints, DestPoints;
	TArray<FVector> AllPointPositions;
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		SourceEdges = GetEdgesFromGroup(OutGeo, Parameter.SourceGroup, VCI);
		DestEdges = GetEdgesFromGroup(OutGeo, Parameter.DestGroup, VCI);
		
		if (SourceEdges.Num() == 0 || DestEdges.Num() == 0)
		{
			TMap<TPair<int64, int64>, int32> EdgeCount;
			const int64 NumPrims = GetNumPrim(VCI);
			const int64 NumPoints = GetNumPoint(VCI);
			
			for (int64 I = 0; I < NumPoints; I++) AllPointPositions.Add(GetP(VCI, I));
			
			for (int64 PrimIndex = 0; PrimIndex < NumPrims; PrimIndex++)
			{
				TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
				for (int32 I = 0; I < PrimPoints.Num(); I++)
				{
					const int32 NextI = (I + 1) % PrimPoints.Num();
					int64 P1 = PrimPoints[I], P2 = PrimPoints[NextI];
					TPair<int64, int64> Edge = P1 < P2 ? TPair<int64, int64>(P1, P2) : TPair<int64, int64>(P2, P1);
					EdgeCount.FindOrAdd(Edge)++;
				}
			}
			
			TArray<TPair<int64, int64>> BoundaryEdges;
			for (const auto& Pair : EdgeCount)
				if (Pair.Value == 1) BoundaryEdges.Add(Pair.Key);
			
			if (BoundaryEdges.Num() >= 4 && AllPointPositions.Num() > 0)
			{
				TArray<FVector> EdgeCenters;
				for (const auto& Edge : BoundaryEdges)
					EdgeCenters.Add((AllPointPositions[Edge.Key] + AllPointPositions[Edge.Value]) * 0.5);
				
				FVector TotalCenter = FVector::ZeroVector;
				for (const FVector& Center : EdgeCenters) TotalCenter += Center;
				TotalCenter /= EdgeCenters.Num();
				
				for (int32 I = 0; I < BoundaryEdges.Num(); I++)
				{
					if (EdgeCenters[I].Z > TotalCenter.Z) SourceEdges.Add(BoundaryEdges[I]);
					else DestEdges.Add(BoundaryEdges[I]);
				}
			}
		}
		
		SourcePoints = GetOrderedPointsFromEdges(SourceEdges);
		DestPoints = GetOrderedPointsFromEdges(DestEdges);
		if (Parameter.bReverse) Algo::Reverse(DestPoints);
		
		if (Parameter.bAutoMatch && SourcePoints.Num() > 0 && DestPoints.Num() > 0)
		{
			if (AllPointPositions.Num() == 0)
			{
				const int64 NumPoints = GetNumPoint(VCI);
				for (int64 I = 0; I < NumPoints; I++) AllPointPositions.Add(GetP(VCI, I));
			}
			
			double MinTotalDist = TNumericLimits<double>::Max();
			int32 BestRotation = 0;
			for (int32 Rotation = 0; Rotation < DestPoints.Num(); Rotation++)
			{
				double TotalDist = 0;
				const int32 NumPairs = FMath::Min(SourcePoints.Num(), DestPoints.Num());
				for (int32 I = 0; I < NumPairs; I++)
				{
					const int32 DestI = (I + Rotation) % DestPoints.Num();
					TotalDist += FVector::DistSquared(AllPointPositions[SourcePoints[I]], AllPointPositions[DestPoints[DestI]]);
				}
				if (TotalDist < MinTotalDist) { MinTotalDist = TotalDist; BestRotation = Rotation; }
			}
			
			if (BestRotation > 0)
			{
				TArray<int64> RotatedDest;
				for (int32 I = 0; I < DestPoints.Num(); I++)
					RotatedDest.Add(DestPoints[(I + BestRotation) % DestPoints.Num()]);
				DestPoints = RotatedDest;
			}
		}
		CreateBridgeFaces(VCI, SourcePoints, DestPoints, Parameter.Divisions, Parameter.bClosedBridge);
	});
	
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
