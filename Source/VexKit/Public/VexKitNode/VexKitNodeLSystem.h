#pragma once

#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeLSystem.generated.h"

USTRUCT(BlueprintType)
struct FVexKitNodeLSystemParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="L-System Rules") FString Axiom = TEXT("F");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="L-System Rules", meta=(MultiLine=true)) FString Rules = TEXT("F=FF+[+F-F-F]-[-F+F+F]");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="L-System Rules") int32 Generations = 3;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Geometry") double StepSize = 10.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Geometry") double Angle = 25.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Geometry") FVector InitialDirection = FVector(0, 0, 1);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Geometry") FVector InitialPosition = FVector(0, 0, 0);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Geometry") FVector InitialUp = FVector(0, 1, 0);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Advanced") int32 Seed = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Advanced") double AngleVariation = 0.0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Advanced") double LengthVariation = 0.0;
	FVexKitNodeLSystemParameter() { InputCount = 0; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeLSystem : public UVexKitNodeBase
{
	GENERATED_BODY()
public:
	UVexKitNodeLSystem() : UVexKitNodeBase() { Category = TEXT("Create"); Name = TEXT("L-System"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.lsystem"); }
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeLSystemParameter::StaticStruct(); }
private:
	FString GenerateLSystem(const FString& Axiom, const TMap<TCHAR, FString>& RulesMap, int32 Generations);
	TMap<TCHAR, FString> ParseRules(const FString& RulesString);
	struct FTurtleState
	{
		FVector Position = FVector::ZeroVector;
		FVector Forward = FVector::ForwardVector;
		FVector Up = FVector::UpVector;
		FVector Right = FVector::RightVector;
		FTurtleState() {}
		FTurtleState(const FVector& InPos, const FVector& InForward, const FVector& InUp) : Position(InPos), Forward(InForward), Up(InUp) { Right = FVector::CrossProduct(Forward, Up).GetSafeNormal(); }
	};
	void InterpretLSystem(const FString& LSystemString, const FVexKitNodeLSystemParameter& Parameter, FVexKit_VexContextInstance& VCI, FRandomStream& RandomStream);
};