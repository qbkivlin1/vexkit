#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeTriangulate2D.generated.h"

UENUM(BlueprintType)
enum class EVexKitTriangulate2DPositions : uint8 { FIT_PLANE UMETA(DisplayName = "Fit Plane"), SELECT_PROJECTION_PLANE UMETA(DisplayName = "Select Projection Plane"), USE_ATTRIBUTE UMETA(DisplayName = "Use Attribute") };
UENUM(BlueprintType)
enum class EVexKitTriangulate2DTriangleSizes : uint8 { UNRESTRICTED UMETA(DisplayName = "Unrestricted"), CAP_MAXIMUM_AREA UMETA(DisplayName = "Cap Maximum Area"), SET_TARGET_EDGE_LENGTH UMETA(DisplayName = "Set Target Edge Length") };

USTRUCT(BlueprintType)
struct FVexKitNodeTriangulate2DParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString PointGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="2D Positions") EVexKitTriangulate2DPositions Positions2D = EVexKitTriangulate2DPositions::FIT_PLANE;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="2D Positions", meta=(EditCondition="Positions2D==EVexKitTriangulate2DPositions::USE_ATTRIBUTE", EditConditionHides)) FString AttributeName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="2D Positions", meta=(EditCondition="Positions2D==EVexKitTriangulate2DPositions::SELECT_PROJECTION_PLANE", EditConditionHides)) FVector Origin = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="2D Positions", meta=(EditCondition="Positions2D==EVexKitTriangulate2DPositions::SELECT_PROJECTION_PLANE", EditConditionHides)) FVector Direction = FVector(0, 0, 1);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Constraints") FString Edges;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Constraints") FString Polygons;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Constraints") bool bIgnorePolygonBridgeEdges = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Outside Removal") bool bFloodFromConvexHullBoundary = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Outside Removal") bool bRemoveOutsideOfConstraintPolygons = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Refinement") bool bRefine = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Refinement", meta=(EditCondition="bRefine", EditConditionHides, ClampMin="0.0", ClampMax="180.0")) double MinimumAngle = 20.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Refinement", meta=(EditCondition="bRefine", EditConditionHides)) EVexKitTriangulate2DTriangleSizes TriangleSizes = EVexKitTriangulate2DTriangleSizes::UNRESTRICTED;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Refinement", meta=(EditCondition="bRefine && TriangleSizes==EVexKitTriangulate2DTriangleSizes::CAP_MAXIMUM_AREA", EditConditionHides)) double MaximumArea = 0.1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Refinement", meta=(EditCondition="bRefine && TriangleSizes==EVexKitTriangulate2DTriangleSizes::SET_TARGET_EDGE_LENGTH", EditConditionHides)) double TargetEdgeLength = 0.1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Refinement", meta=(EditCondition="bRefine", EditConditionHides)) int32 MaximumNewPoints = 10000;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output Geometry") bool bRestoreOriginalPointPositions = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output Geometry") bool bKeepPrimitives = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output Geometry") bool bRecomputePointNormals = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output Geometry") bool bRemoveUnusedPoints = true;
	FVexKitNodeTriangulate2DParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeTriangulate2D : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeTriangulate2D() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Triangulate 2D"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.triangulate2d"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeTriangulate2DParameter::StaticStruct(); }
};
