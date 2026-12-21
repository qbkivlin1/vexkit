#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePoint.generated.h"

// Point节点：创建单个点
USTRUCT(BlueprintType)
struct FVexKitNodePointParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Point")
	FVector Position = FVector::ZeroVector;
	
	FVexKitNodePointParameter() { InputCount = 0; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePoint : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodePoint() : UVexKitNodeBase() { Category = TEXT("Primitive"); Name = TEXT("Point"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.add"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePointParameter::StaticStruct(); }
};
