#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeOrientationAlongCurve.generated.h"

UENUM(BlueprintType)
enum class EVexKitTangentType : uint8
{
	AverageOfEdgeDirections,  // 边方向平均
	CentralDifference,        // 中心差分
	PreviousEdge,             // 前一条边方向
	NextEdge,                 // 后一条边方向
	ZAxis                     // 忽略曲线，强制使用Z轴
};

UENUM(BlueprintType)
enum class EVexKitTargetUpVector : uint8
{
	CurveNormal,   // 曲线法向
	Attribute,     // 通过属性指定
	Custom         // 自定义向量
};

USTRUCT(BlueprintType)
struct FVexKitNodeOrientationAlongCurveParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()

	// 曲线组
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString CurveGroup;

	// 切线计算类型
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Frame")
	EVexKitTangentType TangentType = EVexKitTangentType::AverageOfEdgeDirections;

	// 确保闭合曲线的方向连续
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Frame")
	bool bMakeClosedCurveOrientationsContinuous = true;

	// 外推末端切线
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Frame")
	bool bExtrapolateEndTangents = false;

	// 目标上向量类型
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Up Vector")
	EVexKitTargetUpVector TargetUpVector = EVexKitTargetUpVector::Custom;

	// 上向量属性名（当TargetUpVector为Attribute时）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Up Vector", meta=(EditCondition="TargetUpVector==EVexKitTargetUpVector::Attribute"))
	FString UpVectorAttribute = TEXT("up");

	// 自定义上向量（当TargetUpVector为Custom时）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Up Vector", meta=(EditCondition="TargetUpVector==EVexKitTargetUpVector::Custom"))
	FVector CustomUpVector = FVector::UpVector;

	// 输出切线属性
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output")
	bool bOutputTangent = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output", meta=(EditCondition="bOutputTangent"))
	FString TangentName = TEXT("tangent");

	// 输出法线属性
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output")
	bool bOutputNormal = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output", meta=(EditCondition="bOutputNormal"))
	FString NormalName = TEXT("N");

	// 输出副法线属性
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output")
	bool bOutputBitangent = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output", meta=(EditCondition="bOutputBitangent"))
	FString BitangentName = TEXT("up");

	// 输出四元数
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output")
	bool bOutputQuaternion = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Output", meta=(EditCondition="bOutputQuaternion"))
	FString QuaternionName = TEXT("orient");

	// 附加旋转 - 扭转（绕切线）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Additional Rotations")
	double Roll = 0.0;

	// 附加旋转 - 偏航（绕上向量）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Additional Rotations")
	double Yaw = 0.0;

	// 附加旋转 - 俯仰（绕外向量）
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Additional Rotations")
	double Pitch = 0.0;

	FVexKitNodeOrientationAlongCurveParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeOrientationAlongCurve : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeOrientationAlongCurve()
	{
		Category = TEXT("Polygon");
		Name = TEXT("Orientation Along Curve");
		Icon = TEXT("VexKitEditor.NodeIcons.SOP.orientalongcurve");
	}
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeOrientationAlongCurveParameter::StaticStruct(); }
};
