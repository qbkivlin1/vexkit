#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribDelete.generated.h"

UENUM(BlueprintType)
enum class EVexKit_AttribDeleteType : uint8 { ATTRIBUTE UMETA(DisplayName="Attribute"), GROUP UMETA(DisplayName="Group") };

USTRUCT(BlueprintType)
struct FVexKitNodeAttribDeleteParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttribDeleteType DeleteType = EVexKit_AttribDeleteType::ATTRIBUTE;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes") FString PointAttributes;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes") FString VertexAttributes;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes") FString PrimitiveAttributes;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes") FString DetailAttributes;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups") FString PointGroups;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups") FString VertexGroups;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups") FString PrimitiveGroups;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Groups") FString EdgeGroups;
	FVexKitNodeAttribDeleteParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribDelete : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribDelete() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribDelete"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribdelete"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribDeleteParameter::StaticStruct(); }
private:
	TArray<FString> ParseAttributeNames(const FString& InNames);
};
