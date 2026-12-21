#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeDivide.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeDivideParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	FVexKitNodeDivideParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeDivide : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeDivide() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = "Divide"; Icon = TEXT("VexKitEditor.NodeIcons.SOP.divide"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeDivideParameter::StaticStruct(); }
};
