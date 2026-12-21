#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribExpression.generated.h"

USTRUCT(BlueprintType)
struct FVexKit_AttribExpression
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString AttributeName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(MultiLine="true")) FString VEXExpression;
};

USTRUCT(BlueprintType)
struct FVexKitNodeAttribExpressionParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") TArray<FVexKit_AttribExpression> AttributeExpressions;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	FVexKitNodeAttribExpressionParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribExpression : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribExpression() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribExpression"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribexpression"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribExpressionParameter::StaticStruct(); }
};
