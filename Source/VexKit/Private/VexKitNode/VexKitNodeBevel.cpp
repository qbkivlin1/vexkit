#include "VexKitNode/VexKitNodeBevel.h"

#include "VexKitFunctionLibrary.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

/**
 * VexKit Bevel Node - 纯Edge-based重新实现
 * 
 * 核心思路重构：
 * 1. 完全移除FVexKit_HalfEdge，只使用FVexKit_Edge
 * 2. 用Edge的拓扑遍历和顺序信息替代方向性
 * 3. 重新设计bevel点映射：基于Edge的端点顺序和拓扑关系
 * 4. 用primitive遍历顺序来确定顶点连接关系
 * 
 * 关键优势：
 * - 更简洁：无需处理方向性和孪生半边
 * - 更直观：Edge天然去重，逻辑清晰
 * - 更健壮：减少方向性相关的边界情况
 * 
 * bevel点映射新策略：
 * - 对于每条Edge (A,B)，创建两个bevel点：BevelA（靠近A）和BevelB（靠近B）
 * - 用Edge的端点顺序来保持一致性：PtNum0 -> BevelA, PtNum1 -> BevelB
 * - 通过拓扑遍历找到相邻的bevel点，无需方向性信息
 */
bool UVexKitNodeBevel::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const FVexKitNodeBevelParameter& Parameter = InNode.Parameter.Get<FVexKitNodeBevelParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	if (Parameter.BevelDistance <= 0.0f || Parameter.BevelSegments <= 0) return true;

	TMap<FVexKit_Edge, FInt64Point> EdgeToBevelJunctionPointsRemap;
	TArray<TArray<int64>> BevelJunctionPointsList;
	TSet<FVexKit_Edge> BevelEdges;
	TSet<int64> NonManifoldPoints, JunctionPoints, TerminatorPoints, BoundaryPoints;
	
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		TSet<FVexKit_Edge> LocalEdgeSet;
		TMap<FVexKit_Edge, TSet<FInt64Point>> LocalEdgeToVtxPairSet;
		TMap<int64, TSet<int64>> LocalPointToPrimsMap;
		TMap<int64, TArray<int64>> LocalPointToVerticesMap;
		
		int64 CountPoint = GetNumPoint(VCI);
		// 第一步：构建纯Edge-based连通性图
		// 完全使用FVexKit_Edge，无需处理方向性
		for(int64 PointIndex = 0; PointIndex < CountPoint; PointIndex++)
		{
			TArray<int64> Vertices = GetPointVertices(VCI, PointIndex);
			int32 Valence = Vertices.Num();
			if (Valence >= 3)
			{
				JunctionPoints.Add(PointIndex);
			}
			else if (Valence == 1)
			{
				TerminatorPoints.Add(PointIndex);
			}
		
			// 构建Edge连通性 - 纯无向边处理
			for (int32 i = 0; i < Vertices.Num(); i++)
			{
				int64 Vertex = Vertices[i];
				
				int64 VertexToHedgeNext = GetVertexHedgeNext(VCI, Vertex);
				int64 VertexToHedgePrev = GetVertexHedgePrev(VCI, Vertex);
				int64 PointOtherNext = GetVertexPoint(VCI, VertexToHedgeNext);
				int64 PointOtherPrev = GetVertexPoint(VCI, VertexToHedgePrev);
				if(PointOtherNext != PointIndex)
				{
					FVexKit_Edge Edge(PointIndex, PointOtherNext);
					LocalEdgeSet.Add(Edge);
					FInt64Point VtxPair;
					VtxPair[Edge.PtNum0 == PointIndex] = Vertex;
					VtxPair[Edge.PtNum0 == PointOtherNext] = VertexToHedgeNext;
					LocalEdgeToVtxPairSet.FindOrAdd(Edge).Add(VtxPair);
				}
				if(PointOtherPrev != PointIndex)
				{
					FVexKit_Edge Edge(PointIndex, PointOtherPrev);
					LocalEdgeSet.Add(Edge);
					FInt64Point VtxPair;
					VtxPair[Edge.PtNum0 == PointIndex] = Vertex;
					VtxPair[Edge.PtNum0 == PointOtherPrev] = VertexToHedgePrev;
					LocalEdgeToVtxPairSet.FindOrAdd(Edge).Add(VtxPair);
				}
			}

			LocalPointToPrimsMap.Add(PointIndex, TSet(GetPointPrims(VCI,PointIndex)));
		}

		// 第二步：分析顶点valence和边界情况
		// 增强：添加非流形检测
		for (const auto& Edge : LocalEdgeSet)
		{
			int64 Pt0 = Edge.PtNum0;
			int64 Pt1 = Edge.PtNum1;

			TSet<int64> Prims0 = LocalPointToPrimsMap[Pt0];
			TSet<int64> Prims1 = LocalPointToPrimsMap[Pt1];

			TSet<int64> EdgePrims = Prims0.Intersect(Prims1);
			int32 NumPrims = EdgePrims.Num();
			bool bIsManifold = NumPrims == 2;
			
			// 非流形检测：如果某条边连接3+个面，标记为复杂拓扑
			if (!bIsManifold)
			{
				NonManifoldPoints.Add(Pt0);
				NonManifoldPoints.Add(Pt1);
				
				JunctionPoints.Remove(Pt0);
				JunctionPoints.Remove(Pt1);

				TerminatorPoints.Remove(Pt0);
				TerminatorPoints.Remove(Pt1);
				// 非流形点通常需要特殊处理或跳过bevel
				continue; // 跳过非流形点的bevel处理
			}
			BevelEdges.Add(Edge);
		}
	});
	Ctx.Commit();
	InNode.FetchLog(Ctx);

	if (NonManifoldPoints.Num() > 0)
		UE_LOG(LogTemp, Warning, TEXT("检测到 %d 个非流形点，跳过bevel处理"), NonManifoldPoints.Num());

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		for (const FVexKit_Edge& Edge : BevelEdges)
		{
			FVector Pos0 = GetP(VCI, Edge.PtNum0);
			FVector Pos1 = GetP(VCI, Edge.PtNum1);
			
			// 计算Edge方向和长度
			FVector EdgeDir = Pos1 - Pos0;
			float EdgeLength = EdgeDir.Size();
			EdgeDir.Normalize();
			
			// 跳过过短的Edge
			if (EdgeLength < Parameter.BevelDistance * 2.0f) continue;
			
			// 计算实际的bevel距离
			float ActualBevelDistance = FMath::Min(Parameter.BevelDistance, EdgeLength * 0.4f);
			
			// 在Edge两端创建bevel点
			// 新策略：基于Edge端点顺序，保持一致性
			uint32 BevelSegments = FMath::Max(1, Parameter.BevelSegments);
			TArray<int64> BevelPt0List;
			TArray<int64> BevelPt1List;
			for(uint32 I = 0; I < BevelSegments; I++)
			{
				float BevelDistance = ActualBevelDistance * (1.f - (float(I) / BevelSegments));
				FVector BevelPos0 = Pos0 + EdgeDir * BevelDistance;  // 靠近PtNum0
				FVector BevelPos1 = Pos1 - EdgeDir * BevelDistance;  // 靠近PtNum1

				int64 BevelPt0 = AddPoint(VCI, BevelPos0);
				int64 BevelPt1 = AddPoint(VCI, BevelPos1);

				BevelPt0List.Add(BevelPt0);
				BevelPt1List.Add(BevelPt1);
			}
			BevelPt0List.Add(Edge.PtNum0);
			BevelPt1List.Add(Edge.PtNum1);
			
			int32 BevelJunctionPointRemap0 = BevelJunctionPointsList.Add(MoveTemp(BevelPt0List));
			int32 BevelJunctionPointRemap1 = BevelJunctionPointsList.Add(MoveTemp(BevelPt1List));
			
			EdgeToBevelJunctionPointsRemap.Add(Edge, FInt64Point(BevelJunctionPointRemap0, BevelJunctionPointRemap1));
		}
	});
	Ctx.Commit();
	InNode.FetchLog(Ctx);

	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIndex = VCI.SourceElem;
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, PrimIndex);
		bool bPrimValid = (PrimType == EVexKit_PrimitiveType::POLYGON) || 
						 (PrimType == EVexKit_PrimitiveType::POLYLINE);
		if(!bPrimValid) return;
		
		TArray<int64> OriginalPoints = GetPrimPoints(VCI, PrimIndex);
		if (OriginalPoints.Num() < 3) return;
		
		// 获取原始点位置
		TArray<FVector> OriginalPositions;
		for (int64 PointIndex : OriginalPoints)
		{
			FVector Pos = GetP(VCI, PointIndex);
			OriginalPositions.Add(Pos);
		}
		
		// 创建新的primitive点列表
		TArray<int64> NewPrimPoints;
		TArray<TArray<int64>> EdgeSlicePoints;
		TArray<TArray<int64>> EdgeJunctionPoints;
		TArray<TArray<FVector>> EdgeJunctionPositions;
		
		for (int32 i = 0; i < OriginalPoints.Num(); i++)
		{
			int32 prev_i = (i - 1 + OriginalPoints.Num()) % OriginalPoints.Num();
			int32 next_i = (i + 1) % OriginalPoints.Num();
			
			int64 CurrentPt = OriginalPoints[i];
			int64 PrevPt = OriginalPoints[prev_i];
			int64 NextPt = OriginalPoints[next_i];

			FVector& CurrentPos = OriginalPositions[i];
			
			// 检查顶点类型
			bool bIsJunction = JunctionPoints.Contains(CurrentPt);
			bool bIsTerminator = TerminatorPoints.Contains(CurrentPt);
			
			// 获取相邻的bevel点 - 纯Edge-based方法
			FVexKit_Edge PrevEdge(PrevPt, CurrentPt);
			FVexKit_Edge NextEdge(CurrentPt, NextPt);

			int64 TargetBevelPt = VexKit_INDEX_NONE_64;
			
			bool bPrevEdgeBeveled = BevelEdges.Contains(PrevEdge) && EdgeToBevelJunctionPointsRemap.Contains(PrevEdge);
			bool bNextEdgeBeveled = BevelEdges.Contains(NextEdge) && EdgeToBevelJunctionPointsRemap.Contains(NextEdge);
			TArray<int64>* PrevJunctionBevelPoints = nullptr;
			TArray<int64>* NextJunctionBevelPoints = nullptr;
			int64 PrevBevelPt = VexKit_INDEX_NONE_64;
			int64 NextBevelPt = VexKit_INDEX_NONE_64;
			FVector PrevBevelPos;
			FVector NextBevelPos;

			if(bPrevEdgeBeveled)
			{
				const FInt64Point& PrevBevelPair = EdgeToBevelJunctionPointsRemap[PrevEdge];
				int64 PrevBevelRemapI = (PrevEdge.PtNum1 == CurrentPt) ? PrevBevelPair[1] : PrevBevelPair[0];
				PrevJunctionBevelPoints = &BevelJunctionPointsList[PrevBevelRemapI];
				PrevBevelPt = (*PrevJunctionBevelPoints)[0];
				PrevBevelPos = GetP(VCI, PrevBevelPt);
			}
			if(bNextEdgeBeveled)
			{
				const FInt64Point& NextBevelPair = EdgeToBevelJunctionPointsRemap[NextEdge];
				int64 NextBevelRemapI = (NextEdge.PtNum0 == CurrentPt) ? NextBevelPair[0] : NextBevelPair[1];
				NextJunctionBevelPoints = &BevelJunctionPointsList[NextBevelRemapI]; 
				NextBevelPt = (*NextJunctionBevelPoints)[0];
				NextBevelPos = GetP(VCI, NextBevelPt);
			}
			
			if(bPrevEdgeBeveled && bNextEdgeBeveled) // 两边都bevel,取中点
			{
				FVector MidBevelPos = CurrentPos + (PrevBevelPos - CurrentPos) + (NextBevelPos - CurrentPos);
				int64 MidBevelPt = AddPoint(VCI, MidBevelPos);
				TargetBevelPt = MidBevelPt;
				
				uint32 BevelSegments = FMath::Max(1, Parameter.BevelSegments);
				TArray<int64> PrevEdgeBevelPoints;
				TArray<int64> NextEdgeBevelPoints;
				TArray<FVector> PrevEdgeBevelPositions;
				TArray<FVector> NextEdgeBevelPositions;
				for(uint32 I = 0; I < BevelSegments; I++)
				{
					float Weight = float(I) / BevelSegments;
					FVector BevelPosToPrev = FMath::Lerp(MidBevelPos, PrevBevelPos, Weight);
					FVector BevelPosToNext = FMath::Lerp(MidBevelPos, NextBevelPos, Weight);

					int64 BevelPtToPrev = AddPoint(VCI, BevelPosToPrev);
					int64 BevelPtToNext = AddPoint(VCI, BevelPosToNext);

					PrevEdgeBevelPoints.Add(BevelPtToPrev);
					NextEdgeBevelPoints.Add(BevelPtToNext);

					PrevEdgeBevelPositions.Add(BevelPosToPrev);
					NextEdgeBevelPositions.Add(BevelPosToNext);
				}
				PrevEdgeBevelPoints.Add(PrevBevelPt);
				NextEdgeBevelPoints.Add(NextBevelPt);

				PrevEdgeBevelPositions.Add(PrevBevelPos);
				NextEdgeBevelPositions.Add(NextBevelPos);
				
				EdgeSlicePoints.Add(PrevEdgeBevelPoints);
				EdgeSlicePoints.Add(NextEdgeBevelPoints);

				EdgeJunctionPoints.Add(PrevEdgeBevelPoints);
				EdgeJunctionPoints.Add(*NextJunctionBevelPoints);
				EdgeJunctionPoints.Add(NextEdgeBevelPoints);
				EdgeJunctionPoints.Add(*PrevJunctionBevelPoints);

				EdgeJunctionPositions.Add(PrevEdgeBevelPositions);
				TArray<FVector> NextJunctionBevelPositions;
				for (int64 PtNum : *NextJunctionBevelPoints) 
					NextJunctionBevelPositions.Add(GetP(VCI, PtNum));
				EdgeJunctionPositions.Add(NextJunctionBevelPositions);
				EdgeJunctionPositions.Add(NextEdgeBevelPositions);
				TArray<FVector> PrevJunctionBevelPositions;
				for (int64 PtNum : *PrevJunctionBevelPoints) 
					PrevJunctionBevelPositions.Add(GetP(VCI, PtNum));
				EdgeJunctionPositions.Add(PrevJunctionBevelPositions);
				
			}
			else if(bPrevEdgeBeveled && !bNextEdgeBeveled) // 前边bevel，连后边的bevel点
			{
				TargetBevelPt = NextBevelPt;
				EdgeSlicePoints.Add(*PrevJunctionBevelPoints);
			}
			else if(!bPrevEdgeBeveled && bNextEdgeBeveled) // 后边bevel，连前边的bevel点
			{
				TargetBevelPt = PrevBevelPt;
				EdgeSlicePoints.Add(*NextJunctionBevelPoints);
			}
			else
			{
				TargetBevelPt = CurrentPt;
			}

			NewPrimPoints.Add(TargetBevelPt);
				
		}
		
		if(NewPrimPoints.Num() >= 3)
		{
			for(int64 I = 1,N = EdgeSlicePoints.Num(); I < N; I+=2)
			{
				TArray<int64>& SlicePoints0 = EdgeSlicePoints[I];
				TArray<int64>& SlicePoints1 = EdgeSlicePoints[(I+1)%N];
				ensure(SlicePoints0.Num() == SlicePoints1.Num());
				for(int64 J = 0,M = SlicePoints0.Num(); J < M-1; J++)
					AddPrim(VCI, static_cast<EVexKit_PrimitiveType>(PrimType), {SlicePoints0[J+1],SlicePoints1[J+1],SlicePoints1[J],SlicePoints0[J]});
			}

			for(int64 I = 0,N = EdgeJunctionPoints.Num(); I < N; I+=4)
			{
				TArray<int64>& JunctionPointsXBegin = EdgeJunctionPoints[I];
				TArray<int64>& JunctionPointsXEnd = EdgeJunctionPoints[(I+1)%N];
				TArray<int64>& JunctionPointsYBegin = EdgeJunctionPoints[(I+2)%N];
				TArray<int64>& JunctionPointsYEnd = EdgeJunctionPoints[(I+3)%N];
				TArray<TArray<int64>> GridPtNums;
				TArray<FVector>& JunctionPointsXBegin_Pos = EdgeJunctionPositions[I];
				TArray<FVector>& JunctionPointsXEnd_Pos = EdgeJunctionPositions[(I+1)%N];
				TArray<FVector>& JunctionPointsYBegin_Pos = EdgeJunctionPositions[(I+2)%N];
				TArray<FVector>& JunctionPointsYEnd_Pos = EdgeJunctionPositions[(I+3)%N];

				int32 GridSizeX = JunctionPointsXBegin.Num();
				int32 GridSizeY = JunctionPointsYBegin.Num();
				GridPtNums.SetNum(GridSizeX);
				for (int32 i = 0; i < GridSizeX; i++) GridPtNums[i].SetNum(GridSizeY);
				
				for (int32 i = 0; i < GridSizeX; i++)
				{
					GridPtNums[i][0] = JunctionPointsXBegin[i];
					GridPtNums[i][GridSizeY-1] = JunctionPointsXEnd[i];
				}
				for (int32 j = 0; j < GridSizeY; j++)
				{
					GridPtNums[0][j] = JunctionPointsYBegin[j];
					GridPtNums[GridSizeX-1][j] = JunctionPointsYEnd[j];
				}
				
				for (int32 i = 1; i < GridSizeX - 1; i++)
				{
					for (int32 j = 1; j < GridSizeY - 1; j++)
					{
						float AlphaX = static_cast<float>(i) / static_cast<float>(GridSizeX - 1);
						float AlphaY = static_cast<float>(j) / static_cast<float>(GridSizeY - 1);
						FVector PosXBegin = FMath::Lerp(JunctionPointsXBegin_Pos[i], JunctionPointsXEnd_Pos[i], AlphaY);
						FVector PosXEnd = FMath::Lerp(JunctionPointsXBegin_Pos[i], JunctionPointsXEnd_Pos[i], AlphaY);
						FVector PosYBegin = FMath::Lerp(JunctionPointsYBegin_Pos[j], JunctionPointsYEnd_Pos[j], AlphaX);
						FVector PosYEnd = FMath::Lerp(JunctionPointsYBegin_Pos[j], JunctionPointsYEnd_Pos[j], AlphaX);
						FVector GridPos = (PosXBegin + PosXEnd + PosYBegin + PosYEnd) * 0.25f;
						GridPtNums[i][j] = AddPoint(VCI, GridPos);
					}
				}
				
				for (int32 i = 0; i < GridSizeX - 1; i++)
					for (int32 j = 0; j < GridSizeY - 1; j++)
						AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {GridPtNums[i][j+1],GridPtNums[i+1][j+1],GridPtNums[i+1][j],GridPtNums[i][j]});
			}
			AddPrim(VCI, PrimType, NewPrimPoints);
			RemovePrim(VCI, PrimIndex, false);
		}
	});
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}