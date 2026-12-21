#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeVolumeBreak.generated.h"

UENUM(BlueprintType)
enum class EVexKit_VolumeBreakKeep : uint8
{
	Inside,  // 保留内部
	Outside, // 保留外部
	All      // 保留全部
};

UENUM(BlueprintType)
enum class EVexKit_VolumeBreakClose : uint8
{
	None,    // 不封闭
	Flat,    // 平面封闭
	Pyramid  // 金字塔封闭
};

USTRUCT(BlueprintType)
struct FVexKitNodeVolumeBreakParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 保留几何体
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_VolumeBreakKeep GeometryToKeep = EVexKit_VolumeBreakKeep::Inside;
	
	// 封闭几何体
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKit_VolumeBreakClose ClosingGeometry = EVexKit_VolumeBreakClose::None;
	
	// 闭合多边形
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bClosePolygons = true;
	
	// 吸附容差
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double SnappingTolerance = 0.001;
	
	// 创建组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups")
	bool bCreateGroups = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups", meta=(EditCondition="bCreateGroups"))
	FString InsideGroup = TEXT("inside");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups", meta=(EditCondition="bCreateGroups"))
	FString OutsideGroup = TEXT("outside");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups", meta=(EditCondition="bCreateGroups"))
	FString ClosureGroup = TEXT("closure");
	
	FVexKitNodeVolumeBreakParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeVolumeBreak : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeVolumeBreak() : UVexKitNodeBase() { Category = TEXT("Volume"); Name = TEXT("Volume Break"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.volumebreak"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeVolumeBreakParameter::StaticStruct(); }
};
