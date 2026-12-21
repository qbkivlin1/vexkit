#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeAttribFromParm.generated.h"

UENUM(BlueprintType)
enum class EVexKit_ParmType : uint8 { INTEGER UMETA(DisplayName="Integer"), FLOAT UMETA(DisplayName="Float"), VECTOR2 UMETA(DisplayName="Vector2"), VECTOR3 UMETA(DisplayName="Vector3"), VECTOR4 UMETA(DisplayName="Vector4"), STRING UMETA(DisplayName="String"), RAMP UMETA(DisplayName="Ramp") };

USTRUCT(BlueprintType)
struct FVexKit_RampPoint
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ramp") double Position = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ramp") double Value = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ramp") int32 Interpolation = 1;
};

USTRUCT(BlueprintType)
struct FVexKitNodeAttribFromParmParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_AttributeClass AttributeClass = EVexKit_AttributeClass::POINT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString AttributeName = TEXT("value");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") EVexKit_ParmType ParmType = EVexKit_ParmType::FLOAT;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Values", meta=(EditCondition="ParmType==EVexKit_ParmType::INTEGER", EditConditionHides)) int64 IntegerValue = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Values", meta=(EditCondition="ParmType==EVexKit_ParmType::FLOAT", EditConditionHides)) double FloatValue = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Values", meta=(EditCondition="ParmType==EVexKit_ParmType::VECTOR2", EditConditionHides)) FVector2D Vector2Value = FVector2D::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Values", meta=(EditCondition="ParmType==EVexKit_ParmType::VECTOR3", EditConditionHides)) FVector Vector3Value = FVector::ZeroVector;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Values", meta=(EditCondition="ParmType==EVexKit_ParmType::VECTOR4", EditConditionHides)) FVector4 Vector4Value = FVector4(0, 0, 0, 0);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Values", meta=(EditCondition="ParmType==EVexKit_ParmType::STRING", EditConditionHides)) FString StringValue;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Values", meta=(EditCondition="ParmType==EVexKit_ParmType::RAMP", EditConditionHides)) TArray<FVexKit_RampPoint> RampPoints;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Values", meta=(EditCondition="ParmType==EVexKit_ParmType::RAMP", EditConditionHides)) FString RampInputAttribute;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter") FString Group;
	FVexKitNodeAttribFromParmParameter() { InputCount = 1; OutputCount = 1; FVexKit_RampPoint P0; P0.Position = 0.0; P0.Value = 0.0; FVexKit_RampPoint P1; P1.Position = 1.0; P1.Value = 1.0; RampPoints.Add(P0); RampPoints.Add(P1); }
};

UCLASS()
class VEXKIT_API UVexKitNodeAttribFromParm : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeAttribFromParm() : UVexKitNodeBase() { Category = TEXT("Attribute"); Name = TEXT("AttribFromParm"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.attribfromparm"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeAttribFromParmParameter::StaticStruct(); }
private:
	double SampleRamp(const TArray<FVexKit_RampPoint>& RampPoints, double T);
};
