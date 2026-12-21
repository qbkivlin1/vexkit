#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePack.generated.h"

UENUM(BlueprintType)
enum class EVexKitPackPivotLocation : uint8
{
	Centroid,          // 质心
	BoundingBoxCenter, // 包围盒中心
	Origin             // 原点
};

USTRUCT(BlueprintType)
struct FVexKitNodePackParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	// 要打包的几何体组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;

	// 根据name属性分组打包
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bPackByName = false;

	// 用于分组的属性名称
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bPackByName"))
	FString NameAttribute = TEXT("name");

	// 枢轴点位置
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitPackPivotLocation PivotLocation = EVexKitPackPivotLocation::Centroid;

	// 创建path属性
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bCreatePathAttribute = true;

	// path属性名称
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="bCreatePathAttribute"))
	FString PathAttribute = TEXT("path");

	// 传递属性到packed prim
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString TransferAttributes;

	FVexKitNodePackParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePack : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodePack()
	{
		Category = TEXT("Polygon");
		Name = TEXT("Pack");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.pack");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePackParameter::StaticStruct(); }
};
