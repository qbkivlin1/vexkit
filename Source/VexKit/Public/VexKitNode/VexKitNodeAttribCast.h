#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribCast.generated.h"

UENUM(BlueprintType)
enum class EVexKit_AttribPrecision : uint8
{
	INT8 UMETA(DisplayName = "int8"),
	INT16 UMETA(DisplayName = "int16"),
	INT32 UMETA(DisplayName = "int32"),
	INT64 UMETA(DisplayName = "int64"),
	REAL16 UMETA(DisplayName = "real16"),
	REAL32 UMETA(DisplayName = "real32"),
	REAL64 UMETA(DisplayName = "real64"),
	CONVERT_TO_PREFERRED UMETA(DisplayName = "Convert to Preferred"),
};

USTRUCT(BlueprintType)
struct FVexKit_AttribCastEntry
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cast") EVexKit_AttributeClass Class = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cast", meta=(ToolTip="Attribute names, space-separated, supports wildcards")) FString Attributes;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cast") EVexKit_AttribPrecision Precision = EVexKit_AttribPrecision::REAL32;
};

USTRUCT(BlueprintType)
struct FVexKitNodeAttribCastParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="General") EVexKit_AttribPrecision PreferredPrecision = EVexKit_AttribPrecision::REAL32;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Casts") TArray<FVexKit_AttribCastEntry> Casts;
	FVexKitNodeAttribCastParameter() { InputCount = 1; OutputCount = 1; Casts.Add(FVexKit_AttribCastEntry()); }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribCast : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribCast() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribCast"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribcast"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribCastParameter::StaticStruct(); }
};
