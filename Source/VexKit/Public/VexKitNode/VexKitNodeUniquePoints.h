#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeUniquePoints.generated.h"

// Unique Points节点：为每个顶点创建独立的点（unshare points）
USTRUCT(BlueprintType)
struct FVexKitNodeUniquePointsParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 要处理的组（留空处理所有）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="UniquePoints")
	FString Group;
	
	FVexKitNodeUniquePointsParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeUniquePoints : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeUniquePoints() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Unique Points"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.facet"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeUniquePointsParameter::StaticStruct(); }
};
