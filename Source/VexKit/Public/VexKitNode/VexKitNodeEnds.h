#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeEnds.generated.h"

UENUM(BlueprintType)
enum class EVexKitEndsMode : uint8
{
	NoChange,  // 不改变
	Open,      // 打开（移除闭合）
	Close,     // 闭合（连接首尾）
	Unroll     // 展开（保持开放但不连接）
};

USTRUCT(BlueprintType)
struct FVexKitNodeEndsParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitEndsMode CloseU = EVexKitEndsMode::NoChange;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bPreserveShape = true;
	
	FVexKitNodeEndsParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeEnds : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeEnds() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Ends"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.ends"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeEndsParameter::StaticStruct(); }
};
