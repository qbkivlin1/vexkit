#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeStarburst.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeStarburstParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0", ClampMax="1.0"))
	double Inset = 0.5;  // 控制插入点向内偏移的幅度(0-1, 0=边缘, 1=质心)
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double Distance = 0.0;  // 沿法线方向的平移距离
	
	FVexKitNodeStarburstParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeStarburst : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeStarburst() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Starburst"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.explodedview"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeStarburstParameter::StaticStruct(); }
};
