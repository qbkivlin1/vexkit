#pragma once
#include "CoreMinimal.h"
#include "Math/Vector2D.h"

namespace VexKit_Utils
{
class FVexKit_DelaunayTriangulation
{
public:
	struct FTriangleIndex
	{
		int32 A, B, C;
		FTriangleIndex(int32 InA, int32 InB, int32 InC) : A(InA), B(InB), C(InC) {}
		bool operator==(const FTriangleIndex& O) const {
			TArray<int32> T = {A, B, C}, OT = {O.A, O.B, O.C};
			T.Sort(); OT.Sort();
			return T[0] == OT[0] && T[1] == OT[1] && T[2] == OT[2];
		}
	};

	struct FEdgeIndex
	{
		int32 P1, P2;
		FEdgeIndex(int32 InP1, int32 InP2) : P1(InP1), P2(InP2) { if (P1 > P2) Swap(P1, P2); }
		bool operator==(const FEdgeIndex& O) const { return (P1 == O.P1 && P2 == O.P2) || (P1 == O.P2 && P2 == O.P1); }
		friend uint32 GetTypeHash(const FEdgeIndex& E) { return HashCombine(GetTypeHash(E.P1), GetTypeHash(E.P2)); }
	};

	static TArray<FTriangleIndex> Triangulate(const TArray<FVector2D>& Points);

private:
	static double Orient2D(const FVector2D& A, const FVector2D& B, const FVector2D& C);
	static bool IsPointInCircumcircle(const FVector2D& A, const FVector2D& B, const FVector2D& C, const FVector2D& P);
	static FTriangleIndex CreateSuperTriangle(const TArray<FVector2D>& Points, TArray<FVector2D>& AllPoints);
	static void EnsureCCW(FTriangleIndex& Tri, const TArray<FVector2D>& AllPoints);
};
}