#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeEnumerate.generated.h"

UENUM(BlueprintType)
enum class EVexKit_EnumerateTarget : uint8
{
	Points,
	Primitives,
	Vertices,
};

// Enumerate节点：给元素添加索引属性
USTRUCT(BlueprintType)
struct FVexKitNodeEnumerateParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enumerate")
	EVexKit_EnumerateTarget Target = EVexKit_EnumerateTarget::Points;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enumerate")
	FString Group;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enumerate")
	FString AttributeName = TEXT("index");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enumerate")
	int64 StartValue = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Enumerate")
	int64 Increment = 1;
	
	FVexKitNodeEnumerateParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeEnumerate : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeEnumerate() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("Enumerate"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.enumerate"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeEnumerateParameter::StaticStruct(); }
};
