#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePointGenerate.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodePointGenerateParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0"))
	int32 NumberOfPoints = 100;
	FVexKitNodePointGenerateParameter() { InputCount = 0; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePointGenerate : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodePointGenerate() : UVexKitNodeBase() { Category = TEXT("Particle"); Name = TEXT("PointGenerate"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.pointgenerate"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePointGenerateParameter::StaticStruct(); }
};
