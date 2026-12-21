#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeNull.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeNullParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Null")
	FString Label;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Null")
	bool bCacheGeometry = false;
	FVexKitNodeNullParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeNull : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeNull() : UVexKitNodeBase() { Category = TEXT("Utility"); Name = TEXT("Null"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.null"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeNullParameter::StaticStruct(); }
};
