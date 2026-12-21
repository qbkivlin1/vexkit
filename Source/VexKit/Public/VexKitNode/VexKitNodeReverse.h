#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeReverse.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeReverseParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bReverseVertexOrder = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bReverseNormals = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bReverseNormals"))
	FString NormalAttribute = TEXT("N");
	FVexKitNodeReverseParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeReverse : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeReverse() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Reverse"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.reverse"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeReverseParameter::StaticStruct(); }
};
