#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeSplitUnconnectedPoints.generated.h"

// Split Unconnected Points节点：将未连接的点分离到单独的输出
USTRUCT(BlueprintType)
struct FVexKitNodeSplitUnconnectedPointsParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	FVexKitNodeSplitUnconnectedPointsParameter() { InputCount = 1; OutputCount = 2; }
};

UCLASS()
class VEXKIT_API UVexKitNodeSplitUnconnectedPoints : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeSplitUnconnectedPoints() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Split Unconnected Points"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.splitpoints"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeSplitUnconnectedPointsParameter::StaticStruct(); }
};
