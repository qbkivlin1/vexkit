#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSmooth.generated.h"

UENUM(BlueprintType)
enum class EVexKitSmoothMethod : uint8 { UNIFORM UMETA(DisplayName = "Uniform"), SCALE_DOMINANT UMETA(DisplayName = "Scale-Dominant"), CURVATURE_DOMINANT UMETA(DisplayName = "Curvature-Dominant") };
UENUM(BlueprintType)
enum class EVexKitSmoothConstrainedBoundary : uint8 { NONE UMETA(DisplayName = "None"), UNSHARED_EDGES UMETA(DisplayName = "Unshared Edges"), GROUP_BOUNDARY UMETA(DisplayName = "Group Boundary") };

USTRUCT(BlueprintType)
struct FVexKitNodeSmoothParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKitSmoothConstrainedBoundary ConstrainedBoundary = EVexKitSmoothConstrainedBoundary::NONE;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString ConstrainedPoints;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Attributes = TEXT("P");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bUseWeightAttribute = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bUseWeightAttribute", EditConditionHides)) FString WeightAttribute = TEXT("weight");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKitSmoothMethod Method = EVexKitSmoothMethod::UNIFORM;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0")) double Strength = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="1", ClampMax="5")) int32 FilterQuality = 3;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bRecomputeAffectedNormals = true;
	FVexKitNodeSmoothParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSmooth : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeSmooth() : UVexKitNodeBase() { Category = TEXT("Manipulate"); Name = TEXT("Smooth"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.smooth"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSmoothParameter::StaticStruct(); }
};
