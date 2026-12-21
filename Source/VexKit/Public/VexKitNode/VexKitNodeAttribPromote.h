#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribPromote.generated.h"

UENUM(BlueprintType)
enum class EVexKit_PromotionMethod : uint8 { FIRST UMETA(DisplayName="First Match"), LAST UMETA(DisplayName="Last Match"), MIN UMETA(DisplayName="Minimum"), MAX UMETA(DisplayName="Maximum"), SUM UMETA(DisplayName="Sum"), AVERAGE UMETA(DisplayName="Average"), MODE UMETA(DisplayName="Mode (Most Frequent)"), MEDIAN UMETA(DisplayName="Median") };

USTRUCT(BlueprintType)
struct FVexKitNodeAttribPromoteParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString OriginalName = TEXT("P");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass OriginalClass = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass NewClass = EVexKit_AttributeClass::PRIMITIVE;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString NewName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_PromotionMethod PromotionMethod = EVexKit_PromotionMethod::AVERAGE;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bDeleteOriginal = false;
	FVexKitNodeAttribPromoteParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribPromote : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribPromote() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribPromote"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribpromote"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribPromoteParameter::StaticStruct(); }
private:
	double AggregateValues(const TArray<double>& Values, EVexKit_PromotionMethod Method);
	int64 AggregateValues(const TArray<int64>& Values, EVexKit_PromotionMethod Method);
	FVector2D AggregateValues(const TArray<FVector2D>& Values, EVexKit_PromotionMethod Method);
	FVector AggregateValues(const TArray<FVector>& Values, EVexKit_PromotionMethod Method);
	FVector4 AggregateValues(const TArray<FVector4>& Values, EVexKit_PromotionMethod Method);
	FString AggregateValues(const TArray<FString>& Values, EVexKit_PromotionMethod Method);
};
