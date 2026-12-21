#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeEdgeEqualize.generated.h"

UENUM(BlueprintType)
enum class EVexKitEdgeEqualizeMode : uint8 { Average, Minimum, Maximum, Custom };

USTRUCT(BlueprintType)
struct FVexKitNodeEdgeEqualizeParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString EdgeGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitEdgeEqualizeMode TargetLengthMode = EVexKitEdgeEqualizeMode::Average;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="TargetLengthMode==EVexKitEdgeEqualizeMode::Custom", ClampMin="0.001"))
	double CustomTargetLength = 10.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="1", ClampMax="100"))
	int32 Iterations = 10;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0"))
	double RelaxFactor = 0.5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bPreserveBoundary = true;
	FVexKitNodeEdgeEqualizeParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeEdgeEqualize : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeEdgeEqualize() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("EdgeEqualize"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.edgeequalize"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeEdgeEqualizeParameter::StaticStruct(); }
};
