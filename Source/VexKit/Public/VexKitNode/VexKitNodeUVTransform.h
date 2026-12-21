#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeUVTransform.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeUVTransformParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString UVAttributeName = TEXT("uv");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::VERTEX;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform") FVector2D Translate = FVector2D::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform") double Rotate = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform") FVector2D Scale = FVector2D(1.0, 1.0);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform") FVector2D Pivot = FVector2D(0.5, 0.5);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform") double UniformScale = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform") FVector2D Shear = FVector2D::ZeroVector;
	FVexKitNodeUVTransformParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeUVTransform : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeUVTransform() : UVexKitNodeBase() { Category = TEXT("UV"); Name = TEXT("UVTransform"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.uvtransform"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeUVTransformParameter::StaticStruct(); }
private:
	FVector2D TransformUV(const FVector2D& UV, const FVector2D& Translate, double RotateDegrees, const FVector2D& Scale, double UniformScale, const FVector2D& Shear, const FVector2D& Pivot);
};
