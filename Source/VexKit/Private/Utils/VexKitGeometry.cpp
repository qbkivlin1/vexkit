#include "Utils/VexKitGeometry.h"

UE_DISABLE_OPTIMIZATION
namespace VexKit_Utils
{

template <typename T, typename TIndex>
bool VexKit_Geometry::Triangulate(const TArray<UE::Math::TVector<T>>& Pts, const TArray<TIndex>& InIdx, UE::Math::TVector<T>& OutN, TArray<TIndex>& OutTri)
{
	if (Pts.Num() < 3) return false;
	NewellNormal(Pts, InIdx, OutN);
	TArray<TIndex> Idx = InIdx;
	while (Idx.Num() > 3)
	{
		bool bFound = false;
		for (TIndex i = 0, n = Idx.Num(); i < n; ++i)
		{
			if (IsEar(i, Pts, Idx, OutN))
			{
				TIndex Prev = (i - 1 + n) % n, Next = (i + 1) % n;
				OutTri.Add(Idx[Prev]); OutTri.Add(Idx[i]); OutTri.Add(Idx[Next]);
				Idx.RemoveAt(i);
				bFound = true; break;
			}
		}
		if (!bFound) return false;
	}
	if (Idx.Num() == 3) OutTri.Append(Idx);
	return true;
}

template <typename T, typename TIndex>
bool VexKit_Geometry::IsEar(TIndex Idx, const TArray<UE::Math::TVector<T>>& Pts, const TArray<TIndex>& IdxArr, const UE::Math::TVector<T>& N)
{
	TIndex n = IdxArr.Num();
	TIndex Prev = (Idx - 1 + n) % n, Next = (Idx + 1) % n;
	const auto& A = Pts[IdxArr[Prev]], &B = Pts[IdxArr[Idx]], &C = Pts[IdxArr[Next]];
	if (UE::Math::TVector<T>::DotProduct(N, UE::Math::TVector<T>::CrossProduct(B-A, C-A)) <= 0) return false;
	for (TIndex i = 0; i < n; ++i)
	{
		if (i == Prev || i == Idx || i == Next) continue;
		if (PointInTri(Pts[IdxArr[i]], A, B, C)) return false;
	}
	return true;
}

template <typename T, typename TIndex>
void VexKit_Geometry::NewellNormal(const TArray<UE::Math::TVector<T>>& Pts, const TArray<TIndex>& Idx, UE::Math::TVector<T>& OutN)
{
	OutN = UE::Math::TVector<T>::Zero();
	int32 n = Idx.Num();
	for (int32 i = 0; i < n; i++)
	{
		const auto& Pi = Pts[Idx[i]], &Pj = Pts[Idx[(i + 1) % n]];
		OutN.X += (Pi.Y - Pj.Y) * (Pi.Z + Pj.Z);
		OutN.Y += (Pi.Z - Pj.Z) * (Pi.X + Pj.X);
		OutN.Z += (Pi.X - Pj.X) * (Pi.Y + Pj.Y);
	}
	OutN = OutN.GetSafeNormal();
}

template<typename T>
bool VexKit_Geometry::PointInTri(const UE::Math::TVector<T>& P, const UE::Math::TVector<T>& A, const UE::Math::TVector<T>& B, const UE::Math::TVector<T>& C)
{
	auto V0 = C - A, V1 = B - A, V2 = P - A;
	double d00 = V0.Dot(V0), d01 = V0.Dot(V1), d02 = V0.Dot(V2), d11 = V1.Dot(V1), d12 = V1.Dot(V2);
	double inv = 1.0 / (d00 * d11 - d01 * d01);
	double u = (d11 * d02 - d01 * d12) * inv, v = (d00 * d12 - d01 * d02) * inv;
	return u >= 0 && v >= 0 && u + v < 1.0;
}

// 查找边界环
bool VexKit_Geometry::FindBoundaryLoops(const TArray<TPair<int64, int64>>& Edges, TArray<TArray<int64>>& OutLoops)
{
	if (Edges.IsEmpty()) return false;
	TMap<int64, TArray<int64>> Adj;
	for (const auto& E : Edges)
	{
		Adj.FindOrAdd(E.Key).Add(E.Value);
		Adj.FindOrAdd(E.Value).Add(E.Key);
	}
	TSet<int64> Visited;
	for (const auto& Pair : Adj)
	{
		if (Visited.Contains(Pair.Key)) continue;
		TArray<int64> Loop;
		int64 Curr = Pair.Key, Prev = -1;
		while (!Visited.Contains(Curr))
		{
			Visited.Add(Curr);
			Loop.Add(Curr);
			const TArray<int64>& Neighbors = Adj[Curr];
			int64 Next = -1;
			for (int64 N : Neighbors) { if (N != Prev) { Next = N; break; } }
			if (Next == -1) break;
			Prev = Curr; Curr = Next;
		}
		if (Loop.Num() >= 3) OutLoops.Add(MoveTemp(Loop));
	}
	return !OutLoops.IsEmpty();
}

// 共面检测
bool VexKit_Geometry::ArePointsCoplanar(const TArray<FVector>& Pts, double Tol)
{
	if (Pts.Num() < 4) return true;
	FVector N = FVector::CrossProduct(Pts[1] - Pts[0], Pts[2] - Pts[0]).GetSafeNormal();
	for (int32 i = 3; i < Pts.Num(); i++)
		if (FMath::Abs(FVector::DotProduct(Pts[i] - Pts[0], N)) > Tol) return false;
	return true;
}

// 最佳拟合平面 (PCA)
bool VexKit_Geometry::ComputeBestFitPlane(const TArray<FVector>& Pts, FVector& OutO, FVector& OutN)
{
	if (Pts.Num() < 3) return false;
	OutO = FVector::ZeroVector;
	for (const auto& P : Pts) OutO += P;
	OutO /= Pts.Num();
	
	// 协方差矩阵
	double XX = 0, XY = 0, XZ = 0, YY = 0, YZ = 0, ZZ = 0;
	for (const auto& P : Pts)
	{
		FVector D = P - OutO;
		XX += D.X * D.X; XY += D.X * D.Y; XZ += D.X * D.Z;
		YY += D.Y * D.Y; YZ += D.Y * D.Z; ZZ += D.Z * D.Z;
	}
	
	// 使用叉积近似最小特征向量
	FVector Row0(XX, XY, XZ), Row1(XY, YY, YZ), Row2(XZ, YZ, ZZ);
	FVector N1 = FVector::CrossProduct(Row0, Row1);
	FVector N2 = FVector::CrossProduct(Row0, Row2);
	FVector N3 = FVector::CrossProduct(Row1, Row2);
	double L1 = N1.SizeSquared(), L2 = N2.SizeSquared(), L3 = N3.SizeSquared();
	OutN = (L1 >= L2 && L1 >= L3) ? N1 : (L2 >= L3 ? N2 : N3);
	OutN = OutN.GetSafeNormal();
	return true;
}

// 2D凸包
TArray<int64> VexKit_Geometry::ConvexHull2D(const TArray<FVector2D>& Pts)
{
	int32 n = Pts.Num();
	if (n < 3) { TArray<int64> R; for (int32 i = 0; i < n; i++) R.Add(i); return R; }
	
	TArray<int64> Sorted; Sorted.SetNum(n);
	for (int32 i = 0; i < n; i++) Sorted[i] = i;
	Sorted.Sort([&](int64 A, int64 B) { return Pts[A].X < Pts[B].X || (Pts[A].X == Pts[B].X && Pts[A].Y < Pts[B].Y); });
	
	auto Cross = [&](int64 O, int64 A, int64 B) {
		return (Pts[A].X - Pts[O].X) * (Pts[B].Y - Pts[O].Y) - (Pts[A].Y - Pts[O].Y) * (Pts[B].X - Pts[O].X);
	};
	
	TArray<int64> Hull;
	for (int32 i = 0; i < n; i++) // Lower
	{
		while (Hull.Num() >= 2 && Cross(Hull[Hull.Num()-2], Hull[Hull.Num()-1], Sorted[i]) <= 0) Hull.Pop();
		Hull.Add(Sorted[i]);
	}
	int32 Lower = Hull.Num();
	for (int32 i = n - 2; i >= 0; i--) // Upper
	{
		while (Hull.Num() > Lower && Cross(Hull[Hull.Num()-2], Hull[Hull.Num()-1], Sorted[i]) <= 0) Hull.Pop();
		Hull.Add(Sorted[i]);
	}
	Hull.Pop();
	return Hull;
}

// 3D凸包 (增量算法)
bool VexKit_Geometry::ConvexHull3D(const TArray<FVector>& InPoints, FConvexHull3DResult& OutResult)
{
	OutResult.Points = InPoints;
	OutResult.Faces.Empty();
	
	if (InPoints.Num() < 4) return false;
	
	const TArray<FVector>& Pts = OutResult.Points;
	TArray<FConvexHull3DFace>& Faces = OutResult.Faces;
	
	// 找到初始四面体的4个不共面点
	int32 P0 = 0, P1 = 1, P2 = -1, P3 = -1;
	
	// 找到不共线的第三个点
	FVector V01 = (Pts[P1] - Pts[P0]).GetSafeNormal();
	for (int32 I = 2; I < Pts.Num(); I++)
	{
		FVector V0I = (Pts[I] - Pts[P0]).GetSafeNormal();
		if (FVector::CrossProduct(V01, V0I).SizeSquared() > 0.001)
		{
			P2 = I;
			break;
		}
	}
	if (P2 < 0) return false;
	
	// 找到不共面的第四个点
	FVector PlaneNormal = FVector::CrossProduct(Pts[P1] - Pts[P0], Pts[P2] - Pts[P0]).GetSafeNormal();
	for (int32 I = 0; I < Pts.Num(); I++)
	{
		if (I == P0 || I == P1 || I == P2) continue;
		double Dist = FVector::DotProduct(Pts[I] - Pts[P0], PlaneNormal);
		if (FMath::Abs(Dist) > 0.001)
		{
			P3 = I;
			break;
		}
	}
	if (P3 < 0) return false;
	
	// 计算初始四面体的中心
	OutResult.Centroid = (Pts[P0] + Pts[P1] + Pts[P2] + Pts[P3]) / 4.0;
	
	// 添加面的辅助函数（确保法线朝外）
	auto AddFace = [&](int32 A, int32 B, int32 C)
	{
		FConvexHull3DFace F;
		F.A = A; F.B = B; F.C = C;
		F.Normal = FVector::CrossProduct(Pts[B] - Pts[A], Pts[C] - Pts[A]).GetSafeNormal();
		FVector FaceMid = (Pts[A] + Pts[B] + Pts[C]) / 3.0;
		if (FVector::DotProduct(F.Normal, FaceMid - OutResult.Centroid) < 0)
		{
			Swap(F.B, F.C);
			F.Normal = -F.Normal;
		}
		Faces.Add(F);
	};
	
	// 创建初始四面体
	AddFace(P0, P1, P2);
	AddFace(P0, P1, P3);
	AddFace(P0, P2, P3);
	AddFace(P1, P2, P3);
	
	// 增量添加其他点
	for (int32 I = 0; I < Pts.Num(); I++)
	{
		if (I == P0 || I == P1 || I == P2 || I == P3) continue;
		
		const FVector& P = Pts[I];
		
		// 找到从P可见的面（点在面的正面）
		TArray<int32> VisibleFaces;
		for (int32 FI = 0; FI < Faces.Num(); FI++)
		{
			if (!Faces[FI].bValid) continue;
			double Dist = FVector::DotProduct(P - Pts[Faces[FI].A], Faces[FI].Normal);
			if (Dist > 0.0001)
				VisibleFaces.Add(FI);
		}
		
		if (VisibleFaces.Num() == 0) continue; // 点在凸包内部
		
		// 找到地平线边（只被一个可见面共享的边）
		TMap<TPair<int32, int32>, int32> EdgeCount;
		for (int32 FI : VisibleFaces)
		{
			const FConvexHull3DFace& F = Faces[FI];
			auto CountEdge = [&](int32 A, int32 B)
			{
				TPair<int32, int32> E = A < B ? TPair<int32, int32>(A, B) : TPair<int32, int32>(B, A);
				EdgeCount.FindOrAdd(E)++;
			};
			CountEdge(F.A, F.B);
			CountEdge(F.B, F.C);
			CountEdge(F.C, F.A);
		}
		
		// 标记可见面为无效
		for (int32 FI : VisibleFaces)
			Faces[FI].bValid = false;
		
		// 从地平线边创建新面
		for (auto& EPair : EdgeCount)
		{
			if (EPair.Value == 1) // 地平线边
			{
				int32 A = EPair.Key.Key;
				int32 B = EPair.Key.Value;
				
				FConvexHull3DFace F;
				F.A = A; F.B = B; F.C = I;
				F.Normal = FVector::CrossProduct(Pts[B] - Pts[A], Pts[I] - Pts[A]).GetSafeNormal();
				
				FVector FaceCentroid = (Pts[A] + Pts[B] + Pts[I]) / 3.0;
				if (FVector::DotProduct(F.Normal, FaceCentroid - OutResult.Centroid) < 0)
				{
					Swap(F.B, F.C);
					F.Normal = -F.Normal;
				}
				Faces.Add(F);
			}
		}
	}
	
	return OutResult.GetValidFaceCount() >= 4;
}

// 模板实例化
template bool VexKit_Geometry::Triangulate<double, int64>(const TArray<FVector>&, const TArray<int64>&, FVector&, TArray<int64>&);
template bool VexKit_Geometry::Triangulate<float, int32>(const TArray<FVector3f>&, const TArray<int32>&, FVector3f&, TArray<int32>&);

}
UE_ENABLE_OPTIMIZATION
