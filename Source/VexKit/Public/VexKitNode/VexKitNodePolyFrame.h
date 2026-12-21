#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodePolyFrame.generated.h"

UENUM(BlueprintType)
enum class EVexKitPolyFrameStyle : uint8
{
	FirstEdge,          // 以点的首条边方向为切线
	TwoEdges,           // 使用两条邻边向量和作为切线
	PrimitiveCentroid,  // 指向primitive质心的方向为切线
	TextureUV,          // 根据UV属性确定切线与副切线方向
};

UENUM(BlueprintType)
enum class EVexKitPolyFrameEntity : uint8
{
	Points,
	Vertices,
	Primitives
};

USTRUCT(BlueprintType)
struct FVexKitNodePolyFrameParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitPolyFrameEntity Entity = EVexKitPolyFrameEntity::Points;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	EVexKitPolyFrameStyle Style = EVexKitPolyFrameStyle::TwoEdges;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", meta=(EditCondition="Style==EVexKitPolyFrameStyle::TextureUV"))
	FString UVAttributeName = TEXT("uv");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output")
	bool bOutputNormal = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output", meta=(EditCondition="bOutputNormal"))
	FString NormalName = TEXT("N");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output")
	bool bOutputTangent = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output", meta=(EditCondition="bOutputTangent"))
	FString TangentName = TEXT("tangentu");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output")
	bool bOutputBitangent = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output", meta=(EditCondition="bOutputBitangent"))
	FString BitangentName = TEXT("tangentv");
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Options")
	bool bMakeOrthogonal = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Options")
	bool bLeftHanded = false;
	
	FVexKitNodePolyFrameParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodePolyFrame : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodePolyFrame() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("PolyFrame"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.polyframe"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodePolyFrameParameter::StaticStruct(); }
};
