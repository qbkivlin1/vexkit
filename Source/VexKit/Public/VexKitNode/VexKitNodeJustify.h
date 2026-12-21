#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeJustify.generated.h"

UENUM(BlueprintType)
enum class EVexKit_JustifyMode : uint8
{
	Min,      // 对齐到最小值
	Center,   // 对齐到中心
	Max,      // 对齐到最大值
	Origin,   // 对齐到原点
};

// Justify节点：对齐几何体到指定位置
USTRUCT(BlueprintType)
struct FVexKitNodeJustifyParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Justify")
	EVexKit_JustifyMode ModeX = EVexKit_JustifyMode::Center;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Justify")
	EVexKit_JustifyMode ModeY = EVexKit_JustifyMode::Center;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Justify")
	EVexKit_JustifyMode ModeZ = EVexKit_JustifyMode::Min;
	
	// 目标位置
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Justify")
	FVector TargetPosition = FVector::ZeroVector;
	
	FVexKitNodeJustifyParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeJustify : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeJustify() : UVexKitNodeBase() { Category = TEXT("Transform"); Name = TEXT("Justify"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.xform"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeJustifyParameter::StaticStruct(); }
};
