#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeFromAttrib.generated.h"

UENUM(BlueprintType)
enum class EVexKit_VolumeFromAttribCalc : uint8
{
	Copy,     // D = B
	Add,      // D = A + B
	Subtract, // D = A - B
	Multiply, // D = A * B
	Maximum,  // D = max(A, B)
	Minimum   // D = min(A, B)
};

USTRUCT(BlueprintType)
struct FVexKitNodeVolumeFromAttribParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 第一个输入中要写入的Volume组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString VolumeGroup;
	
	// 第二个输入中要读取的点组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString PointGroup;
	
	// 要复制的点属性名称(留空则使用1.0)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Attribute;
	
	// 计算方式
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_VolumeFromAttribCalc Calculation = EVexKit_VolumeFromAttribCalc::Add;
	
	// 累加模式(保持总量)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bAccumulated = true;
	
	// 外推模式(填充空洞)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bExtrapolated = false;
	
	// 最大外推距离(体素单位)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bExtrapolated"))
	int32 MaxExtrapCells = 3;
	
	// 带宽(增加点的有效半径,体素单位)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double Bandwidth = 1.0;
	
	// 源值缩放
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double SourceScale = 1.0;
	
	// 按体素体积缩放
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bScaleByVoxelVolume = false;
	
	FVexKitNodeVolumeFromAttribParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeFromAttrib : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeFromAttrib() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume From Attrib"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumefromattrib"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeFromAttribParameter::StaticStruct(); }
};
