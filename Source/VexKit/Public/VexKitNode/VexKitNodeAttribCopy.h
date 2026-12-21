#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribCopy.generated.h"

UENUM(BlueprintType)
enum class EVexKit_AttribCopyMatchMode : uint8
{
	NONE UMETA(DisplayName="None (By Order)"),
	BY_VALUES UMETA(DisplayName="By Values"),
	TO_ELEMENT UMETA(DisplayName="To Element")
};

USTRUCT(BlueprintType)
struct FVexKitNodeAttribCopyParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	// Groups
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups") FString SourceGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups") FString DestinationGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups") EVexKit_AttributeClass GroupType = EVexKit_AttributeClass::POINT;
	// Match
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Match") EVexKit_AttribCopyMatchMode MatchMode = EVexKit_AttribCopyMatchMode::NONE;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Match", meta=(EditCondition="MatchMode!=EVexKit_AttribCopyMatchMode::NONE", EditConditionHides)) FString AttributeToMatch = TEXT("id");
	// Attributes
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes", meta=(ToolTip="Attributes to copy, supports wildcards")) FString AttributeName = TEXT("*");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes") bool bAllowPAttribute = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes") bool bUseNewName = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes", meta=(EditCondition="bUseNewName", EditConditionHides)) FString NewName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes") bool bCopyData = true;
	FVexKitNodeAttribCopyParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribCopy : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribCopy() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribCopy"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribcopy"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribCopyParameter::StaticStruct(); }
};
