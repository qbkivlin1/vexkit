#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribSwap.generated.h"

UENUM(BlueprintType)
enum class EVexKit_AttribSwapMethod : uint8 { SWAP UMETA(DisplayName="Swap"), COPY UMETA(DisplayName="Copy"), MOVE UMETA(DisplayName="Move") };

USTRUCT(BlueprintType)
struct FVexKitNodeAttribSwapParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bEnable = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttribSwapMethod Method = EVexKit_AttribSwapMethod::SWAP;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString SourceAttribute = TEXT("P");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString DestinationAttribute = TEXT("P");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bTypeCast = false;
	FVexKitNodeAttribSwapParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribSwap : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribSwap() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribSwap"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribswap"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribSwapParameter::StaticStruct(); }
};
