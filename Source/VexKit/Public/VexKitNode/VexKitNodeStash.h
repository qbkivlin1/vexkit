#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeStash.generated.h"

// Stash节点：缓存几何体数据
USTRUCT(BlueprintType)
struct FVexKitNodeStashParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// 是否锁定（锁定时输出缓存的数据）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Stash")
	bool bLocked = false;
	
	// 缓存的几何体数据
	UPROPERTY()
	FVexKit_Geo StashedGeo;
	
	FVexKitNodeStashParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeStash : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeStash() : UVexKitNodeBase() { Category = TEXT("Utility"); Name = TEXT("Stash"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.stash"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeStashParameter::StaticStruct(); }
};
