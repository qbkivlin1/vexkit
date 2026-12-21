#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeConvertLine.generated.h"

// Convert Line节点：将多边形边转换为独立的线段
USTRUCT(BlueprintType)
struct FVexKitNodeConvertLineParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 要处理的组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ConvertLine")
	FString Group;
	
	// 是否保留原始几何体
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ConvertLine")
	bool bKeepOriginal = false;
	
	FVexKitNodeConvertLineParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeConvertLine : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeConvertLine() : UVexKitNodeBase() { Category = TEXT("Convert"); Name = TEXT("Convert Line"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.convertline"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeConvertLineParameter::StaticStruct(); }
};
