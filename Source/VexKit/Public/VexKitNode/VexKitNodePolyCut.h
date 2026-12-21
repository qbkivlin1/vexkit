#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePolyCut.generated.h"

UENUM(BlueprintType)
enum class EVexKitPolyCutType : uint8
{
	Points,  // 通过操作点来断开曲线
	Edges    // 通过操作边来断开曲线
};

UENUM(BlueprintType)
enum class EVexKitPolyCutStrategy : uint8
{
	Remove,  // 删除端点或边
	Cut      // 在端点处切割曲线或在边上分割
};

UENUM(BlueprintType)
enum class EVexKitPolyCutDetection : uint8
{
	AttributeCrossing,  // 当属性值跨越Cut Value时切割
	AttributeChange     // 当属性变化超过Cut Threshold时切割
};

USTRUCT(BlueprintType)
struct FVexKitNodePolyCutParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	// 多边形组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString PolygonGroup;

	// 切割类型
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitPolyCutType Type = EVexKitPolyCutType::Edges;

	// 可能被删除或切割的点/边组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString CutGroup;

	// 切割策略
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitPolyCutStrategy Strategy = EVexKitPolyCutStrategy::Cut;

	// 检测方式
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attribute")
	EVexKitPolyCutDetection Detection = EVexKitPolyCutDetection::AttributeCrossing;

	// 用于判断切割的属性名称
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attribute")
	FString CutAttribute = TEXT("curveu");

	// 属性阈值（用于Attribute Crossing模式）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attribute", meta=(EditCondition="Detection==EVexKitPolyCutDetection::AttributeCrossing"))
	double CutValue = 0.5;

	// 属性变化的最大允许值（用于Attribute Change模式）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attribute", meta=(EditCondition="Detection==EVexKitPolyCutDetection::AttributeChange"))
	double CutThreshold = 0.1;

	// 保持多边形封闭性
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Options")
	bool bKeepPolygonsClosed = false;

	FVexKitNodePolyCutParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePolyCut : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodePolyCut()
	{
		Category = TEXT("Polygon");
		Name = TEXT("PolyCut");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.polycut");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePolyCutParameter::StaticStruct(); }
};
