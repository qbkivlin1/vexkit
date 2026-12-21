#include "Utils/VexKitMath.h"
#include "Utils/VexKitGeometry.h"

UE_DISABLE_OPTIMIZATION
namespace VexKit_Utils
{

FVector VexKit_Math::GetCenterPoint(const TArray<FVector>& Pos, const TArray<int64>& Idx)
{
	if (Pos.IsEmpty()) return FVector::ZeroVector;
	if (Idx.IsEmpty()) return FVector::ZeroVector;
	FVector C = Pos[Idx[0]];
	for (int32 i = 1; i < Idx.Num(); i++) C += (Pos[Idx[i]] - C) / (i + 1);
	return C;
}

FVector VexKit_Math::GetCenterPoint(const TArray<FVector>& Pos)
{
	if (Pos.IsEmpty()) return FVector::ZeroVector;
	FVector C = Pos[0];
	for (int32 i = 1; i < Pos.Num(); i++) C += (Pos[i] - C) / (i + 1);
	return C;
}

FVector VexKit_Math::GetPrimNormal(const TArray<FVector>& Pos)
{
	FVector N = FVector::Zero();
	int32 n = Pos.Num();
	for (int32 i = 0; i < n; i++)
	{
		const FVector& Pi = Pos[i], &Pj = Pos[(i + 1) % n];
		N.X += (Pi.Y - Pj.Y) * (Pi.Z + Pj.Z);
		N.Y += (Pi.Z - Pj.Z) * (Pi.X + Pj.X);
		N.Z += (Pi.X - Pj.X) * (Pi.Y + Pj.Y);
	}
	return N.GetSafeNormal();
}

double VexKit_Math::GetTriangleArea(const FVector& A, const FVector& B, const FVector& C)
{
	return 0.5 * FVector::CrossProduct(B - A, C - A).Size();
}

double VexKit_Math::GetPrimArea(const TArray<FVector>& Pos)
{
	FVector N = FVector::Zero();
	int32 n = Pos.Num();
	for (int32 i = 0; i < n; i++)
	{
		const FVector& Pi = Pos[i], &Pj = Pos[(i + 1) % n];
		N.X += (Pi.Y - Pj.Y) * (Pi.Z + Pj.Z);
		N.Y += (Pi.Z - Pj.Z) * (Pi.X + Pj.X);
		N.Z += (Pi.X - Pj.X) * (Pi.Y + Pj.Y);
	}
	return N.Length() * 0.5;
}

double VexKit_Math::GetPrimPerimeter(const TArray<FVector>& Pos, bool bClose)
{
	double P = 0;
	int32 n = Pos.Num();
	for (int32 i = 0; i < n; i++)
	{
		int32 j = (i + 1) % n;
		if (j == 0 && !bClose) continue;
		P += (Pos[i] - Pos[j]).Length();
	}
	return P;
}

TArray<int64> VexKit_Math::Triangulate(const TArray<FVector>& Pos)
{
	TArray<int64> Idx; Idx.SetNum(Pos.Num());
	for (int32 i = 0; i < Pos.Num(); i++) Idx[i] = i;
	TArray<int64> Out; FVector N;
	VexKit_Geometry::Triangulate(Pos, Idx, N, Out);
	return Out;
}

double VexKit_Math::WindingNumber(const TArray<FVector>& Pos, const FVector& P)
{
	TArray<int64> Idx = Triangulate(Pos);
	double Total = 0;
	for (int64 i = 0, n = Idx.Num(); i < n; i += 3)
	{
		FVector A = Pos[Idx[i]] - P, B = Pos[Idx[i+1]] - P, C = Pos[Idx[i+2]] - P;
		double la = A.Length(), lb = B.Length(), lc = C.Length();
		double top = la*lb*lc + A.Dot(B)*lc + B.Dot(C)*la + C.Dot(A)*lb;
		double bot = A.X*(B.Y*C.Z - C.Y*B.Z) - A.Y*(B.X*C.Z - C.X*B.Z) + A.Z*(B.X*C.Y - C.X*B.Y);
		Total += -2.0 * FMath::Atan2(bot, top);
	}
	return Total / (4.0 * PI);
}

FBox VexKit_Math::GetBounds(const TArray<FVector>& Pos)
{
	if (Pos.IsEmpty()) return FBox(FVector::ZeroVector, FVector::ZeroVector);
	FBox B(Pos[0], Pos[0]);
	for (int32 i = 1; i < Pos.Num(); i++) B += Pos[i];
	return B;
}

FBox VexKit_Math::GetBounds(const TArray<FVector>& Pos, const TArray<int64>& Idx)
{
	if (Idx.IsEmpty() || Pos.IsEmpty()) return FBox(FVector::ZeroVector, FVector::ZeroVector);
	int32 Start = 0;
	while (Start < Idx.Num() && (Idx[Start] < 0 || Idx[Start] >= Pos.Num())) Start++;
	if (Start >= Idx.Num()) return FBox(FVector::ZeroVector, FVector::ZeroVector);
	FBox B(Pos[Idx[Start]], Pos[Idx[Start]]);
	for (int32 i = Start + 1; i < Idx.Num(); i++)
		if (Idx[i] >= 0 && Idx[i] < Pos.Num()) B += Pos[Idx[i]];
	return B;
}

FBox2D VexKit_Math::GetBounds2D(const TArray<FVector2D>& Pos)
{
	if (Pos.IsEmpty()) return FBox2D(FVector2D::ZeroVector, FVector2D::ZeroVector);
	FBox2D B(Pos[0], Pos[0]);
	for (int32 i = 1; i < Pos.Num(); i++) B += Pos[i];
	return B;
}

// 角度计算
double VexKit_Math::ComputeAngle(const FVector& A, const FVector& B, const FVector& C)
{
	FVector BA = (A - B).GetSafeNormal(), BC = (C - B).GetSafeNormal();
	return FMath::Acos(FMath::Clamp(BA.Dot(BC), -1.0, 1.0));
}

double VexKit_Math::ComputeDihedralAngle(const FVector& N0, const FVector& N1)
{
	return FMath::Acos(FMath::Clamp(N0.Dot(N1), -1.0, 1.0));
}

double VexKit_Math::AngleBetweenVectors(const FVector& V1, const FVector& V2)
{
	FVector N1 = V1.GetSafeNormal(), N2 = V2.GetSafeNormal();
	return FMath::Acos(FMath::Clamp(N1.Dot(N2), -1.0, 1.0));
}

double VexKit_Math::ComputeCotangentWeight(const FVector& Pi, const FVector& Pj, const FVector& Pk)
{
	FVector U = Pi - Pk, V = Pj - Pk;
	double Dot = U.Dot(V), Cross = FVector::CrossProduct(U, V).Size();
	return (Cross > SMALL_NUMBER) ? Dot / Cross : 0.0;
}

double VexKit_Math::GetTriangleQuality(const FVector& V0, const FVector& V1, const FVector& V2)
{
	double A = (V1 - V0).Size(), B = (V2 - V1).Size(), C = (V0 - V2).Size();
	double S = (A + B + C) * 0.5;
	double Area = FMath::Sqrt(FMath::Max(0.0, S * (S-A) * (S-B) * (S-C)));
	double MaxEdge = FMath::Max3(A, B, C);
	return (MaxEdge > SMALL_NUMBER) ? (4.0 * FMath::Sqrt(3.0) * Area) / (A*A + B*B + C*C) : 0.0;
}

// 几何谓词
double VexKit_Math::Orient2D(const FVector2D& A, const FVector2D& B, const FVector2D& C)
{
	return (B.X - A.X) * (C.Y - A.Y) - (B.Y - A.Y) * (C.X - A.X);
}

double VexKit_Math::Orient3D(const FVector& A, const FVector& B, const FVector& C, const FVector& D)
{
	FVector AD = D - A, BD = D - B, CD = D - C;
	return AD.Dot(FVector::CrossProduct(BD, CD));
}

double VexKit_Math::InCircle(const FVector2D& A, const FVector2D& B, const FVector2D& C, const FVector2D& D)
{
	double ax = A.X - D.X, ay = A.Y - D.Y, bx = B.X - D.X, by = B.Y - D.Y;
	double cx = C.X - D.X, cy = C.Y - D.Y;
	double aa = ax*ax + ay*ay, bb = bx*bx + by*by, cc = cx*cx + cy*cy;
	return ax*(by*cc - cy*bb) - ay*(bx*cc - cx*bb) + aa*(bx*cy - cx*by);
}

// 投影
FVector2D VexKit_Math::ProjectTo2D(const FVector& P, const FVector& O, const FVector& U, const FVector& V)
{
	FVector D = P - O;
	return FVector2D(D.Dot(U), D.Dot(V));
}

FVector VexKit_Math::UnprojectFrom2D(const FVector2D& P2D, const FVector& O, const FVector& U, const FVector& V)
{
	return O + U * P2D.X + V * P2D.Y;
}

// 线段相交
bool VexKit_Math::SegmentIntersection2D(const FVector2D& A0, const FVector2D& A1, const FVector2D& B0, const FVector2D& B1, FVector2D& Out)
{
	FVector2D D1 = A1 - A0, D2 = B1 - B0, D = B0 - A0;
	double Cross = D1.X * D2.Y - D1.Y * D2.X;
	if (FMath::Abs(Cross) < SMALL_NUMBER) return false;
	double T = (D.X * D2.Y - D.Y * D2.X) / Cross;
	double U = (D.X * D1.Y - D.Y * D1.X) / Cross;
	if (T >= 0 && T <= 1 && U >= 0 && U <= 1) { Out = A0 + D1 * T; return true; }
	return false;
}

bool VexKit_Math::LineIntersection2D(const FVector2D& A0, const FVector2D& A1, const FVector2D& B0, const FVector2D& B1, FVector2D& Out)
{
	FVector2D D1 = A1 - A0, D2 = B1 - B0, D = B0 - A0;
	double Cross = D1.X * D2.Y - D1.Y * D2.X;
	if (FMath::Abs(Cross) < SMALL_NUMBER) return false;
	double T = (D.X * D2.Y - D.Y * D2.X) / Cross;
	Out = A0 + D1 * T;
	return true;
}

// 点在三角形内
bool VexKit_Math::IsPointInTriangle2D(const FVector2D& P, const FVector2D& A, const FVector2D& B, const FVector2D& C)
{
	double D1 = Orient2D(P, A, B), D2 = Orient2D(P, B, C), D3 = Orient2D(P, C, A);
	bool Neg = (D1 < 0) || (D2 < 0) || (D3 < 0);
	bool Pos = (D1 > 0) || (D2 > 0) || (D3 > 0);
	return !(Neg && Pos);
}

bool VexKit_Math::IsPointInTriangle3D(const FVector& P, const FVector& A, const FVector& B, const FVector& C)
{
	FVector N = FVector::CrossProduct(B - A, C - A);
	FVector N0 = FVector::CrossProduct(B - A, P - A);
	FVector N1 = FVector::CrossProduct(C - B, P - B);
	FVector N2 = FVector::CrossProduct(A - C, P - C);
	return N.Dot(N0) >= 0 && N.Dot(N1) >= 0 && N.Dot(N2) >= 0;
}

// ========== 样条曲线 ==========
FVector VexKit_Math::EvaluateCatmullRom(const FVector& P0, const FVector& P1, const FVector& P2, const FVector& P3, double T, double Tension)
{
	const double T2 = T * T, T3 = T2 * T;
	const double S = (1.0 - Tension) * 0.5;
	const FVector M1 = S * (P2 - P0), M2 = S * (P3 - P1);
	return (2.0 * T3 - 3.0 * T2 + 1.0) * P1 + (T3 - 2.0 * T2 + T) * M1 + (-2.0 * T3 + 3.0 * T2) * P2 + (T3 - T2) * M2;
}

FVector VexKit_Math::EvaluateCardinal(const FVector& P0, const FVector& P1, const FVector& P2, const FVector& P3, double T, double Tension)
{
	const double T2 = T * T, T3 = T2 * T;
	const double S = (1.0 - Tension) * 0.5;
	const FVector M1 = S * (P2 - P0), M2 = S * (P3 - P1);
	return (2.0 * T3 - 3.0 * T2 + 1.0) * P1 + (T3 - 2.0 * T2 + T) * M1 + (-2.0 * T3 + 3.0 * T2) * P2 + (T3 - T2) * M2;
}

FVector VexKit_Math::EvaluateBSpline(const FVector& P0, const FVector& P1, const FVector& P2, const FVector& P3, double T)
{
	const double T2 = T * T, T3 = T2 * T;
	const double B0 = (1.0 - T) * (1.0 - T) * (1.0 - T) / 6.0;
	const double B1 = (3.0 * T3 - 6.0 * T2 + 4.0) / 6.0;
	const double B2 = (-3.0 * T3 + 3.0 * T2 + 3.0 * T + 1.0) / 6.0;
	const double B3 = T3 / 6.0;
	return B0 * P0 + B1 * P1 + B2 * P2 + B3 * P3;
}

FVector VexKit_Math::EvaluateQuadraticBezier(const FVector& P0, const FVector& P1, const FVector& P2, double T)
{
	const double U = 1.0 - T;
	return U * U * P0 + 2.0 * U * T * P1 + T * T * P2;
}

FVector VexKit_Math::EvaluateCubicBezier(const FVector& P0, const FVector& P1, const FVector& P2, const FVector& P3, double T)
{
	const double U = 1.0 - T, U2 = U * U, U3 = U2 * U, T2 = T * T, T3 = T2 * T;
	return U3 * P0 + 3.0 * U2 * T * P1 + 3.0 * U * T2 * P2 + T3 * P3;
}

// ========== 曲线重采样 ==========
double VexKit_Math::ComputeArcLength(const TArray<FVector>& Points, bool bClosed)
{
	if (Points.Num() < 2) return 0.0;
	double Total = 0.0;
	const int32 NumSegs = bClosed ? Points.Num() : Points.Num() - 1;
	for (int32 I = 0; I < NumSegs; I++)
		Total += FVector::Dist(Points[I], Points[(I + 1) % Points.Num()]);
	return Total;
}

TArray<FVector> VexKit_Math::ResampleByLength(const TArray<FVector>& Points, double SegmentLength, bool bClosed)
{
	if (Points.Num() < 2 || SegmentLength <= 0.0) return Points;
	const double TotalLen = ComputeArcLength(Points, bClosed);
	const int32 Count = FMath::Max(2, FMath::CeilToInt(TotalLen / SegmentLength) + 1);
	return ResampleByCount(Points, Count, bClosed);
}

TArray<FVector> VexKit_Math::ResampleByCount(const TArray<FVector>& Points, int32 Count, bool bClosed)
{
	if (Points.Num() < 2 || Count < 2) return Points;
	
	TArray<double> ArcLen; ArcLen.Add(0.0);
	const int32 NumSegs = bClosed ? Points.Num() : Points.Num() - 1;
	double Total = 0.0;
	for (int32 I = 0; I < NumSegs; I++)
	{
		Total += FVector::Dist(Points[I], Points[(I + 1) % Points.Num()]);
		ArcLen.Add(Total);
	}
	if (Total <= 0.0) return Points;
	
	TArray<FVector> Result;
	const double Step = Total / (bClosed ? Count : Count - 1);
	
	for (int32 I = 0; I < Count; I++)
	{
		const double TargetLen = I * Step;
		int32 Seg = 0;
		while (Seg < ArcLen.Num() - 1 && ArcLen[Seg + 1] < TargetLen) Seg++;
		
		const double SegLen = ArcLen[Seg + 1] - ArcLen[Seg];
		const double T = SegLen > 0.0 ? (TargetLen - ArcLen[Seg]) / SegLen : 0.0;
		Result.Add(FMath::Lerp(Points[Seg], Points[(Seg + 1) % Points.Num()], T));
	}
	return Result;
}

}
UE_ENABLE_OPTIMIZATION
