#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeXform.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeXformParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform")
	FVector Translate = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform")
	FRotator Rotate = FRotator::ZeroRotator;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform")
	FVector Scale = FVector::OneVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform")
	bool bUniformScale = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Transform")
	FVector Pivot = FVector::ZeroVector;

	FVexKitNodeXformParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeXform : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeXform()
	{
		Category = TEXT("Manipulate");
		Name = TEXT("Transform");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.xform");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeXformParameter::StaticStruct(); }
};