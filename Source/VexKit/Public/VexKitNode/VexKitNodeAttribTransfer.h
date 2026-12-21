#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribTransfer.generated.h"

UENUM(BlueprintType)
enum class EVexKit_TransferMethod : uint8 { NEAREST UMETA(DisplayName="Nearest Point"), DISTANCE UMETA(DisplayName="Distance Weighted"), BARYCENTRIC UMETA(DisplayName="Barycentric") };

USTRUCT(BlueprintType)
struct FVexKitNodeAttribTransferParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString SourceGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString DestinationGroup;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString AttributesToTransfer = TEXT("Cd");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_TransferMethod TransferMethod = EVexKit_TransferMethod::NEAREST;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") double MaxDistance = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Distance Weighted", meta=(ClampMin=1, ClampMax=10, EditCondition="TransferMethod == EVexKit_TransferMethod::DISTANCE")) int32 NumSamples = 3;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Distance Weighted", meta=(EditCondition="TransferMethod == EVexKit_TransferMethod::DISTANCE")) double DistancePower = 2.0;
	FVexKitNodeAttribTransferParameter() { InputCount = 2; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribTransfer : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribTransfer() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribTransfer"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribtransfer"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribTransferParameter::StaticStruct(); }
private:
	TArray<TPair<int64, double>> FindNearestPoints(const FVector& Position, const TArray<FVector>& SourcePositions, int32 NumPoints, double MaxDist);
};
