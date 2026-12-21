#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribRename.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeAttribRenameParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString OriginalName = TEXT("P");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString NewName = TEXT("P_renamed");
	FVexKitNodeAttribRenameParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribRename : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribRename() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribRename"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribswap"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribRenameParameter::StaticStruct(); }
};
