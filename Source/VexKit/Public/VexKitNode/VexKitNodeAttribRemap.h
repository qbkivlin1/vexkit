#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribRemap.generated.h"

UENUM(BlueprintType)
enum class EVexKit_RampBasis : uint8 { LINEAR UMETA(DisplayName="Linear"), SMOOTH UMETA(DisplayName="Smooth"), EASEIN UMETA(DisplayName="Ease In"), EASEOUT UMETA(DisplayName="Ease Out"), CONSTANT UMETA(DisplayName="Constant") };

USTRUCT(BlueprintType)
struct FVexKitNodeAttribRemapParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString AttributeName = TEXT("P");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Range") double SourceMin = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Range") double SourceMax = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Range") double DestMin = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Range") double DestMax = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ramp") EVexKit_RampBasis RampBasis = EVexKit_RampBasis::LINEAR;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Range") bool bClamp = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Range") bool bComputeRange = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") int32 Component = -1;
	FVexKitNodeAttribRemapParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribRemap : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribRemap() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribRemap"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribremap"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribRemapParameter::StaticStruct(); }
private:
	double ApplyRamp(double T, EVexKit_RampBasis Basis);
};
