#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeCopy.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeCopyParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	int32 TotalNumber = 3;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FTransform Transform = FTransform::Identity;
	FVexKitNodeCopyParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeCopy : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeCopy() : UVexKitNodeBase() { Category = TEXT("Manipulate"); Name = TEXT("Copy"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.copy"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeCopyParameter::StaticStruct(); }
};
