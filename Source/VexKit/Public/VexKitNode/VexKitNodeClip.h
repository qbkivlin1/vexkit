#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeClip.generated.h"

UENUM(BlueprintType)
enum class EVexKitClipKeep : uint8
{
	Above,    // 保留平面上方（法向正方向）
	Below,    // 保留平面下方（法向负方向）
	All       // 保留全部（仅切割不删除）
};

USTRUCT(BlueprintType)
struct FVexKitNodeClipParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector Origin = FVector::ZeroVector;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVector Direction = FVector::UpVector;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	double Distance = 0.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitClipKeep Keep = EVexKitClipKeep::Above;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	bool bFillClipPlane = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(ClampMin="0.0"))
	double SnapTolerance = 0.0001;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Group")
	FString ClippedEdgesGroup;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Group")
	FString FilledPrimsGroup;
	
	FVexKitNodeClipParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeClip : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeClip() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Clip"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.clip"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeClipParameter::StaticStruct(); }
};
