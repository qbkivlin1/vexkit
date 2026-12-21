#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVoronoiFracture.generated.h"

UENUM(BlueprintType)
enum class EVexKit_VoronoiTriangulation : uint8
{
	Auto UMETA(DisplayName = "Auto"),
	Triangulation2D UMETA(DisplayName = "2D"),
	Triangulation3D UMETA(DisplayName = "3D")
};

UENUM(BlueprintType)
enum class EVexKit_VoronoiNormalMode : uint8
{
	Preserve UMETA(DisplayName = "Preserve Existing"),
	Recompute UMETA(DisplayName = "Recompute"),
	None UMETA(DisplayName = "Do Not Compute")
};

USTRUCT(BlueprintType)
struct FVexKitNodeVoronoiFractureParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	// Pieces
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pieces")
	bool bCreateInteriorSurfaces = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pieces")
	FString PiecePrefix = TEXT("piece");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pieces")
	bool bComputeInteriorNormals = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pieces", meta=(ClampMin="0.0", ClampMax="180.0"))
	double InteriorCuspAngle = 60.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Pieces")
	EVexKit_VoronoiNormalMode ExteriorNormals = EVexKit_VoronoiNormalMode::Preserve;
	
	// Output Attributes
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output")
	FString PrimitivePieceAttrib = TEXT("piece");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output")
	FString InteriorGroup = TEXT("inside");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output")
	FString ExteriorGroup = TEXT("outside");
	
	// Cut
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cut")
	EVexKit_VoronoiTriangulation Triangulation = EVexKit_VoronoiTriangulation::Auto;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cut")
	bool bConnectivityPartition = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cut")
	double CutPlaneOffset = 0.0;
	
	FVexKitNodeVoronoiFractureParameter() { InputCount = 2; OutputCount = 2; }
};

// Voronoi单元格
struct FVexKit_VoronoiCell
{
	int64 CellPointIndex = -1;
	FVector CellCenter;
	TArray<FVector> Vertices;
	TArray<TArray<int32>> Faces; // 每个面的顶点索引
	TArray<int64> NeighborCells;
};

UCLASS()
class VEXKIT_API UVexKitNodeVoronoiFracture : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVoronoiFracture() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Voronoi Fracture"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.voronoifracture"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVoronoiFractureParameter::StaticStruct(); }
private:
	void ComputeVoronoiCells(const TArray<FVector>& CellPoints, const FVector& BoundsMin, const FVector& BoundsMax, TArray<FVexKit_VoronoiCell>& OutCells);
	void ClipCellByPlane(FVexKit_VoronoiCell& Cell, const FVector& PlanePoint, const FVector& PlaneNormal);
	FVexKit_Geo CreateAllCellsGeo(const TArray<FVexKit_VoronoiCell>& Cells);
	FVexKit_Geo CreateCellGeo(const FVexKit_VoronoiCell& Cell);
	bool CookBooleanIntersect(const FVexKit_Geo& GeoA, const FVexKit_Geo& GeoB, FVexKit_Geo& OutGeo, FString& Log);
};
