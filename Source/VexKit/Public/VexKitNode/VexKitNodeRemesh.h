#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeRemesh.generated.h"

UENUM(BlueprintType)
enum class EVexKit_RemeshMethod : uint8 { Uniform UMETA(DisplayName = "Uniform"), Adaptive UMETA(DisplayName = "Adaptive") };

USTRUCT(BlueprintType)
struct FVexKitNodeRemeshParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parameter") EVexKit_RemeshMethod RemeshMethod = EVexKit_RemeshMethod::Uniform;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parameter", meta = (ClampMin = 0.001)) double TargetEdgeLength = 10.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Parameter", meta = (ClampMin = 1, ClampMax = 100)) int32 Iterations = 5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Smoothing", meta = (ClampMin = 0.0, ClampMax = 1.0)) double SmoothingStrength = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boundary") bool bPreserveBoundary = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boundary") bool bPreserveHardEdges = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boundary", meta = (ClampMin = 0.0, ClampMax = 180.0, EditCondition = "bPreserveHardEdges")) double HardEdgeAngle = 60.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Output") bool bTriangulate = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Advanced", meta = (ClampMin = 1.0, ClampMax = 10.0)) double MaxEdgeLengthRatio = 4.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Advanced", meta = (ClampMin = 0.01, ClampMax = 1.0)) double MinEdgeLengthRatio = 0.25;
	FVexKitNodeRemeshParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeRemesh : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeRemesh() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Remesh"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.remesh"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeRemeshParameter::StaticStruct(); }
private:
	bool TriangulatePolygons(FVexKit_VexContext& VexContext, const TArray<FVexKit_GroupPatternData>& GroupPatternDatas);
	int32 SplitLongEdges(FVexKit_VexContext& VexContext, double MaxEdgeLength);
	int32 CollapseShortEdges(FVexKit_VexContext& VexContext, double MinEdgeLength, bool bPreserveBoundary);
	int32 FlipEdges(FVexKit_VexContext& VexContext);
	void LaplacianSmooth(FVexKit_VexContext& VexContext, double SmoothingStrength, bool bPreserveBoundary);
	void DetectBoundaryPoints(FVexKit_VexContext& VexContext, TSet<int64>& OutBoundaryPoints);
	void DetectHardEdgePoints(FVexKit_VexContext& VexContext, double HardEdgeAngleDeg, TSet<int64>& OutHardEdgePoints);
	double GetEdgeLength(FVexKit_VexContextInstance& VCI, int64 PtNum0, int64 PtNum1);
	double GetTriangleQuality(const FVector& V0, const FVector& V1, const FVector& V2);
	bool ShouldFlipEdge(FVexKit_VexContextInstance& VCI, int64 PtA, int64 PtB, int64 PtC, int64 PtD);
	FVector ComputeVertexNormal(FVexKit_VexContextInstance& VCI, int64 PtNum);
};
