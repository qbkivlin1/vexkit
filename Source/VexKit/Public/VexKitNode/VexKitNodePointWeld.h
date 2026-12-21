#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePointWeld.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodePointWeldParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	// 要焊接的点组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString PointsToWeld;

	// 目标点（点编号或组名，只取第一个点）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString TargetPoint;

	// 焊接到中点（Points To Weld平均位置与目标点的中间）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bMidpoint = false;

	// 焊接到平均位置（忽略目标点，将所有点焊接到它们的平均位置）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bCollapseToAverage = false;

	FVexKitNodePointWeldParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePointWeld : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodePointWeld()
	{
		Category = TEXT("Polygon");
		Name = TEXT("Point Weld");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.pointweld");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePointWeldParameter::StaticStruct(); }
};
