// Fill out your copyright notice in the Description page of Project Settings.

#include "VexKitNode/VexKitNodeBoolean.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

// ============================================================================
// Cook - 布尔运算主入口
// ============================================================================
// 算法流程：
// 1. 合并两个Mesh并标记来源
// 2. 保存原始geo副本（用于最后恢复不受影响的prim）
// 3. 三角化所有多边形（仅用于计算）
// 4. 构建BVH加速结构
// 5. 检测所有三角形对的相交
// 6. 沿交线切割三角形
// 7. 根据Winding Number分类三角形
// 8. 根据布尔操作类型提取结果
// 9. 写入结果（复用原始geo中不受影响的prim）
bool UVexKitNodeBoolean::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const FVexKitNodeBooleanParameter& Parameter = InNode.Parameter.Get<FVexKitNodeBooleanParameter>();
	const double Tolerance = Parameter.GetTolerance();

	// 检查输入
	if (InNode.GeoInput.Inputs.Num() < 2)
	{
		InNode.Log += TEXT("Error: Boolean requires two inputs.\n");
		return false;
	}

	// Step 0: 合并两个输入并标记来源
	FVexKit_VexContext VexContext;
	VexContext.GeoInput = InNode.GeoInput;
	VexContext.GeoInput.CopyInputsToOutputs();
	
	// 为输入A的所有prim设置 __bool_mesh_id = 1
	VexContext.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("__bool_mesh_id"), VCI.SourceElem, 1LL);
	});
	VexContext.Commit();
	
	// 合并输入B
	FVexKit_Geo& GeoA = VexContext.GeoInput.Outputs[0];
	const FVexKit_Geo& GeoB = InNode.GeoInput.Inputs[1];
	GeoA.Merge(GeoB);
	
	// Step 1: 保存merge后的geo副本（三角化前），用于最后恢复不受影响的prim
	FVexKit_Geo MergedGeoBeforeTriangulate = GeoA;

	// Step 2: 三角化（仅用于计算）
	// 先给所有prim设置 __bool_original_prim_id
	VexContext.GeoInput.Inputs = VexContext.GeoInput.Outputs;
	VexContext.GeoInput.CopyInputsToOutputs();
	VexContext.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("__bool_original_prim_id"), VCI.SourceElem, VCI.SourceElem);
	});
	VexContext.Commit();
	
	if (!TriangulateGeometry(VexContext))
	{
		InNode.Log += TEXT("Error: Failed to triangulate geometry.\n");
		return false;
	}
	InNode.FetchLog(VexContext);

	// Step 3: 收集三角形数据
	TArray<FVexKit_BoolTriangle> TrianglesA, TrianglesB;
	if (!CollectTriangles(VexContext, TrianglesA, TrianglesB))
	{
		InNode.Log += TEXT("Error: Failed to collect triangles.\n");
		return false;
	}
	
	// 设置原始三角形索引
	for (int64 i = 0; i < TrianglesA.Num(); ++i) TrianglesA[i].OriginalTriIndex = i;
	for (int64 i = 0; i < TrianglesB.Num(); ++i) TrianglesB[i].OriginalTriIndex = i;
	
	if (TrianglesA.Num() == 0 || TrianglesB.Num() == 0)
	{
		InNode.Log += TEXT("Warning: One or both inputs have no triangles.\n");
		return true;
	}

	// Step 3: 构建BVH
	TArray<FVexKit_BVHNode> BVHA, BVHB;
	BuildBVH(TrianglesA, BVHA);
	BuildBVH(TrianglesB, BVHB);

	// Step 4: 检测三角形相交
	TArray<FVexKit_IntersectionSegment> Intersections;
	const double AABBEpsilon = Tolerance * 10.0 + 1e-6;
	
	for (int64 i = 0; i < TrianglesA.Num(); ++i)
	{
		const FVexKit_BoolTriangle& TriA = TrianglesA[i];
		FVector MinA, MaxA;
		TriA.GetAABB(MinA, MaxA);
		
		// 扩展AABB以处理浮点精度问题
		TArray<int64> CandidatesB;
		if (BVHB.Num() > 0)
		{
			QueryBVH(BVHB, MinA - FVector(AABBEpsilon), MaxA + FVector(AABBEpsilon), CandidatesB);
		}
		else
		{
			for (int64 j = 0; j < TrianglesB.Num(); ++j) CandidatesB.Add(j);
		}
		
		for (int64 j : CandidatesB)
		{
			FVexKit_IntersectionSegment Segment;
			if (TriangleTriangleIntersection(TriA, TrianglesB[j], Segment, Tolerance))
			{
				Segment.TriA = i;
				Segment.TriB = j;
				Intersections.Add(Segment);
			}
		}
	}

	// 如果只是检测相交，直接返回
	if (Parameter.bDetectOnlyIntersection)
	{
		InNode.Log += FString::Printf(TEXT("Detection result: %s\n"),
			Intersections.Num() > 0 ? TEXT("INTERSECT") : TEXT("NO INTERSECTION"));
		return true;
	}

	// Step 5: 沿交线切割三角形
	TArray<FVexKit_BoolTriangle> CutTrianglesA = TrianglesA;
	TArray<FVexKit_BoolTriangle> CutTrianglesB = TrianglesB;
	
	if (Intersections.Num() > 0)
	{
		CutTrianglesWithCDT(CutTrianglesA, Intersections, Tolerance);
		
		// 为B创建交换后的交线段
		TArray<FVexKit_IntersectionSegment> IntersectionsForB;
		for (const FVexKit_IntersectionSegment& Seg : Intersections)
		{
			FVexKit_IntersectionSegment SwappedSeg = Seg;
			SwappedSeg.TriA = Seg.TriB;
			SwappedSeg.TriB = Seg.TriA;
			Swap(SwappedSeg.EdgeIndexA[0], SwappedSeg.EdgeIndexB[0]);
			Swap(SwappedSeg.EdgeIndexA[1], SwappedSeg.EdgeIndexB[1]);
			IntersectionsForB.Add(SwappedSeg);
		}
		CutTrianglesWithCDT(CutTrianglesB, IntersectionsForB, Tolerance);
	}

	// Step 6: 分类三角形
	TArray<EVexKit_TriangleClassification> ClassA, ClassB;
	ClassifyTriangles(CutTrianglesA, CutTrianglesB, TrianglesA, TrianglesB, ClassA, ClassB, Tolerance);

	// Step 7: 根据布尔操作提取结果
	TArray<FVexKit_BoolTriangle> ResultTriangles;
	ExtractResult(CutTrianglesA, CutTrianglesB, ClassA, ClassB, Parameter.Operation, ResultTriangles);

	// Step 8: 写入结果几何体（从merge后的geo恢复不受影响的prim）
	WriteResultToGeometry(VexContext, MergedGeoBeforeTriangulate, TrianglesA, TrianglesB, ResultTriangles, Tolerance);
	InNode.GeoInput.Outputs = VexContext.GeoInput.Outputs;
	
	return true;
}

// ============================================================================
// 三角化：把N边形分解成三角形
// ============================================================================
bool UVexKitNodeBoolean::TriangulateGeometry(FVexKit_VexContext& VexContext)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	VexContext.GeoInput.Inputs = VexContext.GeoInput.Outputs;
	VexContext.GeoInput.CopyInputsToOutputs();
	
	VexContext.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIndex = VCI.SourceElem;
		if (GetPrimType(VCI, PrimIndex) != EVexKit_PrimitiveType::POLYGON) return;
		
		TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
		if (PrimPoints.Num() <= 3) return;
		
		int64 MeshId = GetAttrib<int64>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("__bool_mesh_id"), PrimIndex);
		int64 OriginalPrimId = GetAttrib<int64>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("__bool_original_prim_id"), PrimIndex);
		
		// 收集多边形顶点位置
		TArray<FVector> PointsLocal;
		TArray<int64> IndicesLocal;
		for (int32 I = 0; I < PrimPoints.Num(); I++)
		{
			IndicesLocal.Add(I);
			PointsLocal.Add(GetP(VCI, PrimPoints[I]));
		}

		// 耳切法三角化
		TArray<int64> TriangleIndicesLocal;
		FVector PrimNormal;
		if (!VexKit_Geometry::Triangulate(PointsLocal, IndicesLocal, PrimNormal, TriangleIndicesLocal)) return;

		// 转换为全局索引
		TArray<int64> TriangleIndicesGlobal;
		for (int64 LocalIdx : TriangleIndicesLocal)
		{
			TriangleIndicesGlobal.Add(PrimPoints[LocalIdx]);
		}

		// 删除原始多边形，创建三角形
		// PrimIndex 就是原始prim index，传递给新创建的三角形
		if (TriangleIndicesGlobal.Num() >= 3)
		{
			RemovePrim(VCI, PrimIndex, false);
			for (int32 I = 0; I < TriangleIndicesGlobal.Num(); I += 3)
			{
				TArray<int64> TriPoints = { TriangleIndicesGlobal[I], TriangleIndicesGlobal[I+1], TriangleIndicesGlobal[I+2] };
				int64 NewPrimIdx = AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, TriPoints);
				SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("__bool_mesh_id"), NewPrimIdx, MeshId);
				SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("__bool_original_prim_id"), NewPrimIdx, OriginalPrimId);
			}
		}
	});
	VexContext.Commit();
	return true;
}

// ============================================================================
// 收集三角形：从Geo中提取三角形，按mesh_id分组
// ============================================================================
bool UVexKitNodeBoolean::CollectTriangles(
	FVexKit_VexContext& VexContext,
	TArray<FVexKit_BoolTriangle>& OutTrianglesA,
	TArray<FVexKit_BoolTriangle>& OutTrianglesB)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;

	OutTrianglesA.Empty();
	OutTrianglesB.Empty();
	FVexKit_SpinLock TriLockA, TriLockB;

	VexContext.GeoInput.Inputs = VexContext.GeoInput.Outputs;
	VexContext.GeoInput.CopyInputsToOutputs();

	VexContext.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PrimIndex = VCI.SourceElem;
		if (GetPrimType(VCI, PrimIndex) != EVexKit_PrimitiveType::POLYGON) return;
		
		TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimIndex);
		if (PrimPoints.Num() != 3) return;
		
		int64 MeshId = GetAttrib<int64>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("__bool_mesh_id"), PrimIndex);
		int64 OriginalPrimId = GetAttrib<int64>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("__bool_original_prim_id"), PrimIndex);
		
		FVexKit_BoolTriangle Tri;
		Tri.PrimIndex = PrimIndex;
		Tri.OriginalPrimIndex = OriginalPrimId;
		Tri.MeshId = static_cast<int32>(MeshId);
		for (int32 i = 0; i < 3; ++i)
		{
			Tri.PointIndices[i] = PrimPoints[i];
			Tri.Vertices[i] = GetP(VCI, PrimPoints[i]);
		}
		Tri.ComputeNormal();
		
		if (Tri.GetArea() > KINDA_SMALL_NUMBER)
		{
			if (MeshId == 1)
			{
				UE::TScopeLock ScopeLock(TriLockA);
				OutTrianglesA.Add(Tri);
			}
			else
			{
				UE::TScopeLock ScopeLock(TriLockB);
				OutTrianglesB.Add(Tri);
			}
		}
	});
	VexContext.Reset();
	return true;
}

// ============================================================================
// BVH构建与查询
// ============================================================================
void UVexKitNodeBoolean::BuildBVH(const TArray<FVexKit_BoolTriangle>& Triangles, TArray<FVexKit_BVHNode>& OutBVH)
{
	OutBVH.Empty();
	if (Triangles.Num() == 0) return;
	
	TArray<int64> TriangleIndices;
	for (int64 i = 0; i < Triangles.Num(); ++i) TriangleIndices.Add(i);
	BuildBVHRecursive(Triangles, TriangleIndices, 0, TriangleIndices.Num(), OutBVH);
}

int32 UVexKitNodeBoolean::BuildBVHRecursive(
	const TArray<FVexKit_BoolTriangle>& Triangles,
	TArray<int64>& TriangleIndices,
	int32 Start, int32 End,
	TArray<FVexKit_BVHNode>& OutBVH)
{
	int32 NodeIndex = OutBVH.Num();
	OutBVH.AddDefaulted();
	
	// 计算AABB
	FVector BoundsMin(TNumericLimits<double>::Max());
	FVector BoundsMax(TNumericLimits<double>::Lowest());
	
	for (int32 i = Start; i < End; ++i)
	{
		FVector TriMin, TriMax;
		Triangles[TriangleIndices[i]].GetAABB(TriMin, TriMax);
		BoundsMin = BoundsMin.ComponentMin(TriMin);
		BoundsMax = BoundsMax.ComponentMax(TriMax);
	}
	
	int32 Count = End - Start;
	const int32 LeafThreshold = 4;
	
	if (Count <= LeafThreshold)
	{
		// 叶子节点
		OutBVH[NodeIndex].BoundsMin = BoundsMin;
		OutBVH[NodeIndex].BoundsMax = BoundsMax;
		OutBVH[NodeIndex].LeftChild = -1;
		OutBVH[NodeIndex].RightChild = -1;
		for (int32 i = Start; i < End; ++i)
			OutBVH[NodeIndex].TriangleIndices.Add(TriangleIndices[i]);
	}
	else
	{
		// 选择最长轴分割
		FVector Extent = BoundsMax - BoundsMin;
		int32 SplitAxis = (Extent.Y > Extent.X) ? 1 : 0;
		if (Extent.Z > Extent[SplitAxis]) SplitAxis = 2;
		
		int32 Mid = (Start + End) / 2;
		TArrayView<int64> View(TriangleIndices.GetData() + Start, End - Start);
		Algo::Sort(View, [&Triangles, SplitAxis](int64 A, int64 B)
		{
			return Triangles[A].GetCentroid()[SplitAxis] < Triangles[B].GetCentroid()[SplitAxis];
		});
		
		int32 LeftChild = BuildBVHRecursive(Triangles, TriangleIndices, Start, Mid, OutBVH);
		int32 RightChild = BuildBVHRecursive(Triangles, TriangleIndices, Mid, End, OutBVH);
		
		OutBVH[NodeIndex].BoundsMin = BoundsMin;
		OutBVH[NodeIndex].BoundsMax = BoundsMax;
		OutBVH[NodeIndex].LeftChild = LeftChild;
		OutBVH[NodeIndex].RightChild = RightChild;
	}
	
	return NodeIndex;
}

void UVexKitNodeBoolean::QueryBVH(const TArray<FVexKit_BVHNode>& BVH, const FVector& QueryMin, const FVector& QueryMax, TArray<int64>& OutTriangleIndices)
{
	OutTriangleIndices.Empty();
	if (BVH.Num() > 0) QueryBVHRecursive(BVH, 0, QueryMin, QueryMax, OutTriangleIndices);
}

void UVexKitNodeBoolean::QueryBVHRecursive(const TArray<FVexKit_BVHNode>& BVH, int32 NodeIndex, const FVector& QueryMin, const FVector& QueryMax, TArray<int64>& OutTriangleIndices)
{
	if (NodeIndex < 0 || NodeIndex >= BVH.Num()) return;
	
	const FVexKit_BVHNode& Node = BVH[NodeIndex];
	if (!Node.Intersects(QueryMin, QueryMax)) return;
	
	if (Node.IsLeaf())
	{
		OutTriangleIndices.Append(Node.TriangleIndices);
	}
	else
	{
		if (Node.LeftChild >= 0) QueryBVHRecursive(BVH, Node.LeftChild, QueryMin, QueryMax, OutTriangleIndices);
		if (Node.RightChild >= 0) QueryBVHRecursive(BVH, Node.RightChild, QueryMin, QueryMax, OutTriangleIndices);
	}
}

// ============================================================================
// 三角形-三角形相交检测 (Möller方法)
// ============================================================================
bool UVexKitNodeBoolean::TriangleTriangleIntersection(
	const FVexKit_BoolTriangle& TriA,
	const FVexKit_BoolTriangle& TriB,
	FVexKit_IntersectionSegment& OutSegment,
	double Tolerance)
{
	const FVector& A0 = TriA.Vertices[0];
	const FVector& A1 = TriA.Vertices[1];
	const FVector& A2 = TriA.Vertices[2];
	const FVector& B0 = TriB.Vertices[0];
	const FVector& B1 = TriB.Vertices[1];
	const FVector& B2 = TriB.Vertices[2];
	
	// 计算三角形A的平面
	FVector NA = FVector::CrossProduct(A1 - A0, A2 - A0);
	double NALen = NA.Size();
	if (NALen < Tolerance) return false;
	NA /= NALen;
	
	// 计算B顶点到平面A的距离
	double DistB0 = Orient3D(A0, A1, A2, B0) / (6.0 * NALen * 0.5);
	double DistB1 = Orient3D(A0, A1, A2, B1) / (6.0 * NALen * 0.5);
	double DistB2 = Orient3D(A0, A1, A2, B2) / (6.0 * NALen * 0.5);
	
	if (FMath::Abs(DistB0) < Tolerance) DistB0 = 0;
	if (FMath::Abs(DistB1) < Tolerance) DistB1 = 0;
	if (FMath::Abs(DistB2) < Tolerance) DistB2 = 0;
	
	if ((DistB0 > 0 && DistB1 > 0 && DistB2 > 0) || (DistB0 < 0 && DistB1 < 0 && DistB2 < 0))
		return false;
	
	// 计算三角形B的平面
	FVector NB = FVector::CrossProduct(B1 - B0, B2 - B0);
	double NBLen = NB.Size();
	if (NBLen < Tolerance) return false;
	NB /= NBLen;
	
	// 计算A顶点到平面B的距离
	double DistA0 = Orient3D(B0, B1, B2, A0) / (6.0 * NBLen * 0.5);
	double DistA1 = Orient3D(B0, B1, B2, A1) / (6.0 * NBLen * 0.5);
	double DistA2 = Orient3D(B0, B1, B2, A2) / (6.0 * NBLen * 0.5);
	
	if (FMath::Abs(DistA0) < Tolerance) DistA0 = 0;
	if (FMath::Abs(DistA1) < Tolerance) DistA1 = 0;
	if (FMath::Abs(DistA2) < Tolerance) DistA2 = 0;
	
	if ((DistA0 > 0 && DistA1 > 0 && DistA2 > 0) || (DistA0 < 0 && DistA1 < 0 && DistA2 < 0))
		return false;
	
	// 计算交线方向
	FVector D = FVector::CrossProduct(NA, NB);
	double DLen = D.Size();
	
	// 共面情况
	if (DLen < Tolerance)
	{
		if (DistB0 == 0 && DistB1 == 0 && DistB2 == 0)
			return ComputeCoplanarIntersection(TriA, TriB, OutSegment, Tolerance);
		return false;
	}
	D /= DLen;
	
	// 计算交线段
	FVector IntersectA0, IntersectA1, IntersectB0, IntersectB1;
	int32 EdgeIndexA0, EdgeIndexA1, EdgeIndexB0, EdgeIndexB1;
	
	if (!TrianglePlaneIntersection(TriA, B0, NB, IntersectA0, IntersectA1, EdgeIndexA0, EdgeIndexA1, Tolerance) ||
		!TrianglePlaneIntersection(TriB, A0, NA, IntersectB0, IntersectB1, EdgeIndexB0, EdgeIndexB1, Tolerance))
		return false;
	
	// 投影到交线方向
	double tA0 = FVector::DotProduct(IntersectA0, D);
	double tA1 = FVector::DotProduct(IntersectA1, D);
	double tB0 = FVector::DotProduct(IntersectB0, D);
	double tB1 = FVector::DotProduct(IntersectB1, D);
	
	if (tA0 > tA1) { Swap(tA0, tA1); Swap(IntersectA0, IntersectA1); Swap(EdgeIndexA0, EdgeIndexA1); }
	if (tB0 > tB1) { Swap(tB0, tB1); Swap(IntersectB0, IntersectB1); Swap(EdgeIndexB0, EdgeIndexB1); }
	
	double tStart = FMath::Max(tA0, tB0);
	double tEnd = FMath::Min(tA1, tB1);
	
	if (FMath::Abs(tStart - tEnd) < Tolerance)
	{
		OutSegment.Type = EVexKit_IntersectionType::Point;
		OutSegment.Point = (tStart == tA0) ? IntersectA0 : IntersectB0;
		return true;
	}
	
	if (tStart > tEnd + Tolerance) return false;
	
	OutSegment.Type = EVexKit_IntersectionType::Segment;
	OutSegment.Start = (FMath::Abs(tStart - tA0) < Tolerance) ? IntersectA0 : IntersectB0;
	OutSegment.End = (FMath::Abs(tEnd - tA1) < Tolerance) ? IntersectA1 : IntersectB1;
	
	return true;
}

// ============================================================================
// 共面三角形相交 (Sutherland-Hodgman裁剪)
// ============================================================================
bool UVexKitNodeBoolean::ComputeCoplanarIntersection(
	const FVexKit_BoolTriangle& TriA,
	const FVexKit_BoolTriangle& TriB,
	FVexKit_IntersectionSegment& OutResult,
	double Tolerance)
{
	OutResult.Type = EVexKit_IntersectionType::Coplanar;
	
	// 建立2D坐标系
	FVector UAxis = (TriA.Vertices[1] - TriA.Vertices[0]).GetSafeNormal();
	FVector VAxis = FVector::CrossProduct(TriA.Normal, UAxis).GetSafeNormal();
	FVector Origin = TriA.Vertices[0];
	
	// 投影到2D
	TArray<FVector2D> PolyA, PolyB;
	for (int32 i = 0; i < 3; ++i)
	{
		PolyA.Add(ProjectTo2D(TriA.Vertices[i], Origin, UAxis, VAxis));
		PolyB.Add(ProjectTo2D(TriB.Vertices[i], Origin, UAxis, VAxis));
	}
	
	// Sutherland-Hodgman裁剪
	TArray<FVector2D> ClippedPoly = PolyB;
	
	for (int32 i = 0; i < 3 && ClippedPoly.Num() > 0; ++i)
	{
		const FVector2D& EdgeStart = PolyA[i];
		const FVector2D& EdgeEnd = PolyA[(i + 1) % 3];
		
		TArray<FVector2D> InputPoly = ClippedPoly;
		ClippedPoly.Empty();
		
		for (int32 j = 0; j < InputPoly.Num(); ++j)
		{
			const FVector2D& Current = InputPoly[j];
			const FVector2D& Next = InputPoly[(j + 1) % InputPoly.Num()];
			
			double CurrentSide = Orient2D(EdgeStart, EdgeEnd, Current);
			double NextSide = Orient2D(EdgeStart, EdgeEnd, Next);
			
			if (FMath::Abs(CurrentSide) < Tolerance) CurrentSide = 0;
			if (FMath::Abs(NextSide) < Tolerance) NextSide = 0;
			
			if (CurrentSide >= 0)
			{
				ClippedPoly.Add(Current);
				if (NextSide < 0)
				{
					FVector2D Intersection;
					if (LineIntersection2D(EdgeStart, EdgeEnd, Current, Next, Intersection))
						ClippedPoly.Add(Intersection);
				}
			}
			else if (NextSide >= 0)
			{
				FVector2D Intersection;
				if (LineIntersection2D(EdgeStart, EdgeEnd, Current, Next, Intersection))
					ClippedPoly.Add(Intersection);
			}
		}
	}
	
	// 移除重复点
	TArray<FVector2D> UniquePoints;
	for (const FVector2D& P : ClippedPoly)
	{
		bool bDuplicate = false;
		for (const FVector2D& Q : UniquePoints)
		{
			if (FVector2D::DistSquared(P, Q) < Tolerance * Tolerance)
			{
				bDuplicate = true;
				break;
			}
		}
		if (!bDuplicate) UniquePoints.Add(P);
	}
	
	if (UniquePoints.Num() == 0) { OutResult.Type = EVexKit_IntersectionType::None; return false; }
	if (UniquePoints.Num() == 1)
	{
		OutResult.Type = EVexKit_IntersectionType::Point;
		OutResult.Point = UnprojectFrom2D(UniquePoints[0], Origin, UAxis, VAxis);
		return true;
	}
	if (UniquePoints.Num() == 2)
	{
		OutResult.Type = EVexKit_IntersectionType::Segment;
		OutResult.Start = UnprojectFrom2D(UniquePoints[0], Origin, UAxis, VAxis);
		OutResult.End = UnprojectFrom2D(UniquePoints[1], Origin, UAxis, VAxis);
		return true;
	}
	
	OutResult.CoplanarPolygon.Empty();
	for (const FVector2D& P2D : UniquePoints)
		OutResult.CoplanarPolygon.Add(UnprojectFrom2D(P2D, Origin, UAxis, VAxis));
	
	return true;
}

// 三角形与平面相交
bool UVexKitNodeBoolean::TrianglePlaneIntersection(
	const FVexKit_BoolTriangle& Tri,
	const FVector& PlanePoint,
	const FVector& PlaneNormal,
	FVector& OutP0, FVector& OutP1,
	int32& OutEdgeIndex0, int32& OutEdgeIndex1,
	double Tolerance)
{
	const FVector& V0 = Tri.Vertices[0];
	const FVector& V1 = Tri.Vertices[1];
	const FVector& V2 = Tri.Vertices[2];
	
	double D0 = FVector::DotProduct(V0 - PlanePoint, PlaneNormal);
	double D1 = FVector::DotProduct(V1 - PlanePoint, PlaneNormal);
	double D2 = FVector::DotProduct(V2 - PlanePoint, PlaneNormal);
	
	if (FMath::Abs(D0) < Tolerance) D0 = 0;
	if (FMath::Abs(D1) < Tolerance) D1 = 0;
	if (FMath::Abs(D2) < Tolerance) D2 = 0;
	
	TArray<FVector> IntersectionPoints;
	TArray<int32> EdgeIndices;
	
	// 检查三条边
	auto CheckEdge = [&](const FVector& VA, const FVector& VB, double DA, double DB, int32 EdgeIdx)
	{
		if (DA * DB < 0)
		{
			double T = DA / (DA - DB);
			IntersectionPoints.Add(VA + T * (VB - VA));
			EdgeIndices.Add(EdgeIdx);
		}
		else if (FMath::Abs(DA) < Tolerance && IntersectionPoints.Num() < 2)
		{
			bool bAlreadyAdded = false;
			for (const FVector& P : IntersectionPoints)
				if (FVector::DistSquared(P, VA) < Tolerance * Tolerance) { bAlreadyAdded = true; break; }
			if (!bAlreadyAdded)
			{
				IntersectionPoints.Add(VA);
				EdgeIndices.Add(EdgeIdx);
			}
		}
	};
	
	CheckEdge(V0, V1, D0, D1, 0);
	CheckEdge(V1, V2, D1, D2, 1);
	CheckEdge(V2, V0, D2, D0, 2);
	
	if (IntersectionPoints.Num() < 2) return false;
	
	OutP0 = IntersectionPoints[0];
	OutP1 = IntersectionPoints[1];
	OutEdgeIndex0 = EdgeIndices[0];
	OutEdgeIndex1 = EdgeIndices[1];
	return true;
}

// ============================================================================
// 精确几何谓词
// ============================================================================
double UVexKitNodeBoolean::Orient3D(const FVector& A, const FVector& B, const FVector& C, const FVector& D) const
{
	double adx = A.X - D.X, ady = A.Y - D.Y, adz = A.Z - D.Z;
	double bdx = B.X - D.X, bdy = B.Y - D.Y, bdz = B.Z - D.Z;
	double cdx = C.X - D.X, cdy = C.Y - D.Y, cdz = C.Z - D.Z;
	
	return adz * (bdx * cdy - cdx * bdy)
		 + bdz * (cdx * ady - adx * cdy)
		 + cdz * (adx * bdy - bdx * ady);
}

double UVexKitNodeBoolean::Orient2D(const FVector2D& A, const FVector2D& B, const FVector2D& C) const
{
	return (A.X - C.X) * (B.Y - C.Y) - (A.Y - C.Y) * (B.X - C.X);
}

double UVexKitNodeBoolean::InCircle(const FVector2D& A, const FVector2D& B, const FVector2D& C, const FVector2D& D) const
{
	double adx = A.X - D.X, ady = A.Y - D.Y;
	double bdx = B.X - D.X, bdy = B.Y - D.Y;
	double cdx = C.X - D.X, cdy = C.Y - D.Y;
	
	double abdet = adx * bdy - bdx * ady;
	double bcdet = bdx * cdy - cdx * bdy;
	double cadet = cdx * ady - adx * cdy;
	double alift = adx * adx + ady * ady;
	double blift = bdx * bdx + bdy * bdy;
	double clift = cdx * cdx + cdy * cdy;
	
	double Result = alift * bcdet + blift * cadet + clift * abdet;
	
	// 检查三角形方向
	double Orient = (B.X - A.X) * (C.Y - A.Y) - (B.Y - A.Y) * (C.X - A.X);
	if (Orient < 0) Result = -Result;
	
	return Result;
}

// ============================================================================
// CDT: 沿交线切割三角形
// ============================================================================
void UVexKitNodeBoolean::CutTrianglesWithCDT(
	TArray<FVexKit_BoolTriangle>& Triangles,
	const TArray<FVexKit_IntersectionSegment>& Intersections,
	double Tolerance)
{
	// 收集每个三角形的切割信息
	TMap<int64, TArray<FVector>> TriangleCutPoints;
	TMap<int64, TArray<TPair<FVector, FVector>>> TriangleSegments;
	TMap<int64, TArray<FVexKit_ConstraintEdge>> TriangleConstraintEdges;
	
	// 收集交集点
	for (const FVexKit_IntersectionSegment& Seg : Intersections)
	{
		int64 TriIndex = Seg.TriA;
		if (TriIndex < 0 || TriIndex >= Triangles.Num()) continue;
		
		TArray<FVector>& CutPoints = TriangleCutPoints.FindOrAdd(TriIndex);
		
		auto AddUniqueCutPoint = [&CutPoints, Tolerance](const FVector& P)
		{
			for (const FVector& Existing : CutPoints)
				if (FVector::DistSquared(Existing, P) < Tolerance * Tolerance) return;
			CutPoints.Add(P);
		};
		
		switch (Seg.Type)
		{
		case EVexKit_IntersectionType::Point:
			AddUniqueCutPoint(Seg.Point);
			break;
		case EVexKit_IntersectionType::Segment:
			AddUniqueCutPoint(Seg.Start);
			AddUniqueCutPoint(Seg.End);
			TriangleSegments.FindOrAdd(TriIndex).Add(TPair<FVector, FVector>(Seg.Start, Seg.End));
			break;
		case EVexKit_IntersectionType::Coplanar:
			for (const FVector& V : Seg.CoplanarPolygon) AddUniqueCutPoint(V);
			{
				TArray<TPair<FVector, FVector>>& Segments = TriangleSegments.FindOrAdd(TriIndex);
				for (int32 i = 0; i < Seg.CoplanarPolygon.Num(); ++i)
					Segments.Add(TPair<FVector, FVector>(Seg.CoplanarPolygon[i], Seg.CoplanarPolygon[(i + 1) % Seg.CoplanarPolygon.Num()]));
			}
			break;
		default: break;
		}
	}
	
	// 处理segment相交，构建约束边
	for (auto& Pair : TriangleSegments)
	{
		int64 TriIndex = Pair.Key;
		TArray<TPair<FVector, FVector>>& Segments = Pair.Value;
		TArray<FVector>& CutPoints = TriangleCutPoints.FindOrAdd(TriIndex);
		const FVexKit_BoolTriangle& Tri = Triangles[TriIndex];
		
		FVector UAxis = (Tri.Vertices[1] - Tri.Vertices[0]).GetSafeNormal();
		FVector VAxis = FVector::CrossProduct(Tri.Normal, UAxis).GetSafeNormal();
		FVector Origin = Tri.Vertices[0];
		
		auto AddUniquePoint = [&CutPoints, Tolerance](const FVector& P) -> int32
		{
			for (int32 i = 0; i < CutPoints.Num(); ++i)
				if (FVector::DistSquared(CutPoints[i], P) < Tolerance * Tolerance) return i;
			CutPoints.Add(P);
			return CutPoints.Num() - 1;
		};
		
		TArray<TPair<int32, int32>> SegmentPointIndices;
		for (const auto& Seg : Segments)
			SegmentPointIndices.Add(TPair<int32, int32>(AddUniquePoint(Seg.Key), AddUniquePoint(Seg.Value)));
		
		// 检测segment相交
		TArray<TArray<int32>> SegmentSplitPoints;
		SegmentSplitPoints.SetNum(Segments.Num());
		
		for (int32 i = 0; i < Segments.Num(); ++i)
		{
			for (int32 j = i + 1; j < Segments.Num(); ++j)
			{
				FVector2D A0_2D = ProjectTo2D(Segments[i].Key, Origin, UAxis, VAxis);
				FVector2D A1_2D = ProjectTo2D(Segments[i].Value, Origin, UAxis, VAxis);
				FVector2D B0_2D = ProjectTo2D(Segments[j].Key, Origin, UAxis, VAxis);
				FVector2D B1_2D = ProjectTo2D(Segments[j].Value, Origin, UAxis, VAxis);
				
				FVector2D Intersection2D;
				if (SegmentIntersection2D(A0_2D, A1_2D, B0_2D, B1_2D, Intersection2D))
				{
					FVector Intersection3D = UnprojectFrom2D(Intersection2D, Origin, UAxis, VAxis);
					int32 IntersectionIdx = AddUniquePoint(Intersection3D);
					SegmentSplitPoints[i].Add(IntersectionIdx);
					SegmentSplitPoints[j].Add(IntersectionIdx);
				}
			}
		}
		
		// 构建约束边
		TArray<FVexKit_ConstraintEdge>& Constraints = TriangleConstraintEdges.FindOrAdd(TriIndex);
		
		for (int32 i = 0; i < Segments.Num(); ++i)
		{
			int32 StartIdx = SegmentPointIndices[i].Key;
			int32 EndIdx = SegmentPointIndices[i].Value;
			if (StartIdx == EndIdx) continue;
			
			if (SegmentSplitPoints[i].Num() == 0)
			{
				Constraints.Add(FVexKit_ConstraintEdge(StartIdx, EndIdx));
			}
			else
			{
				const FVector& P0 = CutPoints[StartIdx];
				const FVector& P1 = CutPoints[EndIdx];
				FVector Dir = P1 - P0;
				double DirLenSq = Dir.SizeSquared();
				
				TArray<TPair<double, int32>> SortedSplitPoints;
				for (int32 SplitIdx : SegmentSplitPoints[i])
				{
					double T = (DirLenSq > KINDA_SMALL_NUMBER) ? FVector::DotProduct(CutPoints[SplitIdx] - P0, Dir) / DirLenSq : 0.0;
					SortedSplitPoints.Add(TPair<double, int32>(T, SplitIdx));
				}
				SortedSplitPoints.Sort([](const TPair<double, int32>& A, const TPair<double, int32>& B) { return A.Key < B.Key; });
				
				int32 PrevIdx = StartIdx;
				for (const auto& SplitPair : SortedSplitPoints)
				{
					if (PrevIdx != SplitPair.Value)
						Constraints.Add(FVexKit_ConstraintEdge(PrevIdx, SplitPair.Value));
					PrevIdx = SplitPair.Value;
				}
				if (PrevIdx != EndIdx)
					Constraints.Add(FVexKit_ConstraintEdge(PrevIdx, EndIdx));
			}
		}
	}
	
	// 执行CDT
	TArray<int64> TrianglesToRemove;
	TArray<FVexKit_BoolTriangle> NewTriangles;
	
	for (auto& Pair : TriangleCutPoints)
	{
		int64 TriIndex = Pair.Key;
		const TArray<FVector>& CutPoints = Pair.Value;
		if (CutPoints.Num() < 2) continue;
		
		const FVexKit_BoolTriangle& OrigTri = Triangles[TriIndex];
		TArray<FVexKit_ConstraintEdge> ConstraintEdges;
		if (TriangleConstraintEdges.Contains(TriIndex))
			ConstraintEdges = TriangleConstraintEdges[TriIndex];
		
		TArray<FVexKit_BoolTriangle> SubTriangles;
		ConstrainedDelaunayTriangulation(OrigTri, CutPoints, ConstraintEdges, SubTriangles, Tolerance);
		
		if (SubTriangles.Num() > 1)
		{
			TrianglesToRemove.Add(TriIndex);
			NewTriangles.Append(SubTriangles);
		}
	}
	
	// 更新三角形列表
	TArray<FVexKit_BoolTriangle> FinalTriangles;
	for (int64 i = 0; i < Triangles.Num(); ++i)
		if (!TrianglesToRemove.Contains(i))
			FinalTriangles.Add(Triangles[i]);
	FinalTriangles.Append(NewTriangles);
	Triangles = MoveTemp(FinalTriangles);
}

// ============================================================================
// 约束Delaunay三角化
// ============================================================================
void UVexKitNodeBoolean::ConstrainedDelaunayTriangulation(
	const FVexKit_BoolTriangle& Triangle,
	const TArray<FVector>& ConstraintPoints,
	const TArray<FVexKit_ConstraintEdge>& ConstraintEdges,
	TArray<FVexKit_BoolTriangle>& OutTriangles,
	double Tolerance)
{
	OutTriangles.Empty();
	
	// 建立局部坐标系
	FVector UAxis = (Triangle.Vertices[1] - Triangle.Vertices[0]).GetSafeNormal();
	FVector VAxis = FVector::CrossProduct(Triangle.Normal, UAxis).GetSafeNormal();
	FVector Origin = Triangle.Vertices[0];
	
	// 收集所有点
	TArray<FVector> AllPoints3D;
	AllPoints3D.Add(Triangle.Vertices[0]);
	AllPoints3D.Add(Triangle.Vertices[1]);
	AllPoints3D.Add(Triangle.Vertices[2]);
	
	TArray<int32> ConstraintPointMapping;
	ConstraintPointMapping.SetNum(ConstraintPoints.Num());
	
	for (int32 i = 0; i < ConstraintPoints.Num(); ++i)
	{
		const FVector& P = ConstraintPoints[i];
		int32 ExistingIdx = -1;
		for (int32 j = 0; j < AllPoints3D.Num(); ++j)
		{
			if (FVector::DistSquared(P, AllPoints3D[j]) < Tolerance * Tolerance)
			{
				ExistingIdx = j;
				break;
			}
		}
		
		if (ExistingIdx >= 0)
			ConstraintPointMapping[i] = ExistingIdx;
		else
		{
			ConstraintPointMapping[i] = AllPoints3D.Num();
			AllPoints3D.Add(P);
		}
	}
	
	if (AllPoints3D.Num() <= 3)
	{
		OutTriangles.Add(Triangle);
		return;
	}
	
	// 投影到2D
	TArray<FVector2D> Points2D;
	for (const FVector& P : AllPoints3D)
		Points2D.Add(ProjectTo2D(P, Origin, UAxis, VAxis));
	
	// Delaunay三角化
	TArray<TArray<int32>> TriIndices;
	BowyerWatsonTriangulation(Points2D, TriIndices);
	
	// 更新约束边索引
	TArray<FVexKit_ConstraintEdge> UpdatedConstraints;
	for (const FVexKit_ConstraintEdge& Edge : ConstraintEdges)
	{
		if (Edge.P0 >= 0 && Edge.P0 < ConstraintPointMapping.Num() &&
			Edge.P1 >= 0 && Edge.P1 < ConstraintPointMapping.Num())
		{
			int32 P0 = ConstraintPointMapping[Edge.P0];
			int32 P1 = ConstraintPointMapping[Edge.P1];
			if (P0 != P1)
				UpdatedConstraints.Add(FVexKit_ConstraintEdge(P0, P1));
		}
	}
	
	// 插入约束边
	for (const FVexKit_ConstraintEdge& Edge : UpdatedConstraints)
	{
		if (!EdgeExistsInTriangulation(TriIndices, Edge.P0, Edge.P1))
			InsertConstraintEdge(TriIndices, Points2D, Edge.P0, Edge.P1);
	}
	
	// 转换回3D
	for (const TArray<int32>& Tri : TriIndices)
	{
		if (Tri.Num() != 3 || !IsValidTriangle(Tri, Points2D)) continue;
		
		FVexKit_BoolTriangle NewTri;
		NewTri.PrimIndex = Triangle.PrimIndex;
		NewTri.MeshId = Triangle.MeshId;
		NewTri.OriginalTriIndex = Triangle.OriginalTriIndex;
		
		for (int32 i = 0; i < 3; ++i)
		{
			NewTri.Vertices[i] = AllPoints3D[Tri[i]];
			NewTri.PointIndices[i] = -1;
		}
		NewTri.ComputeNormal();
		
		if (FVector::DotProduct(NewTri.Normal, Triangle.Normal) < 0)
		{
			Swap(NewTri.Vertices[1], NewTri.Vertices[2]);
			NewTri.ComputeNormal();
		}
		
		if (NewTri.GetArea() > Tolerance * Tolerance)
			OutTriangles.Add(NewTri);
	}
	
	if (OutTriangles.Num() == 0)
		OutTriangles.Add(Triangle);
}

// ============================================================================
// Bowyer-Watson算法
// ============================================================================
void UVexKitNodeBoolean::BowyerWatsonTriangulation(const TArray<FVector2D>& Points, TArray<TArray<int32>>& OutTriangles)
{
	OutTriangles.Empty();
	if (Points.Num() < 3) return;
	
	// 计算包围盒
	FVector2D MinPt = Points[0], MaxPt = Points[0];
	for (const FVector2D& P : Points)
	{
		MinPt.X = FMath::Min(MinPt.X, P.X);
		MinPt.Y = FMath::Min(MinPt.Y, P.Y);
		MaxPt.X = FMath::Max(MaxPt.X, P.X);
		MaxPt.Y = FMath::Max(MaxPt.Y, P.Y);
	}
	
	double DMax = FMath::Max(MaxPt.X - MinPt.X, MaxPt.Y - MinPt.Y) * 2.0;
	
	// 超级三角形
	TArray<FVector2D> AllPoints = Points;
	int32 SuperTriStart = AllPoints.Num();
	AllPoints.Add(FVector2D(MinPt.X - DMax, MinPt.Y - DMax));
	AllPoints.Add(FVector2D(MinPt.X + DMax * 3, MinPt.Y - DMax));
	AllPoints.Add(FVector2D(MinPt.X - DMax, MinPt.Y + DMax * 3));
	
	TArray<TArray<int32>> Triangles;
	Triangles.Add({SuperTriStart, SuperTriStart + 1, SuperTriStart + 2});
	
	// 逐点插入
	for (int32 PointIdx = 0; PointIdx < Points.Num(); ++PointIdx)
	{
		const FVector2D& P = Points[PointIdx];
		
		TArray<int32> BadTriangles;
		for (int32 TriIdx = 0; TriIdx < Triangles.Num(); ++TriIdx)
		{
			const TArray<int32>& Tri = Triangles[TriIdx];
			if (Tri.Num() != 3) continue;
			if (InCircle(AllPoints[Tri[0]], AllPoints[Tri[1]], AllPoints[Tri[2]], P) > 0)
				BadTriangles.Add(TriIdx);
		}
		
		// 收集多边形边界
		TMap<FVexKit_ConstraintEdge, int32> EdgeCount;
		for (int32 TriIdx : BadTriangles)
		{
			const TArray<int32>& Tri = Triangles[TriIdx];
			for (int32 i = 0; i < 3; ++i)
				EdgeCount.FindOrAdd(FVexKit_ConstraintEdge(Tri[i], Tri[(i + 1) % 3]))++;
		}
		
		TArray<FVexKit_ConstraintEdge> PolygonEdges;
		for (auto& Pair : EdgeCount)
			if (Pair.Value == 1) PolygonEdges.Add(Pair.Key);
		
		// 删除坏三角形
		for (int32 i = BadTriangles.Num() - 1; i >= 0; --i)
			Triangles.RemoveAt(BadTriangles[i]);
		
		// 创建新三角形
		for (const FVexKit_ConstraintEdge& Edge : PolygonEdges)
			Triangles.Add({Edge.P0, Edge.P1, PointIdx});
	}
	
	// 移除超级三角形
	for (int32 i = Triangles.Num() - 1; i >= 0; --i)
	{
		bool bContainsSuperVertex = false;
		for (int32 Idx : Triangles[i])
			if (Idx >= SuperTriStart) { bContainsSuperVertex = true; break; }
		if (bContainsSuperVertex) Triangles.RemoveAt(i);
	}
	
	OutTriangles = MoveTemp(Triangles);
}

bool UVexKitNodeBoolean::EdgeExistsInTriangulation(const TArray<TArray<int32>>& Triangles, int32 P0, int32 P1) const
{
	for (const TArray<int32>& Tri : Triangles)
	{
		if (Tri.Num() != 3) continue;
		for (int32 i = 0; i < 3; ++i)
		{
			int32 A = Tri[i], B = Tri[(i + 1) % 3];
			if ((A == P0 && B == P1) || (A == P1 && B == P0)) return true;
		}
	}
	return false;
}

void UVexKitNodeBoolean::InsertConstraintEdge(TArray<TArray<int32>>& Triangles, const TArray<FVector2D>& Points, int32 P0, int32 P1)
{
	FlipEdgeToSatisfyConstraint(Triangles, Points, P0, P1);
}

// Sloan算法：插入约束边
void UVexKitNodeBoolean::FlipEdgeToSatisfyConstraint(TArray<TArray<int32>>& Triangles, const TArray<FVector2D>& Points, int32 P0, int32 P1)
{
	if (EdgeExistsInTriangulation(Triangles, P0, P1)) return;
	
	auto MakeEdge = [](int32 A, int32 B) -> TPair<int32, int32>
	{
		return A < B ? TPair<int32, int32>(A, B) : TPair<int32, int32>(B, A);
	};
	
	auto EdgeIntersectsConstraint = [&](int32 A, int32 B) -> bool
	{
		if (A == P0 || A == P1 || B == P0 || B == P1) return false;
		FVector2D Dummy;
		return SegmentIntersection2D(Points[P0], Points[P1], Points[A], Points[B], Dummy);
	};
	
	// 收集相交边
	TSet<TPair<int32, int32>> ProcessedEdges;
	TArray<TPair<int32, int32>> EdgeQueue;
	
	for (const TArray<int32>& Tri : Triangles)
	{
		if (Tri.Num() != 3) continue;
		for (int32 i = 0; i < 3; ++i)
		{
			auto Edge = MakeEdge(Tri[i], Tri[(i + 1) % 3]);
			if (!ProcessedEdges.Contains(Edge))
			{
				ProcessedEdges.Add(Edge);
				if (EdgeIntersectsConstraint(Edge.Key, Edge.Value))
					EdgeQueue.Add(Edge);
			}
		}
	}
	
	// 翻转相交边
	const int32 MaxIterations = EdgeQueue.Num() * 10 + 100;
	int32 Iterations = 0;
	
	while (EdgeQueue.Num() > 0 && Iterations < MaxIterations)
	{
		Iterations++;
		TPair<int32, int32> CurrentEdge = EdgeQueue.Pop();
		int32 A = CurrentEdge.Key, B = CurrentEdge.Value;
		
		if (!EdgeIntersectsConstraint(A, B)) continue;
		
		// 找共享边的两个三角形
		int32 TriIdx1 = -1, TriIdx2 = -1, C = -1, D = -1;
		
		for (int32 i = 0; i < Triangles.Num(); ++i)
		{
			const TArray<int32>& Tri = Triangles[i];
			if (Tri.Num() != 3) continue;
			
			bool bHasA = false, bHasB = false;
			int32 Third = -1;
			for (int32 Idx : Tri)
			{
				if (Idx == A) bHasA = true;
				else if (Idx == B) bHasB = true;
				else Third = Idx;
			}
			
			if (bHasA && bHasB)
			{
				if (TriIdx1 < 0) { TriIdx1 = i; C = Third; }
				else { TriIdx2 = i; D = Third; break; }
			}
		}
		
		if (TriIdx1 < 0 || TriIdx2 < 0 || C < 0 || D < 0) continue;
		
		// 检查凸性
		double OC = Orient2D(Points[A], Points[B], Points[C]);
		double OD = Orient2D(Points[A], Points[B], Points[D]);
		if (OC * OD >= 0) continue;
		
		// 翻转
		TArray<int32> NewTri1 = {A, C, D};
		TArray<int32> NewTri2 = {B, D, C};
		
		if (Orient2D(Points[NewTri1[0]], Points[NewTri1[1]], Points[NewTri1[2]]) < 0)
			Swap(NewTri1[1], NewTri1[2]);
		if (Orient2D(Points[NewTri2[0]], Points[NewTri2[1]], Points[NewTri2[2]]) < 0)
			Swap(NewTri2[1], NewTri2[2]);
		
		Triangles[TriIdx1] = NewTri1;
		Triangles[TriIdx2] = NewTri2;
		
		if (EdgeIntersectsConstraint(C, D))
			EdgeQueue.Add(MakeEdge(C, D));
	}
}

// ============================================================================
// 辅助函数
// ============================================================================
FVector2D UVexKitNodeBoolean::ProjectTo2D(const FVector& Point, const FVector& Origin, const FVector& UAxis, const FVector& VAxis) const
{
	FVector Local = Point - Origin;
	return FVector2D(FVector::DotProduct(Local, UAxis), FVector::DotProduct(Local, VAxis));
}

FVector UVexKitNodeBoolean::UnprojectFrom2D(const FVector2D& Point2D, const FVector& Origin, const FVector& UAxis, const FVector& VAxis) const
{
	return Origin + Point2D.X * UAxis + Point2D.Y * VAxis;
}

bool UVexKitNodeBoolean::SegmentIntersection2D(const FVector2D& A0, const FVector2D& A1, const FVector2D& B0, const FVector2D& B1, FVector2D& OutIntersection) const
{
	FVector2D DA = A1 - A0, DB = B1 - B0, DC = B0 - A0;
	double Cross = DA.X * DB.Y - DA.Y * DB.X;
	if (FMath::Abs(Cross) < KINDA_SMALL_NUMBER) return false;
	
	double T = (DC.X * DB.Y - DC.Y * DB.X) / Cross;
	double U = (DC.X * DA.Y - DC.Y * DA.X) / Cross;
	
	if (T > KINDA_SMALL_NUMBER && T < 1.0 - KINDA_SMALL_NUMBER &&
		U > KINDA_SMALL_NUMBER && U < 1.0 - KINDA_SMALL_NUMBER)
	{
		OutIntersection = A0 + T * DA;
		return true;
	}
	return false;
}

bool UVexKitNodeBoolean::LineIntersection2D(const FVector2D& A0, const FVector2D& A1, const FVector2D& B0, const FVector2D& B1, FVector2D& OutIntersection) const
{
	FVector2D DA = A1 - A0, DB = B1 - B0;
	double Cross = DA.X * DB.Y - DA.Y * DB.X;
	if (FMath::Abs(Cross) < KINDA_SMALL_NUMBER) return false;
	
	FVector2D DC = B0 - A0;
	double T = (DC.X * DB.Y - DC.Y * DB.X) / Cross;
	OutIntersection = A0 + T * DA;
	return true;
}

bool UVexKitNodeBoolean::IsValidTriangle(const TArray<int32>& Tri, const TArray<FVector2D>& Points) const
{
	if (Tri.Num() != 3) return false;
	if (Tri[0] == Tri[1] || Tri[1] == Tri[2] || Tri[2] == Tri[0]) return false;
	double Area = FMath::Abs(Orient2D(Points[Tri[0]], Points[Tri[1]], Points[Tri[2]])) * 0.5;
	return Area > KINDA_SMALL_NUMBER;
}

// ============================================================================
// Winding Number计算
// ============================================================================
double UVexKitNodeBoolean::ComputeWindingNumber(const FVector& Point, const TArray<FVexKit_BoolTriangle>& Triangles, int32 MeshId)
{
	double WindingNumber = 0.0;
	for (const FVexKit_BoolTriangle& Tri : Triangles)
		if (Tri.MeshId == MeshId)
			WindingNumber += TriangleSolidAngle(Point, Tri);
	return WindingNumber / (4.0 * PI);
}

double UVexKitNodeBoolean::TriangleSolidAngle(const FVector& Point, const FVexKit_BoolTriangle& Triangle)
{
	FVector A = Triangle.Vertices[0] - Point;
	FVector B = Triangle.Vertices[1] - Point;
	FVector C = Triangle.Vertices[2] - Point;
	
	double LenA = A.Size(), LenB = B.Size(), LenC = C.Size();
	if (LenA < KINDA_SMALL_NUMBER || LenB < KINDA_SMALL_NUMBER || LenC < KINDA_SMALL_NUMBER)
		return 0.0;
	
	double Numerator = FVector::DotProduct(A, FVector::CrossProduct(B, C));
	double Denominator = LenA * LenB * LenC 
		+ LenC * FVector::DotProduct(A, B)
		+ LenA * FVector::DotProduct(B, C)
		+ LenB * FVector::DotProduct(C, A);
	
	if (FMath::Abs(Denominator) < KINDA_SMALL_NUMBER)
		return FMath::Abs(Numerator) < KINDA_SMALL_NUMBER ? 0.0 : (Numerator > 0 ? PI : -PI);
	
	return 2.0 * FMath::Atan2(Numerator, Denominator);
}

// ============================================================================
// 三角形分类
// ============================================================================
void UVexKitNodeBoolean::ClassifyTriangles(
	TArray<FVexKit_BoolTriangle>& TrianglesA,
	TArray<FVexKit_BoolTriangle>& TrianglesB,
	const TArray<FVexKit_BoolTriangle>& OriginalTrianglesA,
	const TArray<FVexKit_BoolTriangle>& OriginalTrianglesB,
	TArray<EVexKit_TriangleClassification>& OutClassA,
	TArray<EVexKit_TriangleClassification>& OutClassB,
	double Tolerance)
{
	OutClassA.SetNum(TrianglesA.Num());
	OutClassB.SetNum(TrianglesB.Num());
	
	// 分类A中的三角形（相对于B）
	for (int32 i = 0; i < TrianglesA.Num(); ++i)
	{
		const FVexKit_BoolTriangle& Tri = TrianglesA[i];
		FVector Centroid = Tri.GetCentroid();
		
		double Offset = FMath::Max(Tolerance * 1000.0, Tri.GetArea() * 0.001);
		FVector TestPointPos = Centroid + Tri.Normal * Offset;
		FVector TestPointNeg = Centroid - Tri.Normal * Offset;
		
		double WNPos = ComputeWindingNumber(TestPointPos, OriginalTrianglesB, 0);
		double WNNeg = ComputeWindingNumber(TestPointNeg, OriginalTrianglesB, 0);
		
		double AbsWNPos = FMath::Abs(WNPos);
		double AbsWNNeg = FMath::Abs(WNNeg);
		
		if (FMath::Abs(AbsWNPos - AbsWNNeg) > 0.5)
			OutClassA[i] = EVexKit_TriangleClassification::Boundary;
		else if (AbsWNPos > 0.5)
			OutClassA[i] = EVexKit_TriangleClassification::Inside;
		else
			OutClassA[i] = EVexKit_TriangleClassification::Outside;
	}
	
	// 分类B中的三角形（相对于A）
	for (int32 i = 0; i < TrianglesB.Num(); ++i)
	{
		const FVexKit_BoolTriangle& Tri = TrianglesB[i];
		FVector Centroid = Tri.GetCentroid();
		
		double Offset = FMath::Max(Tolerance * 1000.0, Tri.GetArea() * 0.001);
		FVector TestPointPos = Centroid + Tri.Normal * Offset;
		FVector TestPointNeg = Centroid - Tri.Normal * Offset;
		
		double WNPos = ComputeWindingNumber(TestPointPos, OriginalTrianglesA, 1);
		double WNNeg = ComputeWindingNumber(TestPointNeg, OriginalTrianglesA, 1);
		
		double AbsWNPos = FMath::Abs(WNPos);
		double AbsWNNeg = FMath::Abs(WNNeg);
		
		if (FMath::Abs(AbsWNPos - AbsWNNeg) > 0.5)
			OutClassB[i] = EVexKit_TriangleClassification::Boundary;
		else if (AbsWNPos > 0.5)
			OutClassB[i] = EVexKit_TriangleClassification::Inside;
		else
			OutClassB[i] = EVexKit_TriangleClassification::Outside;
	}
}

// ============================================================================
// 提取布尔结果
// ============================================================================
void UVexKitNodeBoolean::ExtractResult(
	const TArray<FVexKit_BoolTriangle>& TrianglesA,
	const TArray<FVexKit_BoolTriangle>& TrianglesB,
	const TArray<EVexKit_TriangleClassification>& ClassA,
	const TArray<EVexKit_TriangleClassification>& ClassB,
	EVexKit_BooleanOperation Operation,
	TArray<FVexKit_BoolTriangle>& OutTriangles)
{
	OutTriangles.Empty();
	
	switch (Operation)
	{
	case EVexKit_BooleanOperation::Union:
		// A ∪ B: A在B外部的 + B在A外部的
		for (int32 i = 0; i < TrianglesA.Num(); ++i)
			if (ClassA[i] == EVexKit_TriangleClassification::Outside || ClassA[i] == EVexKit_TriangleClassification::Boundary)
				OutTriangles.Add(TrianglesA[i]);
		for (int32 i = 0; i < TrianglesB.Num(); ++i)
			if (ClassB[i] == EVexKit_TriangleClassification::Outside)
				OutTriangles.Add(TrianglesB[i]);
		break;
		
	case EVexKit_BooleanOperation::Intersect:
		// A ∩ B: A在B内部的 + B在A内部的
		for (int32 i = 0; i < TrianglesA.Num(); ++i)
			if (ClassA[i] == EVexKit_TriangleClassification::Inside || ClassA[i] == EVexKit_TriangleClassification::Boundary)
				OutTriangles.Add(TrianglesA[i]);
		for (int32 i = 0; i < TrianglesB.Num(); ++i)
			if (ClassB[i] == EVexKit_TriangleClassification::Inside)
				OutTriangles.Add(TrianglesB[i]);
		break;
		
	case EVexKit_BooleanOperation::Subtract:
		// A - B: A在B外部的 + B在A内部的（法线翻转）
		for (int32 i = 0; i < TrianglesA.Num(); ++i)
			if (ClassA[i] == EVexKit_TriangleClassification::Outside || ClassA[i] == EVexKit_TriangleClassification::Boundary)
				OutTriangles.Add(TrianglesA[i]);
		for (int32 i = 0; i < TrianglesB.Num(); ++i)
		{
			if (ClassB[i] == EVexKit_TriangleClassification::Inside)
			{
				FVexKit_BoolTriangle FlippedTri = TrianglesB[i];
				Swap(FlippedTri.Vertices[1], FlippedTri.Vertices[2]);
				FlippedTri.Normal = -FlippedTri.Normal;
				OutTriangles.Add(FlippedTri);
			}
		}
		break;
		
	case EVexKit_BooleanOperation::Shatter:
		// 保留所有
		OutTriangles.Append(TrianglesA);
		OutTriangles.Append(TrianglesB);
		break;
	}
}

// ============================================================================
// 写入结果几何体（复用原有geo以保留属性）
// ============================================================================
void UVexKitNodeBoolean::WriteResultToGeometry(
	FVexKit_VexContext& VexContext,
	const FVexKit_Geo& OriginalGeo,
	const TArray<FVexKit_BoolTriangle>& OriginalTrianglesA,
	const TArray<FVexKit_BoolTriangle>& OriginalTrianglesB,
	const TArray<FVexKit_BoolTriangle>& ResultTriangles,
	double Tolerance)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	// Step 1: 统计每个原始prim（三角化前）包含多少个三角形
	TMap<int64, int32> OrigPrimTriangleCount;  // OriginalPrimIndex -> 原始三角形数量
	
	auto CountTrianglesForPrim = [&](const TArray<FVexKit_BoolTriangle>& Triangles)
	{
		for (const FVexKit_BoolTriangle& Tri : Triangles)
		{
			if (Tri.OriginalPrimIndex >= 0)
				OrigPrimTriangleCount.FindOrAdd(Tri.OriginalPrimIndex)++;
		}
	};
	CountTrianglesForPrim(OriginalTrianglesA);
	CountTrianglesForPrim(OriginalTrianglesB);
	
	// Step 2: 统计结果中每个原始prim有多少个未被切割的三角形
	TMap<int64, int32> OrigPrimUncutTrianglesInResult;
	
	for (const FVexKit_BoolTriangle& Tri : ResultTriangles)
	{
		if (Tri.OriginalTriIndex >= 0 && Tri.OriginalPrimIndex >= 0)
		{
			const FVexKit_BoolTriangle* OrigTri = nullptr;
			if (Tri.MeshId == 1 && Tri.OriginalTriIndex < OriginalTrianglesA.Num())
				OrigTri = &OriginalTrianglesA[Tri.OriginalTriIndex];
			else if (Tri.MeshId == 0 && Tri.OriginalTriIndex < OriginalTrianglesB.Num())
				OrigTri = &OriginalTrianglesB[Tri.OriginalTriIndex];
			
			if (OrigTri && OrigTri->OriginalPrimIndex == Tri.OriginalPrimIndex)
			{
				bool bVerticesMatch = true;
				for (int32 i = 0; i < 3 && bVerticesMatch; ++i)
				{
					if (!Tri.Vertices[i].Equals(OrigTri->Vertices[i], Tolerance * 10.0))
						bVerticesMatch = false;
				}
				
				if (bVerticesMatch)
				{
					OrigPrimUncutTrianglesInResult.FindOrAdd(Tri.OriginalPrimIndex)++;
					continue;
				}
			}
		}
	}
	
	// Step 3: 确定哪些原始prim可以完整保留
	TSet<int64> OrigPrimsToKeep;
	for (const auto& Pair : OrigPrimTriangleCount)
	{
		int64 OrigPrimIdx = Pair.Key;
		int32 OriginalCount = Pair.Value;
		int32* UncutCount = OrigPrimUncutTrianglesInResult.Find(OrigPrimIdx);
		
		if (UncutCount && *UncutCount == OriginalCount)
			OrigPrimsToKeep.Add(OrigPrimIdx);
	}
	
	// Step 4: 收集需要创建的三角形
	TArray<const FVexKit_BoolTriangle*> TrianglesToCreate;
	for (const FVexKit_BoolTriangle& Tri : ResultTriangles)
	{
		if (Tri.OriginalPrimIndex < 0 || !OrigPrimsToKeep.Contains(Tri.OriginalPrimIndex))
			TrianglesToCreate.Add(&Tri);
	}
	
	// Step 5: 从原始geo开始构建结果
	// 使用原始geo作为基础，这样可以保留原始prim的所有属性
	VexContext.GeoInput.Outputs[0] = OriginalGeo;
	VexContext.GeoInput.Inputs = VexContext.GeoInput.Outputs;
	VexContext.GeoInput.CopyInputsToOutputs();
	
	// 建立原始点位置到索引的映射
	double InvTolerance = 1.0 / Tolerance;
	TMap<FVexKit_PointKey, int64> ExistingPointMap;
	FVexKit_SpinLock PointMapLock;
	
	VexContext.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		int64 PointIndex = VCI.SourceElem;
		FVector Pos = GetP(VCI, PointIndex);
		FVexKit_PointKey Key(Pos, InvTolerance);
		
		UE::TScopeLock ScopeLock(PointMapLock);
		if (!ExistingPointMap.Contains(Key))
			ExistingPointMap.Add(Key, PointIndex);
	});
	VexContext.Reset();
	
	// 删除不需要保留的原始prim，创建新的三角形
	VexContext.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		// 删除不在OrigPrimsToKeep中的原始prim
		for (const auto& Pair : OrigPrimTriangleCount)
		{
			int64 OrigPrimIdx = Pair.Key;
			if (!OrigPrimsToKeep.Contains(OrigPrimIdx))
				RemovePrim(VCI, OrigPrimIdx, true);
		}
		
		// 创建新的三角形
		TMap<FVexKit_PointKey, int64> NewPointMap = ExistingPointMap;
		
		for (const FVexKit_BoolTriangle* Tri : TrianglesToCreate)
		{
			TArray<int64> TriPoints;
			
			for (int32 i = 0; i < 3; ++i)
			{
				const FVector& Pos = Tri->Vertices[i];
				FVexKit_PointKey Key(Pos, InvTolerance);
				
				int64* ExistingPt = NewPointMap.Find(Key);
				if (ExistingPt)
				{
					TriPoints.Add(*ExistingPt);
				}
				else
				{
					int64 NewPt = AddPoint(VCI, Pos);
					NewPointMap.Add(Key, NewPt);
					TriPoints.Add(NewPt);
				}
			}
			
			if (TriPoints[0] != TriPoints[1] && TriPoints[1] != TriPoints[2] && TriPoints[2] != TriPoints[0])
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, TriPoints);
		}
	});
	VexContext.Commit();
	
	// 清理内部属性
	VexContext.GeoInput.Inputs = VexContext.GeoInput.Outputs;
	VexContext.GeoInput.CopyInputsToOutputs();
	
	VexContext.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		RemoveAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("__bool_mesh_id"));
		RemoveAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("__bool_original_prim_id"));
	});
	VexContext.Commit();
}
