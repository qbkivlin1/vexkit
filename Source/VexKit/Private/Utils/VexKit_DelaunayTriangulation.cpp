#include "Utils/VexKit_DelaunayTriangulation.h"

namespace VexKit_Utils
{

TArray<FVexKit_DelaunayTriangulation::FTriangleIndex> FVexKit_DelaunayTriangulation::Triangulate(const TArray<FVector2D>& Points)
{
	if (Points.Num() < 3) return {};
	if (Points.Num() == 3) {
		FTriangleIndex Tri(0, 1, 2);
		TArray<FVector2D> Tmp = Points;
		EnsureCCW(Tri, Tmp);
		return {Tri};
	}

	TArray<FVector2D> AllPts = Points;
	TArray<FTriangleIndex> Tris;
	Tris.Add(CreateSuperTriangle(Points, AllPts));

	// Bowyer-Watson
	for (int32 PtIdx = 0; PtIdx < Points.Num(); PtIdx++)
	{
		TArray<FTriangleIndex> BadTris;
		TMap<FEdgeIndex, int32> EdgeCnt;
		
		for (const auto& Tri : Tris)
			if (IsPointInCircumcircle(AllPts[Tri.A], AllPts[Tri.B], AllPts[Tri.C], AllPts[PtIdx]))
				BadTris.Add(Tri);
		
		for (const auto& Bad : BadTris) {
			EdgeCnt.FindOrAdd(FEdgeIndex(Bad.A, Bad.B))++;
			EdgeCnt.FindOrAdd(FEdgeIndex(Bad.B, Bad.C))++;
			EdgeCnt.FindOrAdd(FEdgeIndex(Bad.C, Bad.A))++;
		}
		
		for (const auto& Bad : BadTris) Tris.Remove(Bad);
		
		for (const auto& EC : EdgeCnt) {
			if (EC.Value == 1) {
				FTriangleIndex NewTri(EC.Key.P1, EC.Key.P2, PtIdx);
				EnsureCCW(NewTri, AllPts);
				Tris.Add(NewTri);
			}
		}
	}

	int32 N = Points.Num();
	Tris.RemoveAll([N](const FTriangleIndex& T) { return T.A >= N || T.B >= N || T.C >= N; });
	return Tris;
}

double FVexKit_DelaunayTriangulation::Orient2D(const FVector2D& A, const FVector2D& B, const FVector2D& C)
{
	return (B.X - A.X) * (C.Y - A.Y) - (B.Y - A.Y) * (C.X - A.X);
}

bool FVexKit_DelaunayTriangulation::IsPointInCircumcircle(const FVector2D& A, const FVector2D& B, const FVector2D& C, const FVector2D& P)
{
	double Orient = Orient2D(A, B, C);
	if (Orient == 0) return false;
	
	double adx = A.X - P.X, ady = A.Y - P.Y;
	double bdx = B.X - P.X, bdy = B.Y - P.Y;
	double cdx = C.X - P.X, cdy = C.Y - P.Y;
	
	double abdet = adx * bdy - bdx * ady;
	double bcdet = bdx * cdy - cdx * bdy;
	double cadet = cdx * ady - adx * cdy;
	
	double alift = adx * adx + ady * ady;
	double blift = bdx * bdx + bdy * bdy;
	double clift = cdx * cdx + cdy * cdy;
	
	double Det = alift * bcdet + blift * cadet + clift * abdet;
	return (Orient < 0 ? -Det : Det) > 0;
}

FVexKit_DelaunayTriangulation::FTriangleIndex FVexKit_DelaunayTriangulation::CreateSuperTriangle(const TArray<FVector2D>& Points, TArray<FVector2D>& AllPts)
{
	FVector2D Min(FLT_MAX, FLT_MAX), Max(-FLT_MAX, -FLT_MAX);
	for (const auto& P : Points) { Min.X = FMath::Min(Min.X, P.X); Min.Y = FMath::Min(Min.Y, P.Y); Max.X = FMath::Max(Max.X, P.X); Max.Y = FMath::Max(Max.Y, P.Y); }
	
	FVector2D Size = Max - Min, Center = Min + Size * 0.5f;
	float M = FMath::Max(Size.X, Size.Y) * 3.0f;
	
	int32 Base = Points.Num();
	AllPts.Add(FVector2D(Center.X - M * 2, Center.Y - M));
	AllPts.Add(FVector2D(Center.X + M * 2, Center.Y - M));
	AllPts.Add(FVector2D(Center.X, Center.Y + M * 2));
	
	FTriangleIndex Super(Base, Base + 1, Base + 2);
	EnsureCCW(Super, AllPts);
	return Super;
}

void FVexKit_DelaunayTriangulation::EnsureCCW(FTriangleIndex& Tri, const TArray<FVector2D>& AllPts)
{
	if (Orient2D(AllPts[Tri.A], AllPts[Tri.B], AllPts[Tri.C]) < 0) Swap(Tri.B, Tri.C);
}

}