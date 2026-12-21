// Fill out your copyright notice in the Description page of Project Settings.

#include "VexKitNode/VexKitNodePolySplit.h"
#include "VexKitFunctionInternal.h"

int64 UVexKitNodePolySplit::CreateSplitPoint(FVexKit_VexContextInstance& VCI, int64 PointIndex1, int64 PointIndex2, double T)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const FVector P1 = GetP(VCI, PointIndex1);
	const FVector P2 = GetP(VCI, PointIndex2);
	const FVector NewPos = FMath::Lerp(P1, P2, T);
	
	return AddPoint(VCI, NewPos);
}

void UVexKitNodePolySplit::QuadSplitPrimitive(FVexKit_VexContextInstance& VCI, int64 PrimIndex, double SplitPos, 
	TArray<int64>& NewPrims, TArray<int64>& PrimsToRemove)
{
	using namespace VexKit_Func::Topology;
	
	TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
	
	if (PrimPoints.Num() != 4)
	{
		return; // 只处理四边形
	}
	
	// 在对边上创建分割点
	// 边0-1和边3-2
	const int64 SplitPoint01 = CreateSplitPoint(VCI, PrimPoints[0], PrimPoints[1], SplitPos);
	const int64 SplitPoint32 = CreateSplitPoint(VCI, PrimPoints[3], PrimPoints[2], SplitPos);
	
	// 创建两个新的四边形
	// 四边形1: 0, SplitPoint01, SplitPoint32, 3
	TArray<int64> Quad1Points;
	Quad1Points.Add(PrimPoints[0]);
	Quad1Points.Add(SplitPoint01);
	Quad1Points.Add(SplitPoint32);
	Quad1Points.Add(PrimPoints[3]);
	
	// 四边形2: SplitPoint01, 1, 2, SplitPoint32
	TArray<int64> Quad2Points;
	Quad2Points.Add(SplitPoint01);
	Quad2Points.Add(PrimPoints[1]);
	Quad2Points.Add(PrimPoints[2]);
	Quad2Points.Add(SplitPoint32);
	
	NewPrims.Add(AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, Quad1Points));
	NewPrims.Add(AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, Quad2Points));
	
	PrimsToRemove.Add(PrimIndex);
}

void UVexKitNodePolySplit::SplitByPlane(FVexKit_VexContextInstance& VCI, const FVector& PlaneOrigin, const FVector& PlaneNormal)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const int64 NumPrims = GetNumPrim(VCI);
	
	TArray<int64> PrimsToRemove;
	
	for (int64 PrimIndex = 0; PrimIndex < NumPrims; PrimIndex++)
	{
		TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
		
		if (PrimPoints.Num() < 3)
		{
			continue;
		}
		
		// 计算每个顶点相对于平面的位置
		TArray<double> Distances;
		TArray<FVector> Positions;
		
		for (int64 PointIndex : PrimPoints)
		{
			const FVector P = GetP(VCI, PointIndex);
			Positions.Add(P);
			Distances.Add(FVector::DotProduct(P - PlaneOrigin, PlaneNormal));
		}
		
		// 检查是否有边与平面相交
		TArray<TPair<int32, int64>> IntersectionPoints; // 边索引, 新点索引
		
		for (int32 I = 0; I < PrimPoints.Num(); I++)
		{
			const int32 NextI = (I + 1) % PrimPoints.Num();
			
			// 如果两点在平面两侧
			if (Distances[I] * Distances[NextI] < 0)
			{
				// 计算交点
				const double T = Distances[I] / (Distances[I] - Distances[NextI]);
				const int64 NewPointIndex = CreateSplitPoint(VCI, PrimPoints[I], PrimPoints[NextI], T);
				IntersectionPoints.Add(TPair<int32, int64>(I, NewPointIndex));
			}
		}
		
		// 如果有两个交点，分割多边形
		if (IntersectionPoints.Num() == 2)
		{
			const int32 EdgeIdx1 = IntersectionPoints[0].Key;
			const int64 SplitPoint1 = IntersectionPoints[0].Value;
			const int32 EdgeIdx2 = IntersectionPoints[1].Key;
			const int64 SplitPoint2 = IntersectionPoints[1].Value;
			
			// 创建两个新多边形
			TArray<int64> Poly1Points;
			TArray<int64> Poly2Points;
			
			// 第一个多边形：从EdgeIdx1+1到EdgeIdx2，加上两个分割点
			Poly1Points.Add(SplitPoint1);
			for (int32 I = EdgeIdx1 + 1; I <= EdgeIdx2; I++)
			{
				Poly1Points.Add(PrimPoints[I]);
			}
			Poly1Points.Add(SplitPoint2);
			
			// 第二个多边形：从EdgeIdx2+1到EdgeIdx1，加上两个分割点
			Poly2Points.Add(SplitPoint2);
			for (int32 I = EdgeIdx2 + 1; I < PrimPoints.Num(); I++)
			{
				Poly2Points.Add(PrimPoints[I]);
			}
			for (int32 I = 0; I <= EdgeIdx1; I++)
			{
				Poly2Points.Add(PrimPoints[I]);
			}
			Poly2Points.Add(SplitPoint1);
			
			// 创建新多边形
			if (Poly1Points.Num() >= 3)
			{
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, Poly1Points);
			}
			if (Poly2Points.Num() >= 3)
			{
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, Poly2Points);
			}
			
			PrimsToRemove.Add(PrimIndex);
		}
	}
	
	// 删除被分割的原始多边形（从后往前删除以避免索引问题）
	for (int32 I = PrimsToRemove.Num() - 1; I >= 0; I--)
	{
		RemovePrim(VCI, PrimsToRemove[I], false);
	}
}

bool UVexKitNodePolySplit::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const FVexKitNodePolySplitParameter& Parameter = InNode.Parameter.Get<FVexKitNodePolySplitParameter>();
	
	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Inputs = InNode.GeoInput.Inputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	
	FVexKit_Geo& OutGeo = Ctx.GeoInput.Outputs[0];
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		switch (Parameter.SplitMode)
		{
		case EVexKitPolySplitMode::QuadSplit:
			{
				const int64 NumPrims = GetNumPrim(VCI);
				
				// 获取要处理的面
				TArray<int64> PrimsToProcess;
				
				if (Parameter.PrimitiveGroup.IsEmpty())
				{
					// 处理所有四边形
					for (int64 PrimIndex = 0; PrimIndex < NumPrims; PrimIndex++)
					{
						TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
						if (PrimPoints.Num() == 4)
						{
							PrimsToProcess.Add(PrimIndex);
						}
					}
				}
				else
				{
					// 处理组内的四边形
					FVexKit_Attribute* GroupAttrib = OutGeo.GetAttrib(EVexKit_AttribOwner::PRIMITIVE_GROUP, FName(*Parameter.PrimitiveGroup));
					if (GroupAttrib)
					{
						for (int64 PrimIndex = 0; PrimIndex < NumPrims; PrimIndex++)
						{
							int64 GroupValue = (*GroupAttrib)[PrimIndex].GetMutableRef<int64>();
							if (GroupValue > 0)
							{
								TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
								if (PrimPoints.Num() == 4)
								{
									PrimsToProcess.Add(PrimIndex);
								}
							}
						}
					}
				}
				
				// 计算分割位置
				TArray<double> SplitPositions;
				if (Parameter.bUniformSplit && Parameter.NumSplits > 1)
				{
					for (int32 I = 1; I <= Parameter.NumSplits; I++)
					{
						SplitPositions.Add(static_cast<double>(I) / (Parameter.NumSplits + 1));
					}
				}
				else
				{
					SplitPositions.Add(Parameter.SplitPosition);
				}
				
				// 执行分割
				TArray<int64> AllPrimsToRemove;
				
				for (double SplitPos : SplitPositions)
				{
					TArray<int64> CurrentPrims = PrimsToProcess;
					PrimsToProcess.Empty();
					
					for (int64 PrimIndex : CurrentPrims)
					{
						TArray<int64> NewPrimsFromSplit;
						TArray<int64> PrimsToRemoveFromSplit;
						
						QuadSplitPrimitive(VCI, PrimIndex, SplitPos, NewPrimsFromSplit, PrimsToRemoveFromSplit);
						
						AllPrimsToRemove.Append(PrimsToRemoveFromSplit);
						
						// 新创建的面可能需要继续分割
						for (int64 NewPrim : NewPrimsFromSplit)
						{
							TArray<int64> PrimPoints = GetPrimPoints(VCI, NewPrim);
							if (PrimPoints.Num() == 4)
							{
								PrimsToProcess.Add(NewPrim);
							}
						}
					}
				}
				
				// 删除原始面（从后往前删除）
				AllPrimsToRemove.Sort([](int64 A, int64 B) { return A > B; });
				for (int64 PrimIndex : AllPrimsToRemove)
				{
					RemovePrim(VCI, PrimIndex, false);
				}
			}
			break;
			
		case EVexKitPolySplitMode::EdgeLoop:
		case EVexKitPolySplitMode::EdgeRing:
			{
				// 边缘环分割 - 简化实现：按平面分割
				FVexKit_Attribute* EdgeGroupAttrib = OutGeo.GetAttrib(EVexKit_AttribOwner::EDGE_GROUP, FName(*Parameter.EdgeGroup));
				if (!EdgeGroupAttrib)
				{
					SplitByPlane(VCI, Parameter.PlaneOrigin, Parameter.PlaneNormal.GetSafeNormal());
				}
			}
			break;
			
		case EVexKitPolySplitMode::ByPlane:
			{
				SplitByPlane(VCI, Parameter.PlaneOrigin, Parameter.PlaneNormal.GetSafeNormal());
			}
			break;
			
		case EVexKitPolySplitMode::ByAttribute:
			{
				// 按属性值分割
				FVexKit_Attribute* Attrib = OutGeo.GetAttrib(EVexKit_AttribOwner::POINT, FName(*Parameter.AttributeName));
				if (Attrib && Attrib->TypeTermBase == VexKit_Static::TypeTermBase::Float0)
				{
					const int64 NumPrims = GetNumPrim(VCI);
					TArray<int64> PrimsToRemove;
					
					for (int64 PrimIndex = 0; PrimIndex < NumPrims; PrimIndex++)
					{
						TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
						
						if (PrimPoints.Num() < 3)
						{
							continue;
						}
						
						// 获取顶点的属性值
						TArray<double> AttribValues;
						
						for (int64 PointIndex : PrimPoints)
						{
							AttribValues.Add((*Attrib)[PointIndex].GetMutableRef<double>());
						}
						
						// 找到跨越阈值的边
						TArray<TPair<int32, int64>> IntersectionPoints;
						
						for (int32 I = 0; I < PrimPoints.Num(); I++)
						{
							const int32 NextI = (I + 1) % PrimPoints.Num();
							
							const double V1 = AttribValues[I] - Parameter.AttributeThreshold;
							const double V2 = AttribValues[NextI] - Parameter.AttributeThreshold;
							
							if (V1 * V2 < 0)
							{
								const double T = V1 / (V1 - V2);
								const int64 NewPointIndex = CreateSplitPoint(VCI, PrimPoints[I], PrimPoints[NextI], T);
								IntersectionPoints.Add(TPair<int32, int64>(I, NewPointIndex));
							}
						}
						
						// 如果有两个交点，分割多边形
						if (IntersectionPoints.Num() == 2)
						{
							const int32 EdgeIdx1 = IntersectionPoints[0].Key;
							const int64 SplitPoint1 = IntersectionPoints[0].Value;
							const int32 EdgeIdx2 = IntersectionPoints[1].Key;
							const int64 SplitPoint2 = IntersectionPoints[1].Value;
							
							TArray<int64> Poly1Points;
							TArray<int64> Poly2Points;
							
							Poly1Points.Add(SplitPoint1);
							for (int32 I = EdgeIdx1 + 1; I <= EdgeIdx2; I++)
							{
								Poly1Points.Add(PrimPoints[I]);
							}
							Poly1Points.Add(SplitPoint2);
							
							Poly2Points.Add(SplitPoint2);
							for (int32 I = EdgeIdx2 + 1; I < PrimPoints.Num(); I++)
							{
								Poly2Points.Add(PrimPoints[I]);
							}
							for (int32 I = 0; I <= EdgeIdx1; I++)
							{
								Poly2Points.Add(PrimPoints[I]);
							}
							Poly2Points.Add(SplitPoint1);
							
							if (Poly1Points.Num() >= 3)
							{
								AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, Poly1Points);
							}
							if (Poly2Points.Num() >= 3)
							{
								AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, Poly2Points);
							}
							
							PrimsToRemove.Add(PrimIndex);
						}
					}
					
					// 删除原始面（从后往前删除）
					PrimsToRemove.Sort([](int64 A, int64 B) { return A > B; });
					for (int64 PrimIndex : PrimsToRemove)
					{
						RemovePrim(VCI, PrimIndex, false);
					}
				}
			}
			break;
		}
	});
	
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
