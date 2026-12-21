#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribFromPieces.generated.h"

UENUM(BlueprintType)
enum class EVexKit_PieceAttribType : uint8 { PIECE_NUMBER UMETA(DisplayName="Piece Number"), PIECE_COUNT UMETA(DisplayName="Piece Count"), PIECE_CENTROID UMETA(DisplayName="Piece Centroid"), PIECE_BOUNDS_MIN UMETA(DisplayName="Piece Bounds Min"), PIECE_BOUNDS_MAX UMETA(DisplayName="Piece Bounds Max"), PIECE_BOUNDS_SIZE UMETA(DisplayName="Piece Bounds Size"), PIECE_AREA UMETA(DisplayName="Piece Area"), PIECE_VOLUME UMETA(DisplayName="Piece Volume"), PIECE_POINT_COUNT UMETA(DisplayName="Piece Point Count"), PIECE_PRIM_COUNT UMETA(DisplayName="Piece Primitive Count") };

USTRUCT(BlueprintType)
struct FVexKitNodeAttribFromPiecesParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString PieceAttribute = TEXT("class");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString OutputAttribute = TEXT("piecenum");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_PieceAttribType PieceAttribType = EVexKit_PieceAttribType::PIECE_NUMBER;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bUseConnectivity = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	FVexKitNodeAttribFromPiecesParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribFromPieces : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribFromPieces() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribFromPieces"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribfrompieces"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribFromPiecesParameter::StaticStruct(); }
private:
	void ComputeConnectivity(FVexKit_VexContext& Ctx, FVexKit_Geo& Geo, TMap<int64, int64>& PointToPiece);
	struct FPieceInfo { int64 PieceNumber; int64 PointCount; int64 PrimCount; FVector Centroid; FVector BoundsMin; FVector BoundsMax; double Area; double Volume; };
	void ComputePieceInfo(FVexKit_VexContext& Ctx, FVexKit_Geo& Geo, const TMap<int64, int64>& PointToPiece, TMap<int64, FPieceInfo>& OutPieceInfos);
};
