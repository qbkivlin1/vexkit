#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeTrail.generated.h"

UENUM(BlueprintType)
enum class EVexKit_VolumeTrailAdvection : uint8
{
	Time,     // 按时间长度
	Distance  // 按距离长度
};

// Volume Trail节点 - 沿速度场创建轨迹线
USTRUCT(BlueprintType)
struct FVexKitNodeVolumeTrailParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 第一输入的点组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString PointGroup;
	
	// 速度场Volume名称（支持通配符，如vel.*）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString VelocityVolume = TEXT("vel");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_VolumeTrailAdvection AdvectionMethod = EVexKit_VolumeTrailAdvection::Time;
	
	// 轨迹长度（时间或距离）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double TrailLength = 1.0;
	
	// 步数
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="1"))
	int32 NumberOfSteps = 50;
	
	// 最大步数限制
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="1"))
	int32 MaxSteps = 1000;
	
	// 是否保留原始几何体
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bKeepOriginalGeometry = false;
	
	// 是否可视化速度大小
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Visualization")
	bool bVisualize = true;
	
	// 速度可视化最大值
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Visualization")
	double MaximumSpeed = 100.0;
	
	FVexKitNodeVolumeTrailParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeTrail : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeTrail() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Trail"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumetrail"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeTrailParameter::StaticStruct(); }
};
