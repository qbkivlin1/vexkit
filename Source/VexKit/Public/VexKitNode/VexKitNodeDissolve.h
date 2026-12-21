#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeDissolve.generated.h"

UENUM(BlueprintType)
enum class EVexKitDissolveOperation : uint8
{
	DissolveSelected,     // 溶解选中的边
	DissolveNonSelected   // 溶解未选中的边
};

UENUM(BlueprintType)
enum class EVexKitDissolveBridge : uint8
{
	CreateBridged,    // 创建桥接多边形
	CreateDisjoint,   // 创建分离多边形
	DeletePolygons    // 删除多边形
};

USTRUCT(BlueprintType)
struct FVexKitNodeDissolveParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString EdgeGroup;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitDissolveOperation Operation = EVexKitDissolveOperation::DissolveSelected;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bRecomputeNormals = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bRemoveInlinePoints = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="180.0", EditCondition="bRemoveInlinePoints"))
	double CollinearityTolerance = 0.1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bRemoveUnusedPoints = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitDissolveBridge Bridge = EVexKitDissolveBridge::CreateBridged;
	
	FVexKitNodeDissolveParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeDissolve : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeDissolve() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Dissolve"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.dissolve"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeDissolveParameter::StaticStruct(); }
};
