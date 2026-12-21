#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSubdivide.generated.h"

UENUM(BlueprintType)
enum class EVexKitSubdivideAlgorithm : uint8 { HOUDINI_CATMULL_CLARK UMETA(DisplayName = "Houdini Catmull-Clark"), MANTRA_CATMULL_CLARK UMETA(DisplayName = "Mantra Compatible Catmull-Clark"), OPENSUBDIV_CATMULL_CLARK UMETA(DisplayName = "OpenSubdiv Catmull-Clark"), OPENSUBDIV_LOOP UMETA(DisplayName = "OpenSubdiv Loop"), OPENSUBDIV_BILINEAR UMETA(DisplayName = "OpenSubdiv Bilinear") };
UENUM(BlueprintType)
enum class EVexKitSubdivideCloseCracks : uint8 { DO_NOT_CLOSE UMETA(DisplayName = "Do Not Close"), PULL_CLOSED UMETA(DisplayName = "Pull Cracks Closed"), STITCH_TOGETHER UMETA(DisplayName = "Stitch Cracks Together") };
UENUM(BlueprintType)
enum class EVexKitSubdivideBoundary : uint8 { NO_EDGE_DIVISION UMETA(DisplayName = "No Edge Division"), DIVIDE_EDGES UMETA(DisplayName = "Divide Edges"), TRIANGULATE UMETA(DisplayName = "Triangulate") };

USTRUCT(BlueprintType)
struct FVexKitNodeSubdivideParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Creases;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKitSubdivideAlgorithm Algorithm = EVexKitSubdivideAlgorithm::HOUDINI_CATMULL_CLARK;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="1", ClampMax="10")) int32 Depth = 1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bOverrideCreaseWeightAttribute = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bOverrideCreaseWeightAttribute", EditConditionHides)) double CreaseWeight = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKitSubdivideCloseCracks CloseCracks = EVexKitSubdivideCloseCracks::DO_NOT_CLOSE;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKitSubdivideBoundary Boundary = EVexKitSubdivideBoundary::NO_EDGE_DIVISION;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double Bias = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bRecomputePointNormals = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bSmoothVertexAttributes = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bLinearCreases = false;
	FVexKitNodeSubdivideParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSubdivide : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeSubdivide() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = "Subdivide"; Icon = TEXT("VexKitEditor.NodeIcons.SOP.subdivide"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSubdivideParameter::StaticStruct(); }
};