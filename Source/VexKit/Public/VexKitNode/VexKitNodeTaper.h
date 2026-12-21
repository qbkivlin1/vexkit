#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeTaper.generated.h"

UENUM(BlueprintType)
enum class EVexKitTaperAxis : uint8 { X UMETA(DisplayName = "X"), Y UMETA(DisplayName = "Y"), Z UMETA(DisplayName = "Z") };

USTRUCT(BlueprintType)
struct FVexKitNodeTaperParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKitTaperAxis Axis = EVexKitTaperAxis::Z;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double Start = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double End = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double StartScale = 1.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double EndScale = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double Curvature = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bNormalize = true;
	FVexKitNodeTaperParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeTaper : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeTaper()
	{
		Category = TEXT("Manipulate");
		Name = TEXT("Taper");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.twist");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeTaperParameter::StaticStruct(); }
};
