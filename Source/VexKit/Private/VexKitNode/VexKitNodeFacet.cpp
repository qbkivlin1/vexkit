#include "VexKitNode/VexKitNodeFacet.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeFacet::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeFacetParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	FVexKit_SpinLock Lock;

	// 1. Pre-Compute Normals
	if (Param.bPreComputeNormals)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
		{
			TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
			FVector N = VexKit_Math::GetPrimNormal(GetP_Batch(VCI, Pts));
			if (Param.bMakeNormalsUnitLength) N.Normalize();
			SetPrimAttrib(VCI, TEXT("N"), VCI.SourceElem, N);
		});
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}

	// 2. Unique Points - 分离共享点
	if (Param.bUniquePoints)
	{
		TMap<int64, TArray<TPair<int64, int32>>> PointToPrimVtx; // 点 -> [(PrimId, VtxIdx)]
		
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			const int64 NumPrims = GetNumPrim(VCI);
			for (int64 PrimId = 0; PrimId < NumPrims; PrimId++)
			{
				TArray<int64> Pts = GetPrimPoints(VCI, PrimId);
				for (int32 I = 0; I < Pts.Num(); I++)
					PointToPrimVtx.FindOrAdd(Pts[I]).Add(TPair<int64, int32>(PrimId, I));
			}
		});
		Ctx.Reset();

		// 为共享点创建副本
		TMap<int64, TMap<int64, int64>> PrimPointRemap; // PrimId -> (OldPt -> NewPt)
		
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			for (auto& Pair : PointToPrimVtx)
			{
				if (Pair.Value.Num() <= 1) continue;
				
				int64 OrigPt = Pair.Key;
				FVector Pos = GetP(VCI, OrigPt);
				
				// 第一个面保留原点，其他面创建新点
				for (int32 I = 1; I < Pair.Value.Num(); I++)
				{
					int64 PrimId = Pair.Value[I].Key;
					int64 NewPt = AddPoint(VCI, Pos);
					PrimPointRemap.FindOrAdd(PrimId).Add(OrigPt, NewPt);
				}
			}
		});
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();

		// 更新Prim引用
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
		{
			TMap<int64, int64>* Remap = PrimPointRemap.Find(VCI.SourceElem);
			if (!Remap) return;
			
			TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
			bool bChanged = false;
			for (int64& Pt : Pts)
			{
				if (int64* NewPt = Remap->Find(Pt))
				{
					Pt = *NewPt;
					bChanged = true;
				}
			}
			if (bChanged) SetPrimPoints(VCI, VCI.SourceElem, Pts);
		});
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}

	// 3. Consolidate Points - 合并距离内的点
	if (Param.Consolidate == EVexKitFacetConsolidate::ConsolidatePoints)
	{
		FVexKit_Geo& Geo = Ctx.GeoInput.Outputs[0];
		const int64 NumPts = Geo.GetNumPoint();
		
		TArray<FVector> Positions;
		Positions.SetNum(NumPts);
		
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
		{
			UE::TScopeLock ScopeLock(Lock);
			Positions[VCI.SourceElem] = GetP(VCI, VCI.SourceElem);
		});
		Ctx.Reset();

		// 空间哈希
		const double CellSize = FMath::Max(Param.Distance, 0.0001);
		TMap<FIntVector, TArray<int64>> Hash;
		auto GetCell = [CellSize](const FVector& P) { return FIntVector(FMath::FloorToInt(P.X/CellSize), FMath::FloorToInt(P.Y/CellSize), FMath::FloorToInt(P.Z/CellSize)); };
		
		for (int64 I = 0; I < NumPts; I++) Hash.FindOrAdd(GetCell(Positions[I])).Add(I);

		TMap<int64, int64> Remap;
		TSet<int64> Processed;
		const double DistSq = Param.Distance * Param.Distance;

		for (int64 I = 0; I < NumPts; I++)
		{
			if (Processed.Contains(I)) continue;
			FIntVector Cell = GetCell(Positions[I]);
			
			for (int32 DX = -1; DX <= 1; DX++)
			for (int32 DY = -1; DY <= 1; DY++)
			for (int32 DZ = -1; DZ <= 1; DZ++)
			{
				if (auto* Pts = Hash.Find(FIntVector(Cell.X+DX, Cell.Y+DY, Cell.Z+DZ)))
					for (int64 J : *Pts)
						if (!Processed.Contains(J) && J != I && FVector::DistSquared(Positions[I], Positions[J]) <= DistSq)
						{
							Remap.Add(J, I);
							Processed.Add(J);
						}
			}
			Processed.Add(I);
		}

		// 更新Prim引用
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
		{
			TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
			TArray<int64> NewPts;
			int64 Last = VexKit_INDEX_NONE_64;
			for (int64 P : Pts)
			{
				int64 N = Remap.Contains(P) ? Remap[P] : P;
				if (N != Last) { NewPts.Add(N); Last = N; }
			}
			if (NewPts.Num() > 1 && NewPts[0] == NewPts.Last()) NewPts.Pop();
			if (NewPts.Num() >= 3) SetPrimPoints(VCI, VCI.SourceElem, NewPts);
		});
		Ctx.Commit();

		// 删除合并的点
		TSet<int64> ToRemove;
		for (auto& P : Remap) ToRemove.Add(P.Key);
		
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
		{
			if (ToRemove.Contains(VCI.SourceElem)) RemovePoint(VCI, VCI.SourceElem, false);
		});
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}

	// 4. Cusp Polygons - 按角度分离点创建硬边
	if (Param.bCuspPolygons)
	{
		const double CosThreshold = FMath::Cos(FMath::DegreesToRadians(Param.CuspAngle));
		
		// 构建边到面法线的映射
		TMap<FVexKit_Edge, TArray<TPair<int64, FVector>>> EdgeToFaceNormals;
		
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			const int64 NumPrims = GetNumPrim(VCI);
			for (int64 PrimId = 0; PrimId < NumPrims; PrimId++)
			{
				TArray<int64> Pts = GetPrimPoints(VCI, PrimId);
				FVector N = VexKit_Math::GetPrimNormal(GetP_Batch(VCI, Pts));
				
				for (int32 I = 0; I < Pts.Num(); I++)
				{
					int64 Pt1 = Pts[I], Pt2 = Pts[(I + 1) % Pts.Num()];
					FVexKit_Edge Edge(FMath::Min(Pt1, Pt2), FMath::Max(Pt1, Pt2));
					EdgeToFaceNormals.FindOrAdd(Edge).Add(TPair<int64, FVector>(PrimId, N));
				}
			}
		});
		Ctx.Reset();

		// 找到需要分离的边
		TSet<FVexKit_Edge> EdgesToSplit;
		for (auto& Pair : EdgeToFaceNormals)
		{
			if (Pair.Value.Num() != 2) continue;
			double Dot = FVector::DotProduct(Pair.Value[0].Value, Pair.Value[1].Value);
			if (Dot < CosThreshold)
				EdgesToSplit.Add(Pair.Key);
		}

		if (EdgesToSplit.Num() > 0)
		{
			// 为需要分离的边创建新点
			TMap<TPair<int64, int64>, int64> PrimPtToNewPt; // (PrimId, OldPt) -> NewPt
			
			Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
			{
				for (const FVexKit_Edge& Edge : EdgesToSplit)
				{
					auto& FaceNormals = EdgeToFaceNormals[Edge];
					if (FaceNormals.Num() != 2) continue;
					
					// 第二个面的边点需要创建新点
					int64 Prim2 = FaceNormals[1].Key;
					
					FVector PosA = GetP(VCI, Edge.PtNum0);
					FVector PosB = GetP(VCI, Edge.PtNum1);
					
					int64 NewPtA = AddPoint(VCI, PosA);
					int64 NewPtB = AddPoint(VCI, PosB);
					
					PrimPtToNewPt.Add(TPair<int64, int64>(Prim2, Edge.PtNum0), NewPtA);
					PrimPtToNewPt.Add(TPair<int64, int64>(Prim2, Edge.PtNum1), NewPtB);
				}
			});
			Ctx.Commit();
			Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
			Ctx.GeoInput.CopyInputsToOutputs();

			// 更新Prim引用
			Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
			{
				TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
				bool bChanged = false;
				for (int64& Pt : Pts)
				{
					if (int64* NewPt = PrimPtToNewPt.Find(TPair<int64, int64>(VCI.SourceElem, Pt)))
					{
						Pt = *NewPt;
						bChanged = true;
					}
				}
				if (bChanged) SetPrimPoints(VCI, VCI.SourceElem, Pts);
			});
			Ctx.Commit();
			Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
			Ctx.GeoInput.CopyInputsToOutputs();
		}
	}

	// 5. Orient Polygons - 统一面朝向
	if (Param.bOrientPolygons)
	{
		// 使用连通性传播统一法线方向
		// 简化实现：基于第一个面的法线方向
		TMap<FVexKit_Edge, TArray<int64>> EdgeToPrims;
		TMap<int64, FVector> PrimNormals;
		
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			const int64 NumPrims = GetNumPrim(VCI);
			for (int64 PrimId = 0; PrimId < NumPrims; PrimId++)
			{
				TArray<int64> Pts = GetPrimPoints(VCI, PrimId);
				PrimNormals.Add(PrimId, VexKit_Math::GetPrimNormal(GetP_Batch(VCI, Pts)));
				
				for (int32 I = 0; I < Pts.Num(); I++)
				{
					int64 Pt1 = Pts[I], Pt2 = Pts[(I + 1) % Pts.Num()];
					FVexKit_Edge Edge(FMath::Min(Pt1, Pt2), FMath::Max(Pt1, Pt2));
					EdgeToPrims.FindOrAdd(Edge).AddUnique(PrimId);
				}
			}
		});
		Ctx.Reset();

		// BFS传播
		TSet<int64> Visited;
		TSet<int64> ToReverse;
		TQueue<int64> Queue;
		
		if (PrimNormals.Num() > 0)
		{
			Queue.Enqueue(0);
			Visited.Add(0);
			
			while (!Queue.IsEmpty())
			{
				int64 CurrPrim;
				Queue.Dequeue(CurrPrim);
				FVector CurrN = PrimNormals[CurrPrim];
				if (ToReverse.Contains(CurrPrim)) CurrN = -CurrN;
				
				// 找相邻面
				for (auto& Pair : EdgeToPrims)
				{
					if (!Pair.Value.Contains(CurrPrim)) continue;
					for (int64 NeighborPrim : Pair.Value)
					{
						if (NeighborPrim == CurrPrim || Visited.Contains(NeighborPrim)) continue;
						
						FVector NeighborN = PrimNormals[NeighborPrim];
						if (FVector::DotProduct(CurrN, NeighborN) < 0)
							ToReverse.Add(NeighborPrim);
						
						Visited.Add(NeighborPrim);
						Queue.Enqueue(NeighborPrim);
					}
				}
			}
		}

		if (ToReverse.Num() > 0)
		{
			Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
			{
				if (ToReverse.Contains(VCI.SourceElem))
				{
					TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
					Algo::Reverse(Pts);
					SetPrimPoints(VCI, VCI.SourceElem, Pts);
				}
			});
			Ctx.Commit();
			Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
			Ctx.GeoInput.CopyInputsToOutputs();
		}
	}

	// 6. Remove Degenerate
	if (Param.bRemoveDegenerate)
	{
		TSet<int64> DegeneratePrims;
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
		{
			TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
			if (Pts.Num() < 3)
			{
				UE::TScopeLock ScopeLock(Lock);
				DegeneratePrims.Add(VCI.SourceElem);
				return;
			}
			double Area = VexKit_Math::GetPrimArea(GetP_Batch(VCI, Pts));
			if (Area < SMALL_NUMBER)
			{
				UE::TScopeLock ScopeLock(Lock);
				DegeneratePrims.Add(VCI.SourceElem);
			}
		});
		Ctx.Reset();

		if (DegeneratePrims.Num() > 0)
		{
			Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
			{
				if (DegeneratePrims.Contains(VCI.SourceElem))
					RemovePrim(VCI, VCI.SourceElem);
			});
			Ctx.Commit();
			Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
			Ctx.GeoInput.CopyInputsToOutputs();
		}
	}

	// 7. Post-Compute Normals
	if (Param.bPostComputeNormals)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
		{
			TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
			FVector N = VexKit_Math::GetPrimNormal(GetP_Batch(VCI, Pts));
			if (Param.bMakeNormalsUnitLength) N.Normalize();
			if (Param.bReverseNormals) N = -N;
			SetPrimAttrib(VCI, TEXT("N"), VCI.SourceElem, N);
		});
		Ctx.Commit();
	}

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;

	return true;
}
