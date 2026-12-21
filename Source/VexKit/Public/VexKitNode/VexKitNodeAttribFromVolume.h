#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribFromVolume.generated.h"

UENUM(BlueprintType)
enum class EVexKit_VolumeSampleMode : uint8 { NEAREST UMETA(DisplayName="Nearest"), LINEAR UMETA(DisplayName="Linear"), CUBIC UMETA(DisplayName="Cubic") };

USTRUCT(BlueprintType)
struct FVexKitNodeAttribFromVolumeParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString AttributeName = TEXT("density");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") int64 VolumePrimitive = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_VolumeSampleMode SampleMode = EVexKit_VolumeSampleMode::LINEAR;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString PositionAttribute = TEXT("P");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double Scale = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double Bias = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bClampToRange = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double MinValue = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double MaxValue = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	FVexKitNodeAttribFromVolumeParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribFromVolume : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribFromVolume() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribFromVolume"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribfromvolume"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribFromVolumeParameter::StaticStruct(); }
};
