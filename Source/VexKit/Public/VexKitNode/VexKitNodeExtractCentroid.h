#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeExtractCentroid.generated.h"

UENUM(BlueprintType)
enum class EVexKit_CentroidMethod : uint8
{
	BoundingBox,    // 包围盒中心
	CenterOfMass,   // 质心（点的平均位置）
};

// Extract Centroid节点：提取几何体的质心作为单个点
USTRUCT(BlueprintType)
struct FVexKitNodeExtractCentroidParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Centroid")
	EVexKit_CentroidMethod Method = EVexKit_CentroidMethod::CenterOfMass;
	
	// 要处理的组（留空处理所有）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Centroid")
	FString Group;
	
	// 按piece属性分别计算质心
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Centroid")
	bool bPerPiece = false;
	
	// piece属性名
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Centroid", meta=(EditCondition="bPerPiece"))
	FString PieceAttribute = TEXT("class");
	
	FVexKitNodeExtractCentroidParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeExtractCentroid : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeExtractCentroid() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Extract Centroid"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.extractcentroid"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeExtractCentroidParameter::StaticStruct(); }
};
