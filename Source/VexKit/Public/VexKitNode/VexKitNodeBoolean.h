// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeBoolean.generated.h"

/**
 * Boolean Operation Type - 布尔运算类型
 */
UENUM(BlueprintType)
enum class EVexKit_BooleanOperation : uint8
{
	Union UMETA(DisplayName = "Union (A ∪ B)"),           // 并集
	Intersect UMETA(DisplayName = "Intersect (A ∩ B)"),  // 交集
	Subtract UMETA(DisplayName = "Subtract (A - B)"),    // A减B
	Shatter UMETA(DisplayName = "Shatter"),              // 打碎（保留所有片段）
};

/**
 * Boolean 节点参数
 * 基于论文 "Interactive and Robust Mesh Booleans" (Cherchi et al., 2022)
 */
USTRUCT(BlueprintType)
struct FVexKitNodeBooleanParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	FVexKitNodeBooleanParameter()
	{
		InputCount = 2;
		OutputCount = 1;
		Operation = EVexKit_BooleanOperation::Union;
		bTriangulateOutput = true;
		bDetectOnlyIntersection = false;
		ToleranceDigits = 10;
	}

	/** Boolean Operation - 布尔运算类型 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parameter")
	EVexKit_BooleanOperation Operation;

	/** Triangulate Output - 是否三角化输出 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Output")
	bool bTriangulateOutput;

	/** Detect Only Intersection - 仅检测相交（不执行布尔运算） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Advanced")
	bool bDetectOnlyIntersection;

	/** Tolerance Digits - 有效位数（10 = 1e-10，6 = 1e-6） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Advanced", meta = (ClampMin = "1", ClampMax = "15"))
	int32 ToleranceDigits;
	
	/** 获取实际的Tolerance值 */
	double GetTolerance() const { return FMath::Pow(10.0, -static_cast<double>(ToleranceDigits)); }
};

/**
 * 三角形结构 - 用于布尔运算
 */
struct FVexKit_BoolTriangle
{
	int64 PrimIndex = -1;              // 三角化后的primitive索引
	int64 OriginalPrimIndex = -1;      // 三角化前的原始primitive索引（用于保留属性）
	int64 PointIndices[3] = {-1,-1,-1}; // 三个顶点索引
	FVector Vertices[3];               // 三个顶点位置
	FVector Normal;                    // 面法线
	int32 MeshId = 0;                  // 所属网格ID (0=B, 1=A)
	int64 OriginalTriIndex = -1;       // 原始三角形索引（切割前）
	
	void GetAABB(FVector& OutMin, FVector& OutMax) const
	{
		OutMin = OutMax = Vertices[0];
		for (int32 i = 1; i < 3; ++i)
		{
			OutMin = OutMin.ComponentMin(Vertices[i]);
			OutMax = OutMax.ComponentMax(Vertices[i]);
		}
	}
	
	void ComputeNormal()
	{
		Normal = FVector::CrossProduct(Vertices[1] - Vertices[0], Vertices[2] - Vertices[0]).GetSafeNormal();
	}
	
	double GetArea() const
	{
		return 0.5 * FVector::CrossProduct(Vertices[1] - Vertices[0], Vertices[2] - Vertices[0]).Size();
	}
	
	FVector GetCentroid() const { return (Vertices[0] + Vertices[1] + Vertices[2]) / 3.0; }
};

/**
 * 三角形分类结果枚举 - 相对于另一个网格的位置
 */
enum class EVexKit_TriangleClassification : uint8
{
	Outside = 0,   // 在另一个网格外部
	Inside = 1,    // 在另一个网格内部
	Boundary = 2   // 在边界上
};

/**
 * 交集类型枚举
 */
enum class EVexKit_IntersectionType : uint8
{
	None,      // 无交集
	Point,     // 点接触
	Segment,   // 线段相交
	Coplanar   // 共面
};

/**
 * 交集结构 - 存储精确的交点信息
 */
struct FVexKit_IntersectionSegment
{
	EVexKit_IntersectionType Type = EVexKit_IntersectionType::None;
	int64 TriA = -1;
	int64 TriB = -1;
	FVector Point;                    // Point类型
	FVector Start, End;               // Segment类型
	int32 EdgeIndexA[2] = {-1, -1};   // 边索引
	int32 EdgeIndexB[2] = {-1, -1};
	TArray<FVector> CoplanarPolygon;  // Coplanar类型
};

/**
 * 约束边结构 - 用于CDT
 */
struct FVexKit_ConstraintEdge
{
	int32 P0 = -1;
	int32 P1 = -1;
	
	FVexKit_ConstraintEdge() = default;
	FVexKit_ConstraintEdge(int32 InP0, int32 InP1) : P0(FMath::Min(InP0, InP1)), P1(FMath::Max(InP0, InP1)) {}
	
	bool operator==(const FVexKit_ConstraintEdge& Other) const { return P0 == Other.P0 && P1 == Other.P1; }
	friend uint32 GetTypeHash(const FVexKit_ConstraintEdge& E) { return HashCombine(GetTypeHash(E.P0), GetTypeHash(E.P1)); }
};

/**
 * BVH节点结构
 */
struct FVexKit_BVHNode
{
	FVector BoundsMin, BoundsMax;
	int32 LeftChild = -1;
	int32 RightChild = -1;
	TArray<int64> TriangleIndices;
	
	bool IsLeaf() const { return LeftChild == -1 && RightChild == -1; }
	
	bool Intersects(const FVector& OtherMin, const FVector& OtherMax, double Epsilon = 1e-6) const
	{
		return !(OtherMax.X < BoundsMin.X - Epsilon || OtherMin.X > BoundsMax.X + Epsilon ||
				 OtherMax.Y < BoundsMin.Y - Epsilon || OtherMin.Y > BoundsMax.Y + Epsilon ||
				 OtherMax.Z < BoundsMin.Z - Epsilon || OtherMin.Z > BoundsMax.Z + Epsilon);
	}
};

/**
 * 点索引结构 - 用于精确点合并
 */
struct FVexKit_PointKey
{
	int64 X = 0, Y = 0, Z = 0;
	
	FVexKit_PointKey() = default;
	FVexKit_PointKey(const FVector& P, double InvTolerance)
		: X(static_cast<int64>(FMath::RoundToDouble(P.X * InvTolerance)))
		, Y(static_cast<int64>(FMath::RoundToDouble(P.Y * InvTolerance)))
		, Z(static_cast<int64>(FMath::RoundToDouble(P.Z * InvTolerance)))
	{}
	
	bool operator==(const FVexKit_PointKey& Other) const { return X == Other.X && Y == Other.Y && Z == Other.Z; }
	friend uint32 GetTypeHash(const FVexKit_PointKey& K) { return HashCombine(HashCombine(GetTypeHash(K.X), GetTypeHash(K.Y)), GetTypeHash(K.Z)); }
};

/**
 * Boolean Node - 网格布尔运算节点
 * 
 * 算法流程：
 * 1. 构建两个输入网格的 BVH
 * 2. 使用 BVH 检测潜在相交的三角形对
 * 3. 精确计算三角形-三角形交线
 * 4. 使用约束 Delaunay 三角化沿交线切割三角形
 * 5. 使用 Winding Number 分类面片
 * 6. 根据布尔操作类型提取结果
 */
UCLASS()
class VEXKIT_API UVexKitNodeBoolean : public UVexKitNodeBase
{
	GENERATED_BODY()

public:
	UVexKitNodeBoolean() : UVexKitNodeBase()
	{
		Category = TEXT("Polygon");
		Name = TEXT("Boolean");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.boolean");
	}

	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeBooleanParameter::StaticStruct(); }

private:
	// ========== 几何预处理 ==========
	bool TriangulateGeometry(FVexKit_VexContext& VexContext);
	bool CollectTriangles(FVexKit_VexContext& VexContext, TArray<FVexKit_BoolTriangle>& OutA, TArray<FVexKit_BoolTriangle>& OutB);

	// ========== BVH ==========
	void BuildBVH(const TArray<FVexKit_BoolTriangle>& Triangles, TArray<FVexKit_BVHNode>& OutBVH);
	int32 BuildBVHRecursive(const TArray<FVexKit_BoolTriangle>& Triangles, TArray<int64>& Indices, int32 Start, int32 End, TArray<FVexKit_BVHNode>& OutBVH);
	void QueryBVH(const TArray<FVexKit_BVHNode>& BVH, const FVector& Min, const FVector& Max, TArray<int64>& Out);
	void QueryBVHRecursive(const TArray<FVexKit_BVHNode>& BVH, int32 Node, const FVector& Min, const FVector& Max, TArray<int64>& Out);

	// ========== 相交检测 ==========
	bool TriangleTriangleIntersection(const FVexKit_BoolTriangle& A, const FVexKit_BoolTriangle& B, FVexKit_IntersectionSegment& Out, double Tol);
	bool ComputeCoplanarIntersection(const FVexKit_BoolTriangle& A, const FVexKit_BoolTriangle& B, FVexKit_IntersectionSegment& Out, double Tol);
	bool TrianglePlaneIntersection(const FVexKit_BoolTriangle& Tri, const FVector& PlaneP, const FVector& PlaneN, FVector& P0, FVector& P1, int32& E0, int32& E1, double Tol);

	// ========== 精确谓词 ==========
	double Orient3D(const FVector& A, const FVector& B, const FVector& C, const FVector& D) const;
	double Orient2D(const FVector2D& A, const FVector2D& B, const FVector2D& C) const;
	double InCircle(const FVector2D& A, const FVector2D& B, const FVector2D& C, const FVector2D& D) const;

	// ========== CDT ==========
	void CutTrianglesWithCDT(TArray<FVexKit_BoolTriangle>& Triangles, const TArray<FVexKit_IntersectionSegment>& Intersections, double Tol);
	void ConstrainedDelaunayTriangulation(const FVexKit_BoolTriangle& Tri, const TArray<FVector>& Points, const TArray<FVexKit_ConstraintEdge>& Edges, TArray<FVexKit_BoolTriangle>& Out, double Tol);
	void BowyerWatsonTriangulation(const TArray<FVector2D>& Points, TArray<TArray<int32>>& OutTris);
	void InsertConstraintEdge(TArray<TArray<int32>>& Tris, const TArray<FVector2D>& Points, int32 P0, int32 P1);
	bool EdgeExistsInTriangulation(const TArray<TArray<int32>>& Tris, int32 P0, int32 P1) const;
	void FlipEdgeToSatisfyConstraint(TArray<TArray<int32>>& Tris, const TArray<FVector2D>& Points, int32 P0, int32 P1);

	// ========== 分类与提取 ==========
	static double ComputeWindingNumber(const FVector& Point, const TArray<FVexKit_BoolTriangle>& Triangles, int32 MeshId);
	static double TriangleSolidAngle(const FVector& Point, const FVexKit_BoolTriangle& Tri);
	void ClassifyTriangles(TArray<FVexKit_BoolTriangle>& A, TArray<FVexKit_BoolTriangle>& B, const TArray<FVexKit_BoolTriangle>& OrigA, const TArray<FVexKit_BoolTriangle>& OrigB, TArray<EVexKit_TriangleClassification>& ClassA, TArray<EVexKit_TriangleClassification>& ClassB, double Tol);
	void ExtractResult(const TArray<FVexKit_BoolTriangle>& A, const TArray<FVexKit_BoolTriangle>& B, const TArray<EVexKit_TriangleClassification>& ClassA, const TArray<EVexKit_TriangleClassification>& ClassB, EVexKit_BooleanOperation Op, TArray<FVexKit_BoolTriangle>& Out);
	void WriteResultToGeometry(FVexKit_VexContext& Ctx, const FVexKit_Geo& OriginalGeo, const TArray<FVexKit_BoolTriangle>& OrigA, const TArray<FVexKit_BoolTriangle>& OrigB, const TArray<FVexKit_BoolTriangle>& Result, double Tol);

	// ========== 辅助函数 ==========
	FVector2D ProjectTo2D(const FVector& P, const FVector& O, const FVector& U, const FVector& V) const;
	FVector UnprojectFrom2D(const FVector2D& P, const FVector& O, const FVector& U, const FVector& V) const;
	bool SegmentIntersection2D(const FVector2D& A0, const FVector2D& A1, const FVector2D& B0, const FVector2D& B1, FVector2D& Out) const;
	bool LineIntersection2D(const FVector2D& A0, const FVector2D& A1, const FVector2D& B0, const FVector2D& B1, FVector2D& Out) const;
	bool IsValidTriangle(const TArray<int32>& Tri, const TArray<FVector2D>& Points) const;
};
