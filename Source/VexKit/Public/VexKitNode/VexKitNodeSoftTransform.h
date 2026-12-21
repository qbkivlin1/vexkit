#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSoftTransform.generated.h"

UENUM(BlueprintType)
enum class EVexKitFalloffType : uint8
{
	Linear,
	Smooth,
	Quadratic,
	Cubic,
	Exponential,
};

USTRUCT(BlueprintType)
struct FVexKitNodeSoftTransformParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SoftTransform")
	FVector Center = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SoftTransform")
	FVector Translation = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SoftTransform")
	FRotator Rotation = FRotator::ZeroRotator;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SoftTransform")
	FVector Scale = FVector::OneVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SoftTransform")
	double InnerRadius = 100.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SoftTransform")
	double OuterRadius = 500.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SoftTransform")
	EVexKitFalloffType FalloffType = EVexKitFalloffType::Smooth;

	FVexKitNodeSoftTransformParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSoftTransform : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeSoftTransform()
	{
		Category = TEXT("Manipulate");
		Name = TEXT("Soft Transform");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.softxform");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSoftTransformParameter::StaticStruct(); }
};
