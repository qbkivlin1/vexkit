#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeCenter.generated.h"

UENUM(BlueprintType)
enum class EVexKit_CenterMethod : uint8
{
	BoundingBox,    // 使用包围盒中心
	Centroid,       // 使用质心（点的平均位置）
};

// Center节点：将几何体移动到原点
USTRUCT(BlueprintType)
struct FVexKitNodeCenterParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Center")
	EVexKit_CenterMethod Method = EVexKit_CenterMethod::BoundingBox;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Center")
	bool bCenterX = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Center")
	bool bCenterY = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Center")
	bool bCenterZ = true;
	
	FVexKitNodeCenterParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeCenter : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeCenter() : UVexKitNodeBase() { Category = TEXT("Transform"); Name = TEXT("Center"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.xform"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeCenterParameter::StaticStruct(); }
};
