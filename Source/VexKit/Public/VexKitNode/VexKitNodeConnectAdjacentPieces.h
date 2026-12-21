#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeConnectAdjacentPieces.generated.h"

// Connect Adjacent Pieces节点：连接相邻的piece
USTRUCT(BlueprintType)
struct FVexKitNodeConnectAdjacentPiecesParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	// piece属性名
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Connect")
	FString PieceAttribute = TEXT("class");
	
	// 搜索距离
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Connect")
	double SearchDistance = 100.0;
	
	// 最大连接数
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Connect")
	int32 MaxConnections = 4;
	
	FVexKitNodeConnectAdjacentPiecesParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeConnectAdjacentPieces : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeConnectAdjacentPieces() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Connect Adjacent Pieces"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.connectadjacentpieces"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeConnectAdjacentPiecesParameter::StaticStruct(); }
};
