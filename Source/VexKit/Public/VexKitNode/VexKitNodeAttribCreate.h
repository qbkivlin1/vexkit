#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribCast.h"
#include "VexKitNodeAttribCreate.generated.h"

UENUM(BlueprintType)
enum class EVexKit_AttribValueType : uint8 { INTEGER UMETA(DisplayName="Integer"), FLOAT UMETA(DisplayName="Float"), VECTOR2 UMETA(DisplayName="Vector2"), VECTOR3 UMETA(DisplayName="Vector3"), VECTOR4 UMETA(DisplayName="Vector4"), STRING UMETA(DisplayName="String"), MATRIX2 UMETA(DisplayName="Matrix2"), MATRIX3 UMETA(DisplayName="Matrix3"), MATRIX4 UMETA(DisplayName="Matrix4"), DICT UMETA(DisplayName="Dictionary") };

UENUM(BlueprintType)
enum class EVexKit_ExistingAttribAction : uint8 { ERROR UMETA(DisplayName="Generate Error"), WARNING UMETA(DisplayName="Generate Warning"), REPLACE UMETA(DisplayName="Replace Existing"), USE_BETTER UMETA(DisplayName="Use Better Type") };

UENUM(BlueprintType)
enum class EVexKit_TypeQualifier : uint8 { NONE UMETA(DisplayName="None"), POSITION UMETA(DisplayName="Position"), VECTOR UMETA(DisplayName="Vector"), NORMAL UMETA(DisplayName="Normal"), COLOR UMETA(DisplayName="Color"), QUATERNION UMETA(DisplayName="Quaternion"), TRANSFORM_MATRIX UMETA(DisplayName="Transform Matrix"), TEXTURE_COORD UMETA(DisplayName="Texture Coordinate") };

USTRUCT(BlueprintType)
struct FVexKitNodeAttribCreateParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	// Group
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Group") FString Group;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Group") EVexKit_AttributeClass GroupType = EVexKit_AttributeClass::POINT;
	// Attribute
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attribute") FString AttributeName = TEXT("newattrib");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attribute") EVexKit_ExistingAttribAction ExistingName = EVexKit_ExistingAttribAction::WARNING;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attribute") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	// Type
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Type") EVexKit_AttribValueType AttributeType = EVexKit_AttribValueType::FLOAT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Type", meta=(EditCondition="AttributeType==EVexKit_AttribValueType::FLOAT||AttributeType==EVexKit_AttribValueType::VECTOR2||AttributeType==EVexKit_AttribValueType::VECTOR3||AttributeType==EVexKit_AttribValueType::VECTOR4", EditConditionHides)) EVexKit_TypeQualifier TypeQualifier = EVexKit_TypeQualifier::NONE;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Type") EVexKit_AttribPrecision Precision = EVexKit_AttribPrecision::REAL64;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Type", meta=(ClampMin=1, ClampMax=16)) int32 Size = 1;
	// Values
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Values") bool bWriteValues = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Values", meta=(EditCondition="AttributeType==EVexKit_AttribValueType::INTEGER", EditConditionHides)) int64 IntegerValue = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Values", meta=(EditCondition="AttributeType==EVexKit_AttribValueType::FLOAT", EditConditionHides)) double FloatValue = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Values", meta=(EditCondition="AttributeType==EVexKit_AttribValueType::VECTOR2", EditConditionHides)) FVector2D Vector2Value = FVector2D::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Values", meta=(EditCondition="AttributeType==EVexKit_AttribValueType::VECTOR3", EditConditionHides)) FVector Vector3Value = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Values", meta=(EditCondition="AttributeType==EVexKit_AttribValueType::VECTOR4", EditConditionHides)) FVector4 Vector4Value = FVector4(0, 0, 0, 0);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Values", meta=(EditCondition="AttributeType==EVexKit_AttribValueType::STRING", EditConditionHides)) FString StringValue;
	// Default (when bWriteValues=false)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Default", meta=(EditCondition="!bWriteValues", EditConditionHides)) double DefaultFloat = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Default", meta=(EditCondition="!bWriteValues", EditConditionHides)) int64 DefaultInt = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Default", meta=(EditCondition="!bWriteValues", EditConditionHides)) FString DefaultString;
	// Local Variable
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Local Variable", meta=(ToolTip="Leave empty to use uppercase attribute name")) FString LocalVariable;
	FVexKitNodeAttribCreateParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribCreate : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribCreate() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribCreate"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribcreate"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribCreateParameter::StaticStruct(); }
};
