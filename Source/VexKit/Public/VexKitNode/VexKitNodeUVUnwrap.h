#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeUVUnwrap.generated.h"

UENUM(BlueprintType)
enum class EVexKit_UVUnwrapStrategy : uint8 { PER_FACE UMETA(DisplayName = "Per Face"), ISLAND_BASED UMETA(DisplayName = "Island Based") };

UENUM(BlueprintType)
enum class EVexKit_UVUnwrapAlgorithm : uint8 { PLANAR UMETA(DisplayName = "Planar Projection"), EDGE_LENGTH UMETA(DisplayName = "Edge Length"), LSCM UMETA(DisplayName = "LSCM (Conformal)"), ABF UMETA(DisplayName = "ABF (Angle Based)"), ABF_PLUS_PLUS UMETA(DisplayName = "ABF++"), SPECTRAL UMETA(DisplayName = "Spectral Conformal") };

UENUM(BlueprintType)
enum class EVexKit_UVStorageMode : uint8 { VERTEX UMETA(DisplayName = "Vertex (Per-Corner)"), POINT UMETA(DisplayName = "Point (Shared)") };

UENUM(BlueprintType)
enum class EVexKit_SeamDetectionMode : uint8 { NONE UMETA(DisplayName = "None"), AUTO_ANGLE UMETA(DisplayName = "Auto (Angle Threshold)"), ADAPTIVE UMETA(DisplayName = "Adaptive (Auto Threshold)"), FROM_ATTRIBUTE UMETA(DisplayName = "From Attribute") };

UENUM(BlueprintType)
enum class EVexKit_AdaptiveThresholdMethod : uint8 { PERCENTILE UMETA(DisplayName = "Percentile"), MEAN_STDDEV UMETA(DisplayName = "Mean + StdDev"), OTSU UMETA(DisplayName = "Otsu's Method"), KMEANS UMETA(DisplayName = "K-Means Clustering") };

enum class EVexKit_SurfaceType : uint8 { UNKNOWN, DISK, CYLINDER, SPHERE, TORUS, CLOSED_OTHER };

USTRUCT(BlueprintType)
struct FVexKitNodeUVUnwrapParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString UVAttributeName = TEXT("uv");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Algorithm") EVexKit_UVUnwrapStrategy Strategy = EVexKit_UVUnwrapStrategy::ISLAND_BASED;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Algorithm") EVexKit_UVUnwrapAlgorithm Algorithm = EVexKit_UVUnwrapAlgorithm::LSCM;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Algorithm") EVexKit_UVStorageMode StorageMode = EVexKit_UVStorageMode::VERTEX;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Seam", meta=(EditCondition="Strategy==EVexKit_UVUnwrapStrategy::ISLAND_BASED")) EVexKit_SeamDetectionMode SeamDetection = EVexKit_SeamDetectionMode::ADAPTIVE;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Seam", meta=(EditCondition="SeamDetection==EVexKit_SeamDetectionMode::AUTO_ANGLE", ClampMin="0.0", ClampMax="180.0")) double SeamAngleThreshold = 60.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Seam", meta=(EditCondition="SeamDetection==EVexKit_SeamDetectionMode::ADAPTIVE")) EVexKit_AdaptiveThresholdMethod AdaptiveMethod = EVexKit_AdaptiveThresholdMethod::OTSU;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Seam", meta=(EditCondition="SeamDetection==EVexKit_SeamDetectionMode::ADAPTIVE && AdaptiveMethod==EVexKit_AdaptiveThresholdMethod::PERCENTILE", ClampMin="0.0", ClampMax="100.0")) double AdaptivePercentile = 70.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Seam", meta=(EditCondition="SeamDetection==EVexKit_SeamDetectionMode::ADAPTIVE && AdaptiveMethod==EVexKit_AdaptiveThresholdMethod::MEAN_STDDEV", ClampMin="0.0", ClampMax="5.0")) double AdaptiveStdDevMultiplier = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Seam", meta=(EditCondition="SeamDetection==EVexKit_SeamDetectionMode::FROM_ATTRIBUTE")) FString SeamAttributeName = TEXT("seam");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Scale") double Scale = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Scale") bool bNormalizeUVs = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Algorithm", meta=(ClampMin="1", ClampMax="1000")) int32 Iterations = 100;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Algorithm") bool bPinBoundary = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Layout") bool bLayoutAfterUnwrap = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Layout", meta=(EditCondition="bLayoutAfterUnwrap", ClampMin="0.0", ClampMax="0.5")) double LayoutPadding = 0.01;
	FVexKitNodeUVUnwrapParameter() { InputCount = 1; OutputCount = 1; }
};

struct FVexKit_UVIsland
{
	TArray<int64> PrimIndices;
	TArray<int64> PointIndices;
	TMap<int64, FVector> PointPositions;
	TArray<TTuple<int64, int64, int64>> Triangles;
	TArray<FVexKit_Edge> BoundaryEdges;
	TArray<int64> BoundaryPoints;
	TMap<int64, FVector2D> PointUVs;
	TMap<int64, FVector2D> VertexToUV;
	int32 IslandID = -1;
	
	TMap<int64, int32> BuildGlobalToLocalMap() const
	{
		TMap<int64, int32> Map;
		for (int32 I = 0; I < PointIndices.Num(); I++) { Map.Add(PointIndices[I], I); }
		return Map;
	}
	
	TArray<FVector> GetPositionsArray() const
	{
		TArray<FVector> Positions;
		Positions.SetNum(PointIndices.Num());
		for (int32 I = 0; I < PointIndices.Num(); I++)
		{
			const FVector* Pos = PointPositions.Find(PointIndices[I]);
			Positions[I] = Pos ? *Pos : FVector::ZeroVector;
		}
		return Positions;
	}
	
	TArray<FIntVector> GetTrianglesLocal(const TMap<int64, int32>& GlobalToLocal) const
	{
		TArray<FIntVector> LocalTris;
		LocalTris.Reserve(Triangles.Num());
		for (const auto& Tri : Triangles)
		{
			const int32* I0 = GlobalToLocal.Find(Tri.Get<0>());
			const int32* I1 = GlobalToLocal.Find(Tri.Get<1>());
			const int32* I2 = GlobalToLocal.Find(Tri.Get<2>());
			if (I0 && I1 && I2) { LocalTris.Add(FIntVector(*I0, *I1, *I2)); }
		}
		return LocalTris;
	}
	
	TArray<int32> GetBoundaryPointsLocal(const TMap<int64, int32>& GlobalToLocal) const
	{
		TArray<int32> LocalBoundary;
		LocalBoundary.Reserve(BoundaryPoints.Num());
		for (int64 Pt : BoundaryPoints)
		{
			const int32* LocalIdx = GlobalToLocal.Find(Pt);
			if (LocalIdx) { LocalBoundary.Add(*LocalIdx); }
		}
		return LocalBoundary;
	}
	
	void SetUVsFromLocalArray(const TArray<FVector2D>& LocalUVs)
	{
		PointUVs.Empty();
		for (int32 I = 0; I < FMath::Min(PointIndices.Num(), LocalUVs.Num()); I++) { PointUVs.Add(PointIndices[I], LocalUVs[I]); }
	}
};

struct FVexKit_SparseMatrixEntry
{
	int32 Row = 0;
	int32 Col = 0;
	double Value = 0.0;
	FVexKit_SparseMatrixEntry() {}
	FVexKit_SparseMatrixEntry(int32 InRow, int32 InCol, double InValue) : Row(InRow), Col(InCol), Value(InValue) {}
};

class FVexKit_SparseMatrix
{
public:
	int32 NumRows = 0;
	int32 NumCols = 0;
	TArray<FVexKit_SparseMatrixEntry> Entries;
	TMap<int32, TArray<int32>> RowToEntryIndices;
	FVexKit_SparseMatrix() {}
	FVexKit_SparseMatrix(int32 InRows, int32 InCols) : NumRows(InRows), NumCols(InCols) {}
	void AddEntry(int32 Row, int32 Col, double Value) { if (FMath::Abs(Value) > SMALL_NUMBER) { int32 Idx = Entries.Add(FVexKit_SparseMatrixEntry(Row, Col, Value)); RowToEntryIndices.FindOrAdd(Row).Add(Idx); } }
	void Clear() { Entries.Empty(); RowToEntryIndices.Empty(); }
};

struct FVexKit_UVIssueReport
{
	bool bHasIssues = false;
	EVexKit_SurfaceType SurfaceType = EVexKit_SurfaceType::UNKNOWN;
	int32 EulerCharacteristic = 0;
	int32 NumVertices = 0;
	int32 NumEdges = 0;
	int32 NumFaces = 0;
	int32 NumBoundaryEdges = 0;
	int32 NumBoundaryLoops = 0;
	int32 Genus = 0;
	int32 MinSeamsRequired = 0;
	TArray<FString> Issues;
	TArray<FVexKit_Edge> SuggestedSeams;
	bool bIsClosedSurface = false;
	bool bHasNonManifoldGeometry = false;
	FString GetSurfaceTypeName() const
	{
		switch (SurfaceType)
		{
		case EVexKit_SurfaceType::DISK: return TEXT("圆盘/开放曲面");
		case EVexKit_SurfaceType::CYLINDER: return TEXT("圆柱体");
		case EVexKit_SurfaceType::SPHERE: return TEXT("球面");
		case EVexKit_SurfaceType::TORUS: return TEXT("环面");
		case EVexKit_SurfaceType::CLOSED_OTHER: return TEXT("其他闭合曲面");
		default: return TEXT("未知");
		}
	}
};

class FVexKit_SeamDetector
{
public:
	static void DetectSeamsAndBuildIslands(FVexKit_VexContext& VexContext, const FVexKitNodeUVUnwrapParameter& Parameter, TArray<FVexKit_UVIsland>& OutIslands, FString& OutLog);
private:
	static void CollectPrimData(FVexKit_VexContext& VexContext, TArray<int64>& OutAllPrims, TArray<TArray<int64>>& OutPrimPoints, TMap<int64, TArray<int64>>& OutPointToPrims, FString& OutLog);
	static void DetectSeamEdges(FVexKit_VexContext& VexContext, const FVexKitNodeUVUnwrapParameter& Parameter, const TArray<int64>& AllPrims, const TArray<TArray<int64>>& PrimPoints, const TMap<int64, TArray<int64>>& PointToPrims, TSet<FVexKit_Edge>& OutSeamEdges, FString& OutLog);
	static double ComputeAdaptiveThreshold(FVexKit_VexContext& VexContext, const TArray<int64>& AllPrims, const TArray<TArray<int64>>& PrimPoints, const TMap<int64, TArray<int64>>& PointToPrims, const FVexKitNodeUVUnwrapParameter& Parameter, FString& OutLog);
	static double ComputeDihedralAngle(FVexKit_VexContext& VexContext, int64 Prim0, int64 Prim1, const TArray<TArray<int64>>& PrimPoints, const TArray<int64>& AllPrims);
	static double ComputeOtsuThreshold(const TArray<double>& Angles, FString& OutLog);
	static double ComputeKMeansThreshold(const TArray<double>& Angles, FString& OutLog);
	static void SplitSeamPoints(FVexKit_VexContext& VexContext, const TArray<int64>& AllPrims, TArray<TArray<int64>>& InOutPrimPoints, const TSet<FVexKit_Edge>& SeamEdges, FString& OutLog);
	static void BuildIslandsAndCollectData(FVexKit_VexContext& VexContext, const TArray<int64>& AllPrims, const TArray<TArray<int64>>& PrimPoints, TArray<FVexKit_UVIsland>& OutIslands, FString& OutLog);
	static void TriangulateIsland(FVexKit_VexContext& VexContext, FVexKit_UVIsland& Island, const TArray<TArray<int64>>& PrimPoints, const TArray<int64>& AllPrims, FString& OutLog);
	static void FindIslandBoundary(FVexKit_UVIsland& Island, FString& OutLog);
	static void DetectAndFixUVIssues(FVexKit_VexContext& VexContext, const TArray<int64>& AllPrims, const TArray<TArray<int64>>& PrimPoints, TSet<FVexKit_Edge>& InOutSeamEdges, FVexKit_UVIssueReport& OutReport, FString& OutLog);
	static EVexKit_SurfaceType ClassifySurfaceType(int32 EulerCharacteristic, int32 NumBoundaryLoops, int32 Genus, bool bIsClosedSurface);
	static int32 CalculateMinSeams(EVexKit_SurfaceType SurfaceType, int32 Genus);
	static bool HasNonManifoldGeometry(const TMap<FVexKit_Edge, int32>& EdgeCount);
	static int32 CountBoundaryLoops(const TArray<FVexKit_Edge>& BoundaryEdges);
	static void SuggestCylinderSeams(FVexKit_VexContext& VexContext, const TArray<int64>& AllPrims, const TArray<TArray<int64>>& PrimPoints, const TArray<FVexKit_Edge>& InternalEdges, const TSet<FVexKit_Edge>& ExistingSeams, TArray<FVexKit_Edge>& OutSuggestedSeams, FString& OutLog);
	static void SuggestSphereSeams(FVexKit_VexContext& VexContext, const TArray<int64>& AllPrims, const TArray<TArray<int64>>& PrimPoints, const TArray<FVexKit_Edge>& InternalEdges, const TSet<FVexKit_Edge>& ExistingSeams, TArray<FVexKit_Edge>& OutSuggestedSeams, FString& OutLog);
	static void SuggestTorusSeams(FVexKit_VexContext& VexContext, const TArray<int64>& AllPrims, const TArray<TArray<int64>>& PrimPoints, const TArray<FVexKit_Edge>& InternalEdges, const TSet<FVexKit_Edge>& ExistingSeams, TArray<FVexKit_Edge>& OutSuggestedSeams, FString& OutLog);
	static void FindSeamPath(FVexKit_VexContext& VexContext, const TArray<FVexKit_Edge>& CandidateEdges, int64 StartPoint, int64 EndPoint, TArray<FVexKit_Edge>& OutPath, FString& OutLog);
};

class FVexKit_UVComputer
{
public:
	static void ComputeUVs(FVexKit_VexContext& VexContext, const FVexKitNodeUVUnwrapParameter& Parameter, TArray<FVexKit_UVIsland>& Islands, FString& OutLog);
private:
	static void UnwrapPlanar(FVexKit_UVIsland& Island, FString& OutLog);
	static void UnwrapEdgeLength(FVexKit_UVIsland& Island, FString& OutLog);
	static void UnwrapLSCM(FVexKit_UVIsland& Island, const FVexKitNodeUVUnwrapParameter& Parameter, FString& OutLog);
	static void UnwrapABF(FVexKit_UVIsland& Island, const FVexKitNodeUVUnwrapParameter& Parameter, FString& OutLog);
	static void UnwrapABFPlusPlus(FVexKit_UVIsland& Island, const FVexKitNodeUVUnwrapParameter& Parameter, FString& OutLog);
	static void UnwrapSpectral(FVexKit_UVIsland& Island, const FVexKitNodeUVUnwrapParameter& Parameter, FString& OutLog);
	static void LayoutIslands(TArray<FVexKit_UVIsland>& Islands, double Padding, FString& OutLog);
	static void NormalizeUVs(TArray<FVexKit_UVIsland>& Islands, FString& OutLog);
	static void ApplyScale(TArray<FVexKit_UVIsland>& Islands, double Scale, FString& OutLog);
	static void BuildVertexToUVMapping(FVexKit_VexContext& VexContext, TArray<FVexKit_UVIsland>& Islands, FString& OutLog);
	static void ReconstructUVFromAngles(FVexKit_UVIsland& Island, const TArray<double>& Angles, FString& OutLog);
	static bool SolveSparseSystem(const FVexKit_SparseMatrix& A, const TArray<double>& b, TArray<double>& x, int32 MaxIterations, double Tolerance);
	static double ComputeAngle(const FVector& A, const FVector& B, const FVector& C);
	static double ComputeCotangentWeight(const FVector& Pi, const FVector& Pj, const FVector& Pk);
};

UCLASS()
class VEXKIT_API UVexKitNodeUVUnwrap : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeUVUnwrap() : UVexKitNodeBase() { Category = TEXT("UV"); Name = TEXT("UVUnwrap"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.uvunwrap"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeUVUnwrapParameter::StaticStruct(); }
private:
	void WriteUVsToGeometry(FVexKit_VexContext& VexContext, const FVexKitNodeUVUnwrapParameter& Parameter, const TArray<FVexKit_UVIsland>& Islands, FString& OutLog);
};
