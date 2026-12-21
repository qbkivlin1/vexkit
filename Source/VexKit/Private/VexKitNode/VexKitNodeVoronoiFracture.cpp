#include "VexKitNode/VexKitNodeVoronoiFracture.h"
#include "VexKitNode/VexKitNodeBoolean.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

void UVexKitNodeVoronoiFracture::ComputeVoronoiCells(const TArray<FVector>& CellPoints, const FVector& BoundsMin, const FVector& BoundsMax, TArray<FVexKit_VoronoiCell>& OutCells)
{
	OutCells.SetNum(CellPoints.Num());
	const FVector BoundsSize = BoundsMax - BoundsMin;
	const FVector Padding = BoundsSize * 0.5;
	const FVector PaddedMin = BoundsMin - Padding;
	const FVector PaddedMax = BoundsMax + Padding;
	
	for (int32 I = 0; I < CellPoints.Num(); I++)
	{
		FVexKit_VoronoiCell& Cell = OutCells[I];
		Cell.CellPointIndex = I;
		Cell.CellCenter = CellPoints[I];
		
		// 初始化为边界盒
		Cell.Vertices = {
			FVector(PaddedMin.X, PaddedMin.Y, PaddedMin.Z),
			FVector(PaddedMax.X, PaddedMin.Y, PaddedMin.Z),
			FVector(PaddedMax.X, PaddedMax.Y, PaddedMin.Z),
			FVector(PaddedMin.X, PaddedMax.Y, PaddedMin.Z),
			FVector(PaddedMin.X, PaddedMin.Y, PaddedMax.Z),
			FVector(PaddedMax.X, PaddedMin.Y, PaddedMax.Z),
			FVector(PaddedMax.X, PaddedMax.Y, PaddedMax.Z),
			FVector(PaddedMin.X, PaddedMax.Y, PaddedMax.Z)
		};
		Cell.Faces = {
			{0, 3, 2, 1}, // Bottom
			{4, 5, 6, 7}, // Top
			{0, 1, 5, 4}, // Front
			{2, 3, 7, 6}, // Back
			{0, 4, 7, 3}, // Left
			{1, 2, 6, 5}  // Right
		};
		
		// 用其他点的中垂面裁剪
		for (int32 J = 0; J < CellPoints.Num(); J++)
		{
			if (I == J) continue;
			FVector MidPoint = (CellPoints[I] + CellPoints[J]) * 0.5;
			FVector PlaneNormal = (CellPoints[J] - CellPoints[I]).GetSafeNormal();
			ClipCellByPlane(Cell, MidPoint, PlaneNormal);
			if (Cell.Vertices.Num() >= 4) Cell.NeighborCells.AddUnique(J);
		}
	}
}

void UVexKitNodeVoronoiFracture::ClipCellByPlane(FVexKit_VoronoiCell& Cell, const FVector& PlanePoint, const FVector& PlaneNormal)
{
	if (Cell.Vertices.Num() == 0) return;
	
	TArray<double> Distances;
	Distances.SetNum(Cell.Vertices.Num());
	for (int32 I = 0; I < Cell.Vertices.Num(); I++)
		Distances[I] = FVector::DotProduct(Cell.Vertices[I] - PlanePoint, PlaneNormal);
	
	bool bAllInside = true, bAllOutside = true;
	for (double D : Distances)
	{
		if (D > KINDA_SMALL_NUMBER) bAllInside = false;
		if (D < -KINDA_SMALL_NUMBER) bAllOutside = false;
	}
	if (bAllInside) return;
	if (bAllOutside) { Cell.Vertices.Empty(); Cell.Faces.Empty(); return; }
	
	TArray<FVector> NewVertices;
	TArray<TArray<int32>> NewFaces;
	
	auto GetOrAddVertex = [&](const FVector& V) -> int32
	{
		for (int32 I = 0; I < NewVertices.Num(); I++)
			if (FVector::DistSquared(NewVertices[I], V) < KINDA_SMALL_NUMBER) return I;
		return NewVertices.Add(V);
	};
	
	TArray<int32> ClipEdgeVertices;
	
	for (const TArray<int32>& Face : Cell.Faces)
	{
		TArray<int32> NewFace;
		for (int32 I = 0; I < Face.Num(); I++)
		{
			int32 Curr = Face[I], Next = Face[(I + 1) % Face.Num()];
			double D0 = Distances[Curr], D1 = Distances[Next];
			
			if (D0 <= KINDA_SMALL_NUMBER)
				NewFace.Add(GetOrAddVertex(Cell.Vertices[Curr]));
			
			if ((D0 < -KINDA_SMALL_NUMBER && D1 > KINDA_SMALL_NUMBER) ||
				(D0 > KINDA_SMALL_NUMBER && D1 < -KINDA_SMALL_NUMBER))
			{
				double T = D0 / (D0 - D1);
				FVector Intersection = FMath::Lerp(Cell.Vertices[Curr], Cell.Vertices[Next], T);
				int32 NewIdx = GetOrAddVertex(Intersection);
				NewFace.Add(NewIdx);
				ClipEdgeVertices.AddUnique(NewIdx);
			}
		}
		if (NewFace.Num() >= 3) NewFaces.Add(NewFace);
	}
	
	// 创建裁剪面
	if (ClipEdgeVertices.Num() >= 3)
	{
		FVector Center = FVector::ZeroVector;
		for (int32 Idx : ClipEdgeVertices) Center += NewVertices[Idx];
		Center /= ClipEdgeVertices.Num();
		
		FVector RefDir = (NewVertices[ClipEdgeVertices[0]] - Center).GetSafeNormal();
		FVector Up = PlaneNormal;
		
		ClipEdgeVertices.Sort([&](int32 A, int32 B)
		{
			FVector DA = (NewVertices[A] - Center).GetSafeNormal();
			FVector DB = (NewVertices[B] - Center).GetSafeNormal();
			double AngleA = FMath::Atan2(FVector::DotProduct(FVector::CrossProduct(RefDir, DA), Up), FVector::DotProduct(RefDir, DA));
			double AngleB = FMath::Atan2(FVector::DotProduct(FVector::CrossProduct(RefDir, DB), Up), FVector::DotProduct(RefDir, DB));
			return AngleA < AngleB;
		});
		
		NewFaces.Add(ClipEdgeVertices);
	}
	
	Cell.Vertices = NewVertices;
	Cell.Faces = NewFaces;
}

FVexKit_Geo UVexKitNodeVoronoiFracture::CreateAllCellsGeo(const TArray<FVexKit_VoronoiCell>& Cells)
{
	using namespace VexKit_Func::Topology;
	
	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Outputs.Add(FVexKit_Geo());
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (const FVexKit_VoronoiCell& Cell : Cells)
		{
			if (Cell.Vertices.Num() < 4 || Cell.Faces.Num() < 4) continue;
			
			TArray<int64> PtIds;
			for (const FVector& V : Cell.Vertices)
				PtIds.Add(AddPoint(VCI, V));
			
			for (const TArray<int32>& Face : Cell.Faces)
			{
				if (Face.Num() < 3) continue;
				TArray<int64> FacePts;
				for (int32 Idx : Face) FacePts.Add(PtIds[Idx]);
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, FacePts);
			}
		}
	});
	Ctx.Commit();
	
	return Ctx.GeoInput.Outputs[0];
}

FVexKit_Geo UVexKitNodeVoronoiFracture::CreateCellGeo(const FVexKit_VoronoiCell& Cell)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	FVexKit_VexContext Ctx;
	Ctx.GeoInput.Outputs.Add(FVexKit_Geo());
	Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		TArray<int64> PtIds;
		for (const FVector& V : Cell.Vertices)
			PtIds.Add(AddPoint(VCI, V));
		
		for (const TArray<int32>& Face : Cell.Faces)
		{
			if (Face.Num() < 3) continue;
			TArray<int64> FacePts;
			for (int32 Idx : Face) FacePts.Add(PtIds[Idx]);
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, FacePts);
		}
	});
	Ctx.Commit();
	
	return Ctx.GeoInput.Outputs[0];
}

bool UVexKitNodeVoronoiFracture::CookBooleanIntersect(const FVexKit_Geo& GeoA, const FVexKit_Geo& GeoB, FVexKit_Geo& OutGeo, FString& Log)
{
	FVexKitNodeBooleanParameter BoolParam;
	BoolParam.Operation = EVexKit_BooleanOperation::Intersect;
	BoolParam.bTriangulateOutput = true;
	BoolParam.InputCount = 2;
	BoolParam.OutputCount = 1;
	
	FVexKitDataNode BoolNode;
	BoolNode.Parameter = FInstancedStruct::Make(BoolParam);
	BoolNode.GeoInput.Inputs.Add(GeoA);
	BoolNode.GeoInput.Inputs.Add(GeoB);
	
	UVexKitNodeBoolean* BoolCDO = Cast<UVexKitNodeBoolean>(UVexKitNodeBoolean::StaticClass()->ClassDefaultObject);
	const bool bSuccess = BoolCDO->Cook(BoolNode);
	
	Log += BoolNode.Log;
	if (bSuccess && BoolNode.GeoInput.Outputs.Num() > 0)
	{
		OutGeo = BoolNode.GeoInput.Outputs[0];
		return true;
	}
	return false;
}

bool UVexKitNodeVoronoiFracture::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVoronoiFractureParameter>();
	
	if (InNode.GeoInput.Inputs.Num() < 2)
	{
		InNode.Log += TEXT("Error: Voronoi Fracture requires two inputs (geometry and cell points).\n");
		return false;
	}
	
	// 收集细胞点
	TArray<FVector> CellPoints;
	FVexKit_SpinLock PointsLock;
	FVexKit_VexContext CtxPoints;
	CtxPoints.GeoInput.Inputs.Add(InNode.GeoInput.Inputs[1]);
	CtxPoints.GeoInput.CopyInputsToOutputs();
	CtxPoints.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		PointsLock.Lock();
		CellPoints.Add(GetP(VCI, VCI.SourceElem));
		PointsLock.Unlock();
	});
	CtxPoints.Reset();
	
	if (CellPoints.Num() == 0)
	{
		InNode.Log += TEXT("Warning: No cell points provided.\n");
		InNode.GeoInput.CopyInputsToOutputs();
		return true;
	}
	
	// 计算输入几何体边界
	FVector BoundsMin(MAX_dbl), BoundsMax(-MAX_dbl);
	FVexKit_SpinLock BoundsLock;
	FVexKit_VexContext CtxBounds;
	CtxBounds.GeoInput.Inputs.Add(InNode.GeoInput.Inputs[0]);
	CtxBounds.GeoInput.CopyInputsToOutputs();
	CtxBounds.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		FVector P = GetP(VCI, VCI.SourceElem);
		BoundsLock.Lock();
		BoundsMin = BoundsMin.ComponentMin(P);
		BoundsMax = BoundsMax.ComponentMax(P);
		BoundsLock.Unlock();
	});
	CtxBounds.Reset();
	
	// 计算Voronoi单元格
	TArray<FVexKit_VoronoiCell> Cells;
	ComputeVoronoiCells(CellPoints, BoundsMin, BoundsMax, Cells);
	
	// 创建所有单元格的Geo
	FVexKit_Geo AllCellsGeo = CreateAllCellsGeo(Cells);
	
	// 一次性Boolean Intersect
	FVexKit_Geo ResultGeo;
	FString BoolLog;
	if (!CookBooleanIntersect(InNode.GeoInput.Inputs[0], AllCellsGeo, ResultGeo, BoolLog))
	{
		InNode.Log += FString::Printf(TEXT("Boolean failed: %s\n"), *BoolLog);
		InNode.GeoInput.CopyInputsToOutputs();
		return false;
	}
	
	// 设置组
	if (!Param.InteriorGroup.IsEmpty() || !Param.ExteriorGroup.IsEmpty())
	{
		FVexKit_VexContext CtxGroup;
		CtxGroup.GeoInput.Inputs.Add(ResultGeo);
		CtxGroup.GeoInput.CopyInputsToOutputs();
		
		// TODO: 区分interior和exterior面需要更复杂的逻辑
		// 目前简化处理：所有面都标记为exterior
		if (!Param.ExteriorGroup.IsEmpty())
		{
			CtxGroup.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
			{
				SetGroup(VCI, EVexKit_AttribOwner::PRIMITIVE, Param.ExteriorGroup, VCI.SourceElem, true);
			});
		}
		CtxGroup.Commit();
		ResultGeo = CtxGroup.GeoInput.Outputs[0];
	}
	
	// 创建约束几何体（第二个输出）
	FVexKit_VexContext CtxConstraint;
	CtxConstraint.GeoInput.Outputs.Add(FVexKit_Geo());
	CtxConstraint.GeoInput.Inputs = CtxConstraint.GeoInput.Outputs;
	CtxConstraint.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		// 为每个单元格创建一个点
		for (int32 I = 0; I < Cells.Num(); I++)
		{
			int64 PtId = AddPoint(VCI, Cells[I].CellCenter);
			SetPointAttrib(VCI, TEXT("piece"), PtId, static_cast<int64>(I));
			SetPointAttrib(VCI, TEXT("name"), PtId, FString::Printf(TEXT("%s%d"), *Param.PiecePrefix, I));
		}
		
		// 创建相邻单元格之间的连接线
		TSet<FVexKit_Edge> AddedEdges;
		for (int32 I = 0; I < Cells.Num(); I++)
		{
			for (int64 Neighbor : Cells[I].NeighborCells)
			{
				FVexKit_Edge E(I, Neighbor);
				if (!AddedEdges.Contains(E))
				{
					AddedEdges.Add(E);
					AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, {static_cast<int64>(I), Neighbor});
				}
			}
		}
	});
	CtxConstraint.Commit();
	
	// 设置输出
	InNode.GeoInput.Outputs.SetNum(2);
	InNode.GeoInput.Outputs[0] = ResultGeo;
	InNode.GeoInput.Outputs[1] = CtxConstraint.GeoInput.Outputs[0];
	
	return true;
}
