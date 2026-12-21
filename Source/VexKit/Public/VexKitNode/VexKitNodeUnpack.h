#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeUnpack.generated.h"

UENUM(BlueprintType)
enum class EVexKitUnpackDetailAttribMode : uint8
{
	PromoteToPrimIfDifferent,  // 若属性值不同则提升为图元属性
	PromoteToPrimitive,        // 直接提升为图元属性
	PromoteToPoint,            // 提升为点属性
	PromoteToVertex            // 提升为顶点属性
};

USTRUCT(BlueprintType)
struct FVexKitNodeUnpackParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	// 要解包的几何体组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;

	// 解包层级数（支持嵌套打包图元的逐级解包）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="1", ClampMax="10"))
	int32 Iterations = 1;

	// 细节属性处理方式
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitUnpackDetailAttribMode DetailAttributes = EVexKitUnpackDetailAttribMode::PromoteToPrimIfDifferent;

	// 传递属性到解包后的几何体
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString TransferAttributes;

	// 是否应用打包图元的变换
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bApplyTransform = true;

	FVexKitNodeUnpackParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeUnpack : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeUnpack()
	{
		Category = TEXT("Polygon");
		Name = TEXT("Unpack");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.unpack");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeUnpackParameter::StaticStruct(); }
};
