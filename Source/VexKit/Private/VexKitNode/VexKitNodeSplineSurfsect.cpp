#include "VexKitNode/VexKitNodeSplineSurfsect.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeSplineSurfsect::TriangleTriangleIntersection(const FVector& A0, const FVector& A1, const FVector& A2, const FVector& B0, const FVector& B1, const FVector& B2, TArray<FVector>& OutPoints)
{
	// 简化的三角形-三角形相交检测
	auto LineTriangleIntersect = [](const FVector& P0, const FVector& P1, const FVector& V0, const FVector& V1, const FVector& V2, FVector& OutHit) -> bool
	{
		FVector Edge1 = V1 - V0, Edge2 = V2 - V0, Dir = P1 - P0;
		FVector H = Dir ^ Edge2;
		double A = Edge1 | H;
		if (FMath::Abs(A) < SMALL_NUMBER) return false;
		double F = 1.0 / A;
		FVector S = P0 - V0;
		double U = F * (S | H);
		if (U < 0.0 || U > 1.0) return false;
		FVector Q = S ^ Edge1;
		double V = F * (Dir | Q);
		if (V < 0.0 || U + V > 1.0) return false;
		double T = F * (Edge2 | Q);
		if (T >= 0.0 && T <= 1.0) { OutHit = P0 + Dir * T; return true; }
		return false;
	};

	// 检查A的边与B的面
	TArray<TPair<FVector, FVector>> EdgesA = {{A0, A1}, {A1, A2}, {A2, A0}};
	for (auto& Edge : EdgesA)
	{
		FVector Hit;
		if (LineTriangleIntersect(Edge.Key, Edge.Value, B0, B1, B2, Hit)) OutPoints.Add(Hit);
	}
	
	// 检查B的边与A的面
	TArray<TPair<FVector, FVector>> EdgesB = {{B0, B1}, {B1, B2}, {B2, B0}};
	for (auto& Edge : EdgesB)
	{
		FVector Hit;
		if (LineTriangleIntersect(Edge.Key, Edge.Value, A0, A1, A2, Hit)) OutPoints.Add(Hit);
	}
	
	return OutPoints.Num() > 0;
}

TArray<FVector> UVexKitNodeSplineSurfsect::FindMeshIntersection(const FMeshData& MeshA, const FMeshData& MeshB, double Tolerance)
{
	TArray<FVector> IntersectionPoints;
	
	for (int32 I = 0; I + 2 < MeshA.Tris.Num(); I += 3)
	{
		const FVector& A0 = MeshA.Verts[MeshA.Tris[I]];
		const FVector& A1 = MeshA.Verts[MeshA.Tris[I + 1]];
		const FVector& A2 = MeshA.Verts[MeshA.Tris[I + 2]];
		
		for (int32 J = 0; J + 2 < MeshB.Tris.Num(); J += 3)
		{
			const FVector& B0 = MeshB.Verts[MeshB.Tris[J]];
			const FVector& B1 = MeshB.Verts[MeshB.Tris[J + 1]];
			const FVector& B2 = MeshB.Verts[MeshB.Tris[J + 2]];
			
			TArray<FVector> TriIsects;
			if (TriangleTriangleIntersection(A0, A1, A2, B0, B1, B2, TriIsects))
				IntersectionPoints.Append(TriIsects);
		}
	}
	
	// 去重
	for (int32 I = IntersectionPoints.Num() - 1; I > 0; I--)
	{
		for (int32 J = 0; J < I; J++)
		{
			if (FVector::Dist(IntersectionPoints[I], IntersectionPoints[J]) < Tolerance)
			{
				IntersectionPoints.RemoveAt(I);
				break;
			}
		}
	}
	
	return IntersectionPoints;
}

bool UVexKitNodeSplineSurfsect::IsPointInsideMesh(const FVector& Point, const FMeshData& Mesh)
{
	// 射线投射法检测点是否在网格内部
	FVector RayDir = FVector(1.0, 0.0, 0.0);
	int32 Crossings = 0;
	
	for (int32 I = 0; I + 2 < Mesh.Tris.Num(); I += 3)
	{
		const FVector& V0 = Mesh.Verts[Mesh.Tris[I]];
		const FVector& V1 = Mesh.Verts[Mesh.Tris[I + 1]];
		const FVector& V2 = Mesh.Verts[Mesh.Tris[I + 2]];
		
		FVector Edge1 = V1 - V0, Edge2 = V2 - V0;
		FVector H = RayDir ^ Edge2;
		double A = Edge1 | H;
		if (FMath::Abs(A) < SMALL_NUMBER) continue;
		
		double F = 1.0 / A;
		FVector S = Point - V0;
		double U = F * (S | H);
		if (U < 0.0 || U > 1.0) continue;
		
		FVector Q = S ^ Edge1;
		double V = F * (RayDir | Q);
		if (V < 0.0 || U + V > 1.0) continue;
		
		double T = F * (Edge2 | Q);
		if (T > SMALL_NUMBER) Crossings++;
	}
	
	return (Crossings % 2) == 1;
}

bool UVexKitNodeSplineSurfsect::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeSplineSurfsectParameter>();

	TArray<FVexKit_GroupPatternData> PatternsA, PatternsB;
	if (!ParseGroup(Param.GroupA, PatternsA, InNode.Log)) return false;
	ParseGroup(Param.GroupB, PatternsB, InNode.Log);

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// 收集网格A和B
	FMeshData MeshA, MeshB;
	FVexKit_SpinLock Lock;

	auto CollectMesh = [&](const TArray<FVexKit_GroupPatternData>& Patterns, FMeshData& OutMesh, int64 GeoIdx)
	{
		Ctx.GroupPatternDatas = Patterns;
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
			EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem, GeoIdx);
			if (Type != EVexKit_PrimitiveType::POLYGON) return;
			TArray<FVector> PrimPts = GetP_Batch(VCI, GetPrimPoints(VCI, VCI.SourceElem, GeoIdx), GeoIdx);
			if (PrimPts.Num() < 3) return;
			
			UE::TScopeLock ScopeLock(Lock);
			int32 BaseIdx = OutMesh.Verts.Num();
			for (auto& P : PrimPts) OutMesh.Verts.Add(P);
			for (int32 I = 1; I < PrimPts.Num() - 1; I++)
			{
				OutMesh.Tris.Add(BaseIdx);
				OutMesh.Tris.Add(BaseIdx + I);
				OutMesh.Tris.Add(BaseIdx + I + 1);
			}
			OutMesh.PrimIds.Add(VCI.SourceElem);
		});
	};

	CollectMesh(PatternsA, MeshA, 0);
	CollectMesh(PatternsB, MeshB, 1);

	if (MeshA.Verts.Num() == 0 || MeshB.Verts.Num() == 0)
	{
		Ctx.Commit(); InNode.FetchLog(Ctx); InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs; return true;
	}

	// 计算相交
	TArray<FVector> IntersectionCurve = FindMeshIntersection(MeshA, MeshB, Param.Tolerance3D);

	// 根据操作类型处理
	TSet<int64> PrimsToRemoveA, PrimsToRemoveB;
	
	if (Param.Operation != EVexKit_SurfsectOperation::GENERATE_PROFILES)
	{
		// 布尔操作：根据内外关系决定保留哪些面
		for (int64 PrimId : MeshA.PrimIds)
		{
			// 简化：使用第一个顶点判断
			int32 Idx = MeshA.PrimIds.Find(PrimId);
			if (Idx >= 0 && Idx * 3 < MeshA.Tris.Num())
			{
				FVector TestPoint = MeshA.Verts[MeshA.Tris[Idx * 3]];
				bool bInside = IsPointInsideMesh(TestPoint, MeshB);
				
				bool bKeep = false;
				switch (Param.Operation)
				{
				case EVexKit_SurfsectOperation::UNION: bKeep = !bInside || Param.bKeepOutsideA; break;
				case EVexKit_SurfsectOperation::INTERSECT: bKeep = bInside && Param.bKeepInsideA; break;
				case EVexKit_SurfsectOperation::A_MINUS_B: bKeep = !bInside; break;
				case EVexKit_SurfsectOperation::B_MINUS_A: bKeep = bInside; break;
				default: break;
				}
				if (!bKeep) PrimsToRemoveA.Add(PrimId);
			}
		}
	}

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		for (int64 PrimId : PrimsToRemoveA) RemovePrim(VCI, PrimId);
		
		// 生成相交曲线
		if (IntersectionCurve.Num() >= 2)
		{
			// 排序相交点形成曲线
			TArray<FVector> SortedCurve;
			TSet<int32> Used;
			SortedCurve.Add(IntersectionCurve[0]);
			Used.Add(0);
			
			while (SortedCurve.Num() < IntersectionCurve.Num())
			{
				double MinDist = TNumericLimits<double>::Max();
				int32 NextIdx = -1;
				for (int32 I = 0; I < IntersectionCurve.Num(); I++)
				{
					if (Used.Contains(I)) continue;
					double D = FVector::DistSquared(SortedCurve.Last(), IntersectionCurve[I]);
					if (D < MinDist) { MinDist = D; NextIdx = I; }
				}
				if (NextIdx >= 0) { SortedCurve.Add(IntersectionCurve[NextIdx]); Used.Add(NextIdx); }
				else break;
			}
			
			TArray<int64> PtIds; for (auto& P : SortedCurve) PtIds.Add(AddPoint(VCI, P));
			AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, PtIds);
		}
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
