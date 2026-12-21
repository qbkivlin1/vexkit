#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeExplodedView.generated.h"

// Exploded View节点：将几何体按piece属性分离展开
USTRUCT(BlueprintType)
struct FVexKitNodeExplodedViewParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// piece属性名
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ExplodedView")
	FString PieceAttribute = TEXT("class");
	
	// 展开比例（0=原位，1=完全分离）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ExplodedView", meta=(ClampMin="0.0", ClampMax="10.0"))
	double Scale = 1.0;
	
	// 展开中心
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ExplodedView")
	FVector Center = FVector::ZeroVector;
	
	// 是否使用几何体中心作为展开中心
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ExplodedView")
	bool bUseCentroid = true;
	
	FVexKitNodeExplodedViewParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeExplodedView : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeExplodedView() : UVexKitNodeBase() { Category = TEXT("Transform"); Name = TEXT("Exploded View"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.explodedview"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeExplodedViewParameter::StaticStruct(); }
};
