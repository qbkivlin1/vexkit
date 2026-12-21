#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeStamp.generated.h"

UENUM(BlueprintType)
enum class EVexKit_VolumeStampMode : uint8
{
	Replace,  // 替换
	Add,      // 加法
	Max,      // 取最大
	Min,      // 取最小
	Multiply  // 乘法
};

USTRUCT(BlueprintType)
struct FVexKitNodeVolumeStampParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_VolumeStampMode StampMode = EVexKit_VolumeStampMode::Max;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double StampValue = 1.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double FalloffDistance = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString SourceGroup;
	
	FVexKitNodeVolumeStampParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeStamp : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeStamp() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Stamp"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumestamp"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeStampParameter::StaticStruct(); }
};
