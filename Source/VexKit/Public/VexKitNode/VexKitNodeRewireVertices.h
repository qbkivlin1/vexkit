#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeRewireVertices.generated.h"

// Rewire Vertices节点：重新连接顶点到不同的点
USTRUCT(BlueprintType)
struct FVexKitNodeRewireVerticesParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 源点属性（存储目标点ID）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="RewireVertices")
	FString TargetPointAttribute = TEXT("target_pt");
	
	// 要处理的组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="RewireVertices")
	FString Group;
	
	FVexKitNodeRewireVerticesParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeRewireVertices : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeRewireVertices() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Rewire Vertices"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.vertex"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeRewireVerticesParameter::StaticStruct(); }
};
