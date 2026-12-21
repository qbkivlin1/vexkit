#include "VexKitNode/VexKitNodeSplineProject.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"
#include "Utils/VexKitBezier.h"

FVector UVexKitNodeSplineProject::ClosestPointOnTriangle(const FVector& P, const FVector& A, const FVector& B, const FVector& C)
{
	FVector AB = B - A, AC = C - A, AP = P - A;
	double D1 = AB | AP, D2 = AC | AP;
	if (D1 <= 0.0 && D2 <= 0.0) return A;

	FVector BP = P - B;
	double D3 = AB | BP, D4 = AC | BP;
	if (D3 >= 0.0 && D4 <= D3) return B;

	double VC = D1 * D4 - D3 * D2;
	if (VC <= 0.0 && D1 >= 0.0 && D3 <= 0.0) { double V = D1 / (D1 - D3); return A + AB * V; }

	FVector CP = P - C;
	double D5 = AB | CP, D6 = AC | CP;
	if (D6 >= 0.0 && D5 <= D6) return C;

	double VB = D5 * D2 - D1 * D6;
	if (VB <= 0.0 && D2 >= 0.0 && D6 <= 0.0) { double W = D2 / (D2 - D6); return A + AC * W; }

	double VA = D3 * D6 - D5 * D4;
	if (VA <= 0.0 && (D4 - D3) >= 0.0 && (D5 - D6) >= 0.0) { double W = (D4 - D3) / ((D4 - D3) + (D5 - D6)); return B + (C - B) * W; }

	double Denom = 1.0 / (VA + VB + VC);
	double V = VB * Denom, W = VC * Denom;
	return A + AB * V + AC * W;
}

FVector UVexKitNodeSplineProject::ProjectPointToMesh(const FVector& Point, const FVector& Direction, const TArray<FVector>& MeshVerts, const TArray<int32>& MeshTris, double Tolerance, bool& bHit)
{
	bHit = false;
	FVector ClosestHit = Point;
	double ClosestDist = TNumericLimits<double>::Max();

	for (int32 I = 0; I + 2 < MeshTris.Num(); I += 3)
	{
		const FVector& A = MeshVerts[MeshTris[I]];
		const FVector& B = MeshVerts[MeshTris[I + 1]];
		const FVector& C = MeshVerts[MeshTris[I + 2]];
		
		FVector Normal = ((B - A) ^ (C - A)).GetSafeNormal();
		double Denom = Normal | Direction;
		if (FMath::Abs(Denom) < SMALL_NUMBER) continue;
		
		double T = ((A - Point) | Normal) / Denom;
		if (T < -Tolerance) continue;
		
		FVector HitPoint = Point + Direction * T;
		
		// 检查点是否在三角形内
		FVector V0 = C - A, V1 = B - A, V2 = HitPoint - A;
		double Dot00 = V0 | V0, Dot01 = V0 | V1, Dot02 = V0 | V2;
		double Dot11 = V1 | V1, Dot12 = V1 | V2;
		double InvDenom = 1.0 / (Dot00 * Dot11 - Dot01 * Dot01);
		double U = (Dot11 * Dot02 - Dot01 * Dot12) * InvDenom;
		double V = (Dot00 * Dot12 - Dot01 * Dot02) * InvDenom;
		
		if (U >= -Tolerance && V >= -Tolerance && U + V <= 1.0 + Tolerance)
		{
			double Dist = FMath::Abs(T);
			if (Dist < ClosestDist) { ClosestDist = Dist; ClosestHit = HitPoint; bHit = true; }
		}
	}
	return ClosestHit;
}

FVector UVexKitNodeSplineProject::FindClosestPointOnMesh(const FVector& Point, const TArray<FVector>& MeshVerts, const TArray<int32>& MeshTris)
{
	FVector Closest = Point;
	double MinDist = TNumericLimits<double>::Max();
	
	for (int32 I = 0; I + 2 < MeshTris.Num(); I += 3)
	{
		FVector TriClosest = ClosestPointOnTriangle(Point, MeshVerts[MeshTris[I]], MeshVerts[MeshTris[I + 1]], MeshVerts[MeshTris[I + 2]]);
		double Dist = FVector::DistSquared(Point, TriClosest);
		if (Dist < MinDist) { MinDist = Dist; Closest = TriClosest; }
	}
	return Closest;
}

bool UVexKitNodeSplineProject::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeSplineProjectParameter>();

	TArray<FVexKit_GroupPatternData> FacePatterns, SurfacePatterns;
	if (!ParseGroup(Param.FaceGroup, FacePatterns, InNode.Log)) return false;
	ParseGroup(Param.SurfaceGroup, SurfacePatterns, InNode.Log);

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// 收集曲线
	struct FCurveData { int64 PrimId; TArray<FVector> Points; bool bClosed; };
	TArray<FCurveData> Curves;
	TArray<FVector> MeshVerts;
	TArray<int32> MeshTris;
	FVexKit_SpinLock Lock;

	Ctx.GroupPatternDatas = FacePatterns;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem);
		if (Type != EVexKit_PrimitiveType::POLYLINE && Type != EVexKit_PrimitiveType::POLYGON && Type != EVexKit_PrimitiveType::BEZIER) return;
		FCurveData Data; Data.PrimId = VCI.SourceElem;
		Data.Points = GetP_Batch(VCI, GetPrimPoints(VCI, VCI.SourceElem));
		if (Type == EVexKit_PrimitiveType::BEZIER)
		{
			int64 Order = GetPrimAttrib<int64>(VCI, TEXT("order"), VCI.SourceElem);
			Data.Points = FVexKit_Bezier(Data.Points, Order).ToPolyline(20);
		}
		Data.bClosed = (Type == EVexKit_PrimitiveType::POLYGON);
		UE::TScopeLock ScopeLock(Lock); Curves.Add(MoveTemp(Data));
	});

	// 收集目标网格（从第二输入）
	Ctx.GroupPatternDatas = SurfacePatterns;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem, 1);
		if (Type != EVexKit_PrimitiveType::POLYGON) return;
		TArray<FVector> PrimPts = GetP_Batch(VCI, GetPrimPoints(VCI, VCI.SourceElem, 1), 1);
		if (PrimPts.Num() < 3) return;
		
		UE::TScopeLock ScopeLock(Lock);
		// 三角化多边形
		int32 BaseIdx = MeshVerts.Num();
		for (auto& P : PrimPts) MeshVerts.Add(P);
		for (int32 I = 1; I < PrimPts.Num() - 1; I++)
		{
			MeshTris.Add(BaseIdx);
			MeshTris.Add(BaseIdx + I);
			MeshTris.Add(BaseIdx + I + 1);
		}
	});

	if (Curves.Num() == 0 || MeshVerts.Num() == 0)
	{
		Ctx.Commit(); InNode.FetchLog(Ctx); InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs; return true;
	}

	// 计算投影方向
	FVector ProjectDir = FVector(0, 0, -1);
	switch (Param.Axis)
	{
	case EVexKit_ProjectAxis::X: ProjectDir = FVector(1, 0, 0); break;
	case EVexKit_ProjectAxis::Y: ProjectDir = FVector(0, 1, 0); break;
	case EVexKit_ProjectAxis::Z: ProjectDir = FVector(0, 0, -1); break;
	case EVexKit_ProjectAxis::CUSTOM: ProjectDir = Param.CustomVector.GetSafeNormal(); break;
	}

	// 投影曲线
	TArray<TArray<FVector>> ProjectedCurves;
	for (auto& Curve : Curves)
	{
		TArray<FVector> Projected;
		for (auto& P : Curve.Points)
		{
			FVector NewP = P;
			if (Param.Method == EVexKit_ProjectMethod::ALONG_VECTOR)
			{
				bool bHit;
				NewP = ProjectPointToMesh(P, ProjectDir, MeshVerts, MeshTris, Param.RayTolerance, bHit);
				if (!bHit) NewP = ProjectPointToMesh(P, -ProjectDir, MeshVerts, MeshTris, Param.RayTolerance, bHit);
				if (!bHit) NewP = FindClosestPointOnMesh(P, MeshVerts, MeshTris);
			}
			else if (Param.Method == EVexKit_ProjectMethod::CLOSEST_POINT)
			{
				NewP = FindClosestPointOnMesh(P, MeshVerts, MeshTris);
			}
			Projected.Add(NewP);
		}
		ProjectedCurves.Add(Projected);
	}

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		if (!Param.bKeepOriginal) for (auto& C : Curves) RemovePrim(VCI, C.PrimId);
		
		for (int32 I = 0; I < ProjectedCurves.Num(); I++)
		{
			auto& Curve = ProjectedCurves[I];
			if (Curve.Num() < 2) continue;
			TArray<int64> PtIds; for (auto& P : Curve) PtIds.Add(AddPoint(VCI, P));
			if (Curves[I].bClosed && PtIds.Num() > 0) PtIds.Add(PtIds[0]);
			AddPrim(VCI, Curves[I].bClosed ? EVexKit_PrimitiveType::POLYGON : EVexKit_PrimitiveType::POLYLINE, PtIds);
		}
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
