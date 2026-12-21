#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePolyExtrude.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodePolyExtrudeParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="PolyExtrude")
	float ExtrudeDistance = 1.0f;
	FVexKitNodePolyExtrudeParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePolyExtrude : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodePolyExtrude() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = "PolyExtrude"; Icon = TEXT("VexKitEditor.NodeIcons.SOP.polyextrude"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePolyExtrudeParameter::StaticStruct(); }
};