#pragma once
#include "CoreMinimal.h"
#include "UObject/SoftObjectPath.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribFromMap.generated.h"

UENUM(BlueprintType)
enum class EVexKit_UVChannel : uint8 { UV0 UMETA(DisplayName="UV0"), UV1 UMETA(DisplayName="UV1"), UV2 UMETA(DisplayName="UV2"), UV3 UMETA(DisplayName="UV3") };

UENUM(BlueprintType)
enum class EVexKit_MapType : uint8 { COLOR UMETA(DisplayName="Color (RGB)"), ALPHA UMETA(DisplayName="Alpha"), LUMINANCE UMETA(DisplayName="Luminance"), RED UMETA(DisplayName="Red Channel"), GREEN UMETA(DisplayName="Green Channel"), BLUE UMETA(DisplayName="Blue Channel") };

USTRUCT(BlueprintType)
struct FVexKitNodeAttribFromMapParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString AttributeName = TEXT("Cd");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") TSoftObjectPtr<UTexture2D> Texture;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString UVAttribute = TEXT("P");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_UVChannel UVChannel = EVexKit_UVChannel::UV0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_MapType MapType = EVexKit_MapType::COLOR;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double Scale = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double Bias = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	FVexKitNodeAttribFromMapParameter()
	{
		InputCount = 1;
		OutputCount = 1;
		Texture = TSoftObjectPtr<UTexture2D>(FSoftObjectPath(TEXT("/Engine/EngineResources/DefaultTexture.DefaultTexture")));
	}
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribFromMap : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribFromMap() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribFromMap"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribfrommap"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribFromMapParameter::StaticStruct(); }
};
