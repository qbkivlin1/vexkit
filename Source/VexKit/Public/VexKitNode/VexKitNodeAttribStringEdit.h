#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribStringEdit.generated.h"

UENUM(BlueprintType)
enum class EVexKit_StringEditOperation : uint8 { SET UMETA(DisplayName="Set"), PREPEND UMETA(DisplayName="Prepend"), APPEND UMETA(DisplayName="Append"), REPLACE UMETA(DisplayName="Replace"), REMOVE UMETA(DisplayName="Remove"), UPPERCASE UMETA(DisplayName="To Uppercase"), LOWERCASE UMETA(DisplayName="To Lowercase"), TRIM UMETA(DisplayName="Trim"), SUBSTRING UMETA(DisplayName="Substring") };

USTRUCT(BlueprintType)
struct FVexKitNodeAttribStringEditParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString AttributeName = TEXT("name");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_StringEditOperation Operation = EVexKit_StringEditOperation::SET;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Value;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Replace", meta=(EditCondition="Operation == EVexKit_StringEditOperation::REPLACE || Operation == EVexKit_StringEditOperation::REMOVE")) FString FindString;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Replace", meta=(EditCondition="Operation == EVexKit_StringEditOperation::REPLACE")) FString ReplaceString;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Substring", meta=(EditCondition="Operation == EVexKit_StringEditOperation::SUBSTRING")) int32 SubstringStart = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Substring", meta=(EditCondition="Operation == EVexKit_StringEditOperation::SUBSTRING")) int32 SubstringLength = -1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bUseElementNumber = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bUseElementNumber", ClampMin=1, ClampMax=10)) int32 NumberPadding = 4;
	FVexKitNodeAttribStringEditParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribStringEdit : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribStringEdit() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribStringEdit"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribstringedit"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribStringEditParameter::StaticStruct(); }
};
