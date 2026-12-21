#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeClean.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeCleanParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bRemoveDegeneratePrimitives = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", EditCondition="bRemoveDegeneratePrimitives"))
	double DegenerateAreaThreshold = 0.0001;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bRemoveUnusedPoints = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bRemoveDuplicatePoints = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", EditCondition="bRemoveDuplicatePoints"))
	double DuplicateDistance = 0.001;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bRemoveNaNPoints = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bFixWinding = false;
	FVexKitNodeCleanParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeClean : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeClean() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Clean"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.clean"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeCleanParameter::StaticStruct(); }
};
