#pragma once
#include "CoreMinimal.h"

namespace VexKit_Utils
{

// 3D凸包面结构
struct FConvexHull3DFace
{
	int32 A, B, C;
	FVector Normal;
	bool bValid = true;
};

// 3D凸包结果
struct FConvexHull3DResult
{
	TArray<FVector> Points;
	TArray<FConvexHull3DFace> Faces;
	FVector Centroid;
	
	// 获取有效面数量
	int32 GetValidFaceCount() const
	{
		int32 Count = 0;
		for (const auto& F : Faces) if (F.bValid) Count++;
		return Count;
	}
};

class VexKit_Geometry
{
public:
	// 三角剖分 (耳切法)
	template<typename T, typename TIndex>
	static bool Triangulate(const TArray<UE::Math::TVector<T>>& Pts, const TArray<TIndex>& Idx, UE::Math::TVector<T>& OutN, TArray<TIndex>& OutTri);
	
	// 查找边界环
	static bool FindBoundaryLoops(const TArray<TPair<int64, int64>>& Edges, TArray<TArray<int64>>& OutLoops);
	
	// 共面检测
	static bool ArePointsCoplanar(const TArray<FVector>& Pts, double Tol = KINDA_SMALL_NUMBER);
	
	// 计算最佳拟合平面
	static bool ComputeBestFitPlane(const TArray<FVector>& Pts, FVector& OutOrigin, FVector& OutNormal);
	
	// 计算2D凸包 (Andrew's monotone chain)
	static TArray<int64> ConvexHull2D(const TArray<FVector2D>& Pts);
	
	// 计算3D凸包 (增量算法)
	static bool ConvexHull3D(const TArray<FVector>& InPoints, FConvexHull3DResult& OutResult);

private:
	template<typename T, typename TIndex>
	static bool IsEar(TIndex Idx, const TArray<UE::Math::TVector<T>>& Pts, const TArray<TIndex>& IdxArr, const UE::Math::TVector<T>& N);
	
	template<typename T, typename TIndex>
	static void NewellNormal(const TArray<UE::Math::TVector<T>>& Pts, const TArray<TIndex>& Idx, UE::Math::TVector<T>& OutN);
	
	template<typename T>
	static bool PointInTri(const UE::Math::TVector<T>& P, const UE::Math::TVector<T>& A, const UE::Math::TVector<T>& B, const UE::Math::TVector<T>& C);
};
}
