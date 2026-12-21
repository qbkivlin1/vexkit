#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeWindingNumber.generated.h"



USTRUCT(BlueprintType)
struct FVexKitNodeWindingNumberParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	FVexKitNodeWindingNumberParameter()
	{
		InputCount = 1;
		OutputCount = 1;
	}

	/** 全局属性名称 - 用于存储winding number计算结果的属性名 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WindingNumber")
	FString AttributeName = TEXT("WindingNumber");
	
	/** 中心点 - 用于winding number计算的参考中心点，默认为原点 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WindingNumber")
	FVector CenterPoint = FVector::ZeroVector;
};

UCLASS()
class VEXKIT_API UVexKitNodeWindingNumber : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeWindingNumber()
		:UVexKitNodeBase()
	{
		Category = TEXT("Utility");
		Name = "WindingNumber";
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.windingnumber");
	};
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeWindingNumberParameter::StaticStruct(); };
};