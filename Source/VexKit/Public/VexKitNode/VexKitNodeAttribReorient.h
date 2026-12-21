#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribReorient.generated.h"

UENUM(BlueprintType)
enum class EVexKit_ReorientMode : uint8 { TRANSFORM UMETA(DisplayName="Transform"), ROTATE_ONLY UMETA(DisplayName="Rotate Only"), SCALE_ONLY UMETA(DisplayName="Scale Only") };

UENUM(BlueprintType)
enum class EVexKit_ReorientSpace : uint8 { WORLD UMETA(DisplayName="World"), LOCAL UMETA(DisplayName="Local"), OBJECT UMETA(DisplayName="Object") };

USTRUCT(BlueprintType)
struct FVexKitNodeAttribReorientParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString AttributesToReorient = TEXT("v");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString OrientationAttribute = TEXT("orient");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString NormalAttribute = TEXT("N");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString UpAttribute = TEXT("up");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_ReorientMode ReorientMode = EVexKit_ReorientMode::TRANSFORM;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_ReorientSpace ReorientSpace = EVexKit_ReorientSpace::WORLD;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") bool bInvert = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	FVexKitNodeAttribReorientParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribReorient : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribReorient() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribReorient"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribreorient"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribReorientParameter::StaticStruct(); }
private:
	FMatrix BuildOrientationMatrix(const FVector& Normal, const FVector& Up);
	TArray<FString> ParseAttributeNames(const FString& InNames);
};
