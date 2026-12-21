#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribWrangle.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeAttribWrangleParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass RunOver = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(MultiLine=true)) FString VexExpression;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FVexKit_ChannelVariables ChannelVariables;
	UPROPERTY() FVexKit_Assembly Assembly;
	FVexKitNodeAttribWrangleParameter() { InputCount = 4; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttributeWrangle : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttributeWrangle() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = "AttribWrangle"; Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribwrangle"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribWrangleParameter::StaticStruct(); }
	virtual bool OnParameterChanged(const FPropertyChangedEvent& InEvent, FVexKitDataNode& InNode) override;
};
