#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeExtractAllPoints.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeExtractAllPointsParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	// 要处理的点组（留空处理所有点）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;

	// 是否删除未被选中的点
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bDeleteNonSelected = false;

	FVexKitNodeExtractAllPointsParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeExtractAllPoints : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeExtractAllPoints()
	{
		Category = TEXT("Polygon");
		Name = TEXT("Extract All Points");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.point");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeExtractAllPointsParameter::StaticStruct(); }
};
