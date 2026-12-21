#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePolyReduce.generated.h"

UENUM(BlueprintType)
enum class EVexKitPolyReduceTarget : uint8
{
	PercentPolygons,    // 按多边形百分比
	PercentPoints,      // 按点百分比
	NumberPolygons,     // 固定多边形数量
	NumberPoints        // 固定点数量
};

USTRUCT(BlueprintType)
struct FVexKitNodePolyReduceParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Reduction")
	EVexKitPolyReduceTarget Target = EVexKitPolyReduceTarget::PercentPolygons;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Reduction", meta=(ClampMin="0.0", ClampMax="100.0", EditCondition="Target==EVexKitPolyReduceTarget::PercentPolygons||Target==EVexKitPolyReduceTarget::PercentPoints"))
	double PercentToKeep = 50.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Reduction", meta=(ClampMin="1", EditCondition="Target==EVexKitPolyReduceTarget::NumberPolygons||Target==EVexKitPolyReduceTarget::NumberPoints"))
	int32 NumberToKeep = 100;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output")
	bool bPreserveQuads = false;  // 保留四边形拓扑
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output", meta=(ClampMin="0.0", ClampMax="1.0"))
	double EqualizeLengths = 0.0;  // 控制边长均衡度
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Features")
	FString HardEdges;  // 绝对不移动的边组
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Features")
	FString HardPoints;  // 绝对不移动的点组
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Features")
	bool bPreserveBoundary = true;  // 保留边界
	
	FVexKitNodePolyReduceParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePolyReduce : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodePolyReduce() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("PolyReduce"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.polyreduce"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePolyReduceParameter::StaticStruct(); }
};
