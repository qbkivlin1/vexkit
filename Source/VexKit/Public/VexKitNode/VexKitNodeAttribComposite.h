#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribComposite.generated.h"

UENUM(BlueprintType)
enum class EVexKit_CompositeOperation : uint8
{
	MEAN UMETA(DisplayName="Mean"),
	MAX UMETA(DisplayName="Max"),
	MIN UMETA(DisplayName="Min"),
	OVER UMETA(DisplayName="Over (A*alpha + B*(1-alpha))"),
	UNDER UMETA(DisplayName="Under (A*(1-alpha) + B*alpha)")
};

USTRUCT(BlueprintType)
struct FVexKitNodeAttribCompositeParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	// Attributes
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes", meta=(ToolTip="Detail attributes to composite, supports wildcards")) FString DetailAttributes;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes", meta=(ToolTip="Primitive attributes to composite")) FString PrimitiveAttributes;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes", meta=(ToolTip="Point attributes to composite")) FString PointAttributes = TEXT("P");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes", meta=(ToolTip="Vertex attributes to composite")) FString VertexAttributes;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes") bool bAllowPAttribute = true;
	// Weights
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weights", meta=(ClampMin=0.0, ClampMax=1.0)) double Blend1 = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weights", meta=(ClampMin=0.0, ClampMax=1.0)) double Blend2 = 0.5;
	// Operators
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Operators") EVexKit_CompositeOperation Operation = EVexKit_CompositeOperation::MEAN;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Operators", meta=(ToolTip="Attribute containing alpha mask")) FString AlphaAttribute;
	FVexKitNodeAttribCompositeParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribComposite : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribComposite() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribComposite"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribcomposite"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribCompositeParameter::StaticStruct(); }
};
