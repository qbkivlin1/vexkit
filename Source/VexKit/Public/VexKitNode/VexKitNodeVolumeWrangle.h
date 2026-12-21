#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeWrangle.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeVolumeWrangleParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 仅对指定组内的Volume执行
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	
	// VEX代码
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(MultiLine=true)) FString VexExpression;
	
	// 要写入的Volume模式
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString VolumesToWriteTo = TEXT("*");
	
	// Channel变量
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FVexKit_ChannelVariables ChannelVariables;
	
	// 编译后的Assembly
	UPROPERTY() FVexKit_Assembly Assembly;
	
	FVexKitNodeVolumeWrangleParameter() { InputCount = 4; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeWrangle : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeWrangle() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = "VolumeWrangle"; Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumewrangle"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeWrangleParameter::StaticStruct(); }
	virtual bool OnParameterChanged(const FPropertyChangedEvent& InEvent, FVexKitDataNode& InNode) override;
};
