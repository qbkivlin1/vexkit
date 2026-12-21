#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeError.generated.h"

UENUM(BlueprintType)
enum class EVexKit_ErrorSeverity : uint8
{
	Message,
	Warning,
	Error,
};

// Error节点：输出错误/警告/消息
USTRUCT(BlueprintType)
struct FVexKitNodeErrorParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Error")
	EVexKit_ErrorSeverity Severity = EVexKit_ErrorSeverity::Warning;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Error")
	FString Message = TEXT("Error");
	
	// 是否生成错误（false时跳过）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Error")
	bool bEnable = false;
	
	FVexKitNodeErrorParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeError : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeError() : UVexKitNodeBase() { Category = TEXT("Utility"); Name = TEXT("Error"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.error"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeErrorParameter::StaticStruct(); }
};
