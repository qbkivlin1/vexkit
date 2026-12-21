#pragma once

// WARNING: Use VEX functions defined in VexKitFunctionInternal.h instead of the legacy declarations below.

#include "CoreMinimal.h"
#include "VexKitType.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "VexKitFunctionLibrary.generated.h"

// vex function signature contain the return type. so return type is the 1st argument in function.
// vex function's parameter is always ref. so all of them should use 'UPARAM(ref) T&' as type.
// vex function support override but UFUNCTION don't, so we need to format the function like : Prefix_FuncName_Suffix. and the meaning of suffix is depended:
// prefix should be one of below list:
// CONV - cast function with 2 parameter: void CONV_0(to, from).
// OP - op function with 2 or 3 parameter: void OP_PLUS_0(result, op_left, op_right)
//  - normal function with at least 1 parameter: void Hello_0(result, ...)
// suffix should be type shortcut like: I,F,U,V,P,2,3,4,0,D,S
// suffix array should be contain T at the front.

UE_DISABLE_OPTIMIZATION

UCLASS()
class VEXKIT_API UVexKitFunctionBaseLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
};

UCLASS()
class VEXKIT_API UVexKitFunctionLibrary : public UVexKitFunctionBaseLibrary
{
	GENERATED_BODY()

public:
	// op for int64.
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_EQUAL_0II(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_EQUAL_0II(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MOD_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MOD_EQUAL_0II(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_SLASH_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_STAR_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_SLASH_EQUAL_0II(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_STAR_EQUAL_0II(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_MINUS_II(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_PLUS_II(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_MINUS_RIGHT_II(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_PLUS_RIGHT_II(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_BANG_II(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_BANG_EQUAL_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0II(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_EQUAL_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_GREATER_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_GREATER_EQUAL_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_LESS_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_LESS_EQUAL_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_BITWISE_AND_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_BITWISE_OR_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_BITWISE_AND_EQUAL_0II(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_BITWISE_OR_EQUAL_0II(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_BITWISE_XOR_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_BITWISE_XOR_EQUAL_0II(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_TILDE_II(UPARAM(ref) int64& Result, UPARAM(ref) int64& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	
	// op for double
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_FFF(UPARAM(ref) double& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_FFF(UPARAM(ref) double& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_EQUAL_0FF(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_EQUAL_0FF(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_SLASH_FFF(UPARAM(ref) double& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_STAR_FFF(UPARAM(ref) double& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_SLASH_EQUAL_0FF(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_STAR_EQUAL_0FF(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_MINUS_FFF(UPARAM(ref) double& Result, UPARAM(ref) double& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_PLUS_FFF(UPARAM(ref) double& Result, UPARAM(ref) double& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_MINUS_RIGHT_FFF(UPARAM(ref) double& Result, UPARAM(ref) double& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_PLUS_RIGHT_FFF(UPARAM(ref) double& Result, UPARAM(ref) double& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_BANG_IF(UPARAM(ref) int64& Result, UPARAM(ref) double& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_BANG_EQUAL_IFF(UPARAM(ref) int64& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0FF(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_EQUAL_IFF(UPARAM(ref) int64& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_GREATER_IFF(UPARAM(ref) int64& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_GREATER_EQUAL_IFF(UPARAM(ref) int64& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_LESS_IFF(UPARAM(ref) int64& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_LESS_EQUAL_IFF(UPARAM(ref) int64& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	// op for string
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_BANG_EQUAL_ISS(UPARAM(ref) int64& Result, UPARAM(ref) FString& Op0, UPARAM(ref) FString& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0SS(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FString& Op0, UPARAM(ref) FString& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_EQUAL_ISS(UPARAM(ref) int64& Result, UPARAM(ref) FString& Op0, UPARAM(ref) FString& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_GREATER_ISS(UPARAM(ref) int64& Result, UPARAM(ref) FString& Op0, UPARAM(ref) FString& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_GREATER_EQUAL_ISS(UPARAM(ref) int64& Result, UPARAM(ref) FString& Op0, UPARAM(ref) FString& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_LESS_ISS(UPARAM(ref) int64& Result, UPARAM(ref) FString& Op0, UPARAM(ref) FString& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_LESS_EQUAL_ISS(UPARAM(ref) int64& Result, UPARAM(ref) FString& Op0, UPARAM(ref) FString& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0SS(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FString& Op0, UPARAM(ref) FString& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0SIS(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FString& Str, UPARAM(ref) int64& Index,  UPARAM(ref) FString& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void IsValidIndex_ISI(UPARAM(ref) int64& Result, UPARAM(ref) FString& Str, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Len_IS(UPARAM(ref) int64& Result, UPARAM(ref) FString& Str, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Reverse_SS(UPARAM(ref) FString& Result, UPARAM(ref) FString& Str, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_SSII(UPARAM(ref) FString& Result, UPARAM(ref) FString& Str, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_SSIII(UPARAM(ref) FString& Result, UPARAM(ref) FString& Str, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) int64& Step, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	// tilde equal todo.

	// op for vec2.
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_UUU(UPARAM(ref) FVector2D& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_UUU(UPARAM(ref) FVector2D& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_EQUAL_0UU(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_EQUAL_0UU(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_SLASH_UUU(UPARAM(ref) FVector2D& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_STAR_UUU(UPARAM(ref) FVector2D& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_SLASH_EQUAL_0UU(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_STAR_EQUAL_0UU(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_BANG_EQUAL_IUU(UPARAM(ref) int64& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0UU(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_EQUAL_IUU(UPARAM(ref) int64& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0UTI(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) TArray<int64>& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0UTF(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) TArray<double>& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	// op for vec3.
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_VVV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_VVV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_EQUAL_0VV(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_EQUAL_0VV(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_SLASH_VVV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_STAR_VVV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_SLASH_EQUAL_0VV(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_STAR_EQUAL_0VV(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_BANG_EQUAL_IVV(UPARAM(ref) int64& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0VV(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_EQUAL_IVV(UPARAM(ref) int64& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0VTI(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) TArray<int64>& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0VTF(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) TArray<double>& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	// op for vec4.
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_PPP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_PPP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_EQUAL_0PP(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_EQUAL_0PP(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_SLASH_PPP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_STAR_PPP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_SLASH_EQUAL_0PP(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_STAR_EQUAL_0PP(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_BANG_EQUAL_IPP(UPARAM(ref) int64& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0PP(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_EQUAL_IPP(UPARAM(ref) int64& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0PTI(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) TArray<int64>& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0PTF(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) TArray<double>& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	// op for mat2.
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_222(UPARAM(ref) FVexKit_Mat2& Result, UPARAM(ref) FVexKit_Mat2& Op0, UPARAM(ref) FVexKit_Mat2& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_222(UPARAM(ref) FVexKit_Mat2& Result, UPARAM(ref) FVexKit_Mat2& Op0, UPARAM(ref) FVexKit_Mat2& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_EQUAL_022(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVexKit_Mat2& Op0, UPARAM(ref) FVexKit_Mat2& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_EQUAL_022(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVexKit_Mat2& Op0, UPARAM(ref) FVexKit_Mat2& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_STAR_222(UPARAM(ref) FVexKit_Mat2& Result, UPARAM(ref) FVexKit_Mat2& Op0, UPARAM(ref) FVexKit_Mat2& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_STAR_EQUAL_022(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVexKit_Mat2& Op0, UPARAM(ref) FVexKit_Mat2& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_BANG_EQUAL_I22(UPARAM(ref) int64& Result, UPARAM(ref) FVexKit_Mat2& Op0, UPARAM(ref) FVexKit_Mat2& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_022(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVexKit_Mat2& Op0, UPARAM(ref) FVexKit_Mat2& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_EQUAL_I22(UPARAM(ref) int64& Result, UPARAM(ref) FVexKit_Mat2& Op0, UPARAM(ref) FVexKit_Mat2& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	// op for mat3.
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_333(UPARAM(ref) FVexKit_Mat3& Result, UPARAM(ref) FVexKit_Mat3& Op0, UPARAM(ref) FVexKit_Mat3& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_333(UPARAM(ref) FVexKit_Mat3& Result, UPARAM(ref) FVexKit_Mat3& Op0, UPARAM(ref) FVexKit_Mat3& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_EQUAL_033(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVexKit_Mat3& Op0, UPARAM(ref) FVexKit_Mat3& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_EQUAL_033(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVexKit_Mat3& Op0, UPARAM(ref) FVexKit_Mat3& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_STAR_333(UPARAM(ref) FVexKit_Mat3& Result, UPARAM(ref) FVexKit_Mat3& Op0, UPARAM(ref) FVexKit_Mat3& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_STAR_EQUAL_033(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVexKit_Mat3& Op0, UPARAM(ref) FVexKit_Mat3& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_BANG_EQUAL_I33(UPARAM(ref) int64& Result, UPARAM(ref) FVexKit_Mat3& Op0, UPARAM(ref) FVexKit_Mat3& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_033(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FVexKit_Mat3& Op0, UPARAM(ref) FVexKit_Mat3& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_EQUAL_I33(UPARAM(ref) int64& Result, UPARAM(ref) FVexKit_Mat3& Op0, UPARAM(ref) FVexKit_Mat3& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	// op for mat4.
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_444(UPARAM(ref) FMatrix& Result, UPARAM(ref) FMatrix& Op0, UPARAM(ref) FMatrix& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_444(UPARAM(ref) FMatrix& Result, UPARAM(ref) FMatrix& Op0, UPARAM(ref) FMatrix& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_MINUS_EQUAL_044(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FMatrix& Op0, UPARAM(ref) FMatrix& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_PLUS_EQUAL_044(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FMatrix& Op0, UPARAM(ref) FMatrix& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_STAR_444(UPARAM(ref) FMatrix& Result, UPARAM(ref) FMatrix& Op0, UPARAM(ref) FMatrix& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_STAR_EQUAL_044(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FMatrix& Op0, UPARAM(ref) FMatrix& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_BANG_EQUAL_I44(UPARAM(ref) int64& Result, UPARAM(ref) FMatrix& Op0, UPARAM(ref) FMatrix& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_044(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FMatrix& Op0, UPARAM(ref) FMatrix& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_EQUAL_I44(UPARAM(ref) int64& Result, UPARAM(ref) FMatrix& Op0, UPARAM(ref) FMatrix& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	// conv.
	// conv for int64.
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_IF(UPARAM(ref) int64& To, UPARAM(ref) double& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	// conv for double.
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_FI(UPARAM(ref) double& To, UPARAM(ref) int64& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	// conv for string
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_SI(UPARAM(ref) FString& To, UPARAM(ref) int64& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_SF(UPARAM(ref) FString& To, UPARAM(ref) double& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_SV(UPARAM(ref) FString& To, UPARAM(ref) FVector& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	// conv for vec2
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_UTI(UPARAM(ref) FVector2D& To, UPARAM(ref) TArray<int64>& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_UTF(UPARAM(ref) FVector2D& To, UPARAM(ref) TArray<double>& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_UF(UPARAM(ref) FVector2D& To, UPARAM(ref) double& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_UI(UPARAM(ref) FVector2D& To, UPARAM(ref) int64& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	// conv for vec3
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_VTI(UPARAM(ref) FVector& To, UPARAM(ref) TArray<int64>& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_VTF(UPARAM(ref) FVector& To, UPARAM(ref) TArray<double>& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_VF(UPARAM(ref) FVector& To, UPARAM(ref) double& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_VI(UPARAM(ref) FVector& To, UPARAM(ref) int64& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_VU(UPARAM(ref) FVector& To, UPARAM(ref) FVector2D& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	// conv for vec4
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_PTI(UPARAM(ref) FVector4& To, UPARAM(ref) TArray<int64>& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_PTF(UPARAM(ref) FVector4& To, UPARAM(ref) TArray<double>& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_PF(UPARAM(ref) FVector4& To, UPARAM(ref) double& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_PI(UPARAM(ref) FVector4& To, UPARAM(ref) int64& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	// conv for mat2
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_2TI(UPARAM(ref) FVexKit_Mat2& To, UPARAM(ref) TArray<int64>& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_2TF(UPARAM(ref) FVexKit_Mat2& To, UPARAM(ref) TArray<double>& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	// conv for mat3
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_3TI(UPARAM(ref) FVexKit_Mat3& To, UPARAM(ref) TArray<int64>& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_3TF(UPARAM(ref) FVexKit_Mat3& To, UPARAM(ref) TArray<double>& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	// conv for mat4
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_4TI(UPARAM(ref) FMatrix& To, UPARAM(ref) TArray<int64>& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CONV_4TF(UPARAM(ref) FMatrix& To, UPARAM(ref) TArray<double>& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	// index.
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void INDEX_ITII(UPARAM(ref) int64& Result, UPARAM(ref) int64& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void INDEX_ITFI(UPARAM(ref) int64& Result, UPARAM(ref) int64& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void INDEX_ITSI(UPARAM(ref) int64& Result, UPARAM(ref) int64& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void INDEX_ITUI(UPARAM(ref) int64& Result, UPARAM(ref) int64& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void INDEX_ITVI(UPARAM(ref) int64& Result, UPARAM(ref) int64& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void INDEX_ITPI(UPARAM(ref) int64& Result, UPARAM(ref) int64& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void INDEX_IT2I(UPARAM(ref) int64& Result, UPARAM(ref) int64& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void INDEX_IT3I(UPARAM(ref) int64& Result, UPARAM(ref) int64& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void INDEX_IT4I(UPARAM(ref) int64& Result, UPARAM(ref) int64& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void INDEX_ITDI(UPARAM(ref) int64& Result, UPARAM(ref) int64& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void INDEX_IUI(UPARAM(ref) int64& Result, UPARAM(ref) int64& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void INDEX_IVI(UPARAM(ref) int64& Result, UPARAM(ref) int64& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void INDEX_IPI(UPARAM(ref) int64& Result, UPARAM(ref) int64& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	// todo. string index.
	// todo. dict index.
	// func.

	// printf.
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PRINTF_0SS(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FString& Format, UPARAM(ref) FString& S0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PRINTF_0S(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) FString& S0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	// swizzle
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Swizzle_UUII(UPARAM(ref) FVector2D& Result, UPARAM(ref) FVector2D& V, UPARAM(ref) int64& I0, UPARAM(ref) int64& I1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Swizzle_VVIII(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) int64& I0, UPARAM(ref) int64& I1, UPARAM(ref) int64& I2, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Swizzle_PPIIII(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& V, UPARAM(ref) int64& I0, UPARAM(ref) int64& I1, UPARAM(ref) int64& I2, UPARAM(ref) int64& I3, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	// attribute.
	static void RemoveAttrib(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveDetailAttrib_IIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemovePointAttrib_IIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemovePrimAttrib_IIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveVertexAttrib_IIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemovePointGroup_IIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemovePrimGroup_IIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveVertexGroup_IIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	template <typename T>
	static void AddAttrib(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, T& DefValue, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISSI(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) int64& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISSF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) double& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISSS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) FString& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISSU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) FVector2D& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISSV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) FVector& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISSP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) FVector4& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISS2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_Mat2& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISS3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_Mat3& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISS4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) FMatrix& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISSD(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_Dict& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISSTI(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) TArray<int64>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISSTF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) TArray<double>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISSTS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FString>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISSTU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVector2D>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISSTV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVector>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISSTP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVector4>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISST2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVexKit_Mat2>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISST3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVexKit_Mat3>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISST4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FMatrix>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddAttrib_IISSTD(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVexKit_Dict>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IISI(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) int64& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IISF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) double& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IISS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FString& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IISU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVector2D& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IISV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVector& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IISP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVector4& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IIS2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_Mat2& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IIS3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_Mat3& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IIS4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FMatrix& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IISD(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_Dict& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IISTI(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<int64>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IISTF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<double>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IISTS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FString>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IISTU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVector2D>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IISTV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVector>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IISTP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVector4>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IIST2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVexKit_Mat2>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IIST3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVexKit_Mat3>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IIST4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FMatrix>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddDetailAttrib_IISTD(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVexKit_Dict>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IISI(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) int64& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IISF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) double& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IISS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FString& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IISU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVector2D& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IISV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVector& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IISP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVector4& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IIS2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_Mat2& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IIS3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_Mat3& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IIS4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FMatrix& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IISD(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_Dict& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IISTI(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<int64>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IISTF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<double>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IISTS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FString>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IISTU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVector2D>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IISTV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVector>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IISTP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVector4>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IIST2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVexKit_Mat2>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IIST3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVexKit_Mat3>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IIST4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FMatrix>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPointAttrib_IISTD(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVexKit_Dict>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IISI(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) int64& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IISF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) double& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IISS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FString& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IISU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVector2D& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IISV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVector& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IISP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVector4& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IIS2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_Mat2& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IIS3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_Mat3& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IIS4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FMatrix& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IISD(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_Dict& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IISTI(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<int64>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IISTF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<double>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IISTS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FString>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IISTU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVector2D>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IISTV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVector>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IISTP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVector4>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IIST2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVexKit_Mat2>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IIST3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVexKit_Mat3>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IIST4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FMatrix>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrimAttrib_IISTD(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVexKit_Dict>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IISI(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) int64& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IISF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) double& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IISS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FString& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IISU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVector2D& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IISV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVector& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IISP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVector4& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IIS2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_Mat2& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IIS3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_Mat3& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IIS4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FMatrix& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IISD(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) FVexKit_Dict& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IISTI(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<int64>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IISTF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<double>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IISTS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FString>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IISTU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVector2D>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IISTV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVector>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IISTP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVector4>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IIST2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVexKit_Mat2>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IIST3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVexKit_Mat3>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IIST4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FMatrix>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertexAttrib_IISTD(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Name, UPARAM(ref) TArray<FVexKit_Dict>& DefValue, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	template <typename T>
	static void SetAttrib(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, T& Value, FString& Mode, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIIIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) int64& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIII(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) int64& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIIFS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) double& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIIF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) double& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIISS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FString& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FString& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIIUS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVector2D& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIIU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVector2D& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIIVS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVector& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIIV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVector& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIIPS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVector4& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIIP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVector4& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSII2S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVexKit_Mat2& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSII2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVexKit_Mat2& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSII3S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVexKit_Mat3& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSII3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVexKit_Mat3& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSII4S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FMatrix& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSII4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FMatrix& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIIDS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVexKit_Dict& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIID(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVexKit_Dict& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIITIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<int64>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIITI(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<int64>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIITFS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<double>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIITF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<double>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIITSS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FString>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIITS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FString>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIITUS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVector2D>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIITU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVector2D>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIITVS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVector>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIITV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVector>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIITPS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVector4>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIITP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVector4>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIIT2S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVexKit_Mat2>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIIT2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVexKit_Mat2>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIIT3S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVexKit_Mat3>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIIT3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVexKit_Mat3>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIIT4S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FMatrix>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIIT4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FMatrix>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIITDS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVexKit_Dict>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetAttrib_IISSIITD(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttribClass, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& ElementNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVexKit_Dict>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);


	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISI(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISFS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) double& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) double& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISSS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) FString& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) FString& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISUS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) FVector2D& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) FVector2D& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISVS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) FVector& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) FVector& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISPS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) FVector4& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) FVector4& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IIS2S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) FVexKit_Mat2& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IIS2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) FVexKit_Mat2& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IIS3S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) FVexKit_Mat3& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IIS3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) FVexKit_Mat3& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IIS4S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) FMatrix& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IIS4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) FMatrix& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISDS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) FVexKit_Dict& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISD(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) FVexKit_Dict& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISTIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<int64>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISTI(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<int64>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISTFS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<double>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISTF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<double>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISTSS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<FString>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISTS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<FString>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISTUS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<FVector2D>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISTU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<FVector2D>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISTVS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<FVector>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISTV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<FVector>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISTPS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<FVector4>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISTP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<FVector4>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IIST2S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<FVexKit_Mat2>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IIST2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<FVexKit_Mat2>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IIST3S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<FVexKit_Mat3>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IIST3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<FVexKit_Mat3>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IIST4S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<FMatrix>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IIST4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<FMatrix>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISTDS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<FVexKit_Dict>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetDetailAttrib_IISTD(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) TArray<FVexKit_Dict>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);


	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISIIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) int64& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISII(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) int64& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISIFS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) double& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISIF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) double& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISISS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) FString& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) FString& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISIUS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) FVector2D& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISIU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) FVector2D& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISIVS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) FVector& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISIV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) FVector& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISIPS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) FVector4& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISIP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) FVector4& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISI2S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) FVexKit_Mat2& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISI2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) FVexKit_Mat2& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISI3S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) FVexKit_Mat3& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISI3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) FVexKit_Mat3& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISI4S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) FMatrix& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISI4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) FMatrix& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISIDS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) FVexKit_Dict& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISID(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) FVexKit_Dict& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISITIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<int64>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISITI(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<int64>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISITFS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<double>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISITF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<double>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISITSS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<FString>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISITS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<FString>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISITUS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<FVector2D>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISITU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<FVector2D>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISITVS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<FVector>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISITV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<FVector>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISITPS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<FVector4>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISITP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<FVector4>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISIT2S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<FVexKit_Mat2>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISIT2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<FVexKit_Mat2>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISIT3S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<FVexKit_Mat3>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISIT3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<FVexKit_Mat3>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISIT4S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<FMatrix>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISIT4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<FMatrix>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISITDS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<FVexKit_Dict>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPointAttrib_IISITD(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PointNum, UPARAM(ref) TArray<FVexKit_Dict>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);


	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISIIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISII(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISIFS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) double& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISIF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) double& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISISS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) FString& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) FString& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISIUS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) FVector2D& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISIU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) FVector2D& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISIVS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) FVector& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISIV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) FVector& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISIPS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) FVector4& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISIP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) FVector4& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISI2S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) FVexKit_Mat2& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISI2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) FVexKit_Mat2& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISI3S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) FVexKit_Mat3& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISI3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) FVexKit_Mat3& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISI4S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) FMatrix& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISI4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) FMatrix& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISIDS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) FVexKit_Dict& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISID(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) FVexKit_Dict& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISITIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<int64>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISITI(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<int64>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISITFS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<double>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISITF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<double>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISITSS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<FString>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISITS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<FString>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISITUS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<FVector2D>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISITU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<FVector2D>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISITVS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<FVector>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISITV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<FVector>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISITPS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<FVector4>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISITP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<FVector4>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISIT2S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<FVexKit_Mat2>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISIT2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<FVexKit_Mat2>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISIT3S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<FVexKit_Mat3>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISIT3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<FVexKit_Mat3>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISIT4S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<FMatrix>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISIT4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<FMatrix>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISITDS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<FVexKit_Dict>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimAttrib_IISITD(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) TArray<FVexKit_Dict>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);


	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIIIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) int64& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIII(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) int64& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIIFS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) double& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIIF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) double& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIISS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FString& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FString& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIIUS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVector2D& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIIU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVector2D& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIIVS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVector& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIIV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVector& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIIPS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVector4& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIIP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVector4& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISII2S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVexKit_Mat2& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISII2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVexKit_Mat2& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISII3S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVexKit_Mat3& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISII3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVexKit_Mat3& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISII4S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FMatrix& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISII4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FMatrix& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIIDS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVexKit_Dict& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIID(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) FVexKit_Dict& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIITIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<int64>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIITI(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<int64>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIITFS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<double>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIITF(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<double>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIITSS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FString>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIITS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FString>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIITUS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVector2D>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIITU(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVector2D>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIITVS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVector>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIITV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVector>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIITPS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVector4>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIITP(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVector4>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIIT2S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVexKit_Mat2>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIIT2(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVexKit_Mat2>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIIT3S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVexKit_Mat3>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIIT3(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVexKit_Mat3>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIIT4S(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FMatrix>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIIT4(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FMatrix>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIITDS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVexKit_Dict>& Value, FString& Mode, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexAttrib_IISIITD(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& AttributeName, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, UPARAM(ref) TArray<FVexKit_Dict>& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	// read attributes.
	template <typename T>
	static void GetAttrib(T& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext);
	template <typename T>
	static void GetVertexAttrib(T& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, int64& Success, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_IISSII(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_FISSII(UPARAM(ref) double& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_SISSII(UPARAM(ref) FString& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_UISSII(UPARAM(ref) FVector2D& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_VISSII(UPARAM(ref) FVector& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_PISSII(UPARAM(ref) FVector4& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_2ISSII(UPARAM(ref) FVexKit_Mat2& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_3ISSII(UPARAM(ref) FVexKit_Mat3& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_4ISSII(UPARAM(ref) FMatrix& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_DISSII(UPARAM(ref) FVexKit_Dict& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_TIISSII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_TFISSII(UPARAM(ref) TArray<double>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_TSISSII(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_TUISSII(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_TVISSII(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_TPISSII(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_T2ISSII(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_T3ISSII(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_T4ISSII(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void GetAttrib_TDISSII(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);


	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_IISI(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_IIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_FISI(UPARAM(ref) double& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_FIS(UPARAM(ref) double& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_SISI(UPARAM(ref) FString& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_SIS(UPARAM(ref) FString& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_UISI(UPARAM(ref) FVector2D& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_UIS(UPARAM(ref) FVector2D& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_VISI(UPARAM(ref) FVector& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_VIS(UPARAM(ref) FVector& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_PISI(UPARAM(ref) FVector4& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_PIS(UPARAM(ref) FVector4& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_2ISI(UPARAM(ref) FVexKit_Mat2& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_2IS(UPARAM(ref) FVexKit_Mat2& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_3ISI(UPARAM(ref) FVexKit_Mat3& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_3IS(UPARAM(ref) FVexKit_Mat3& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_4ISI(UPARAM(ref) FMatrix& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_4IS(UPARAM(ref) FMatrix& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_DISI(UPARAM(ref) FVexKit_Dict& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_DIS(UPARAM(ref) FVexKit_Dict& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_TIISI(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_TIIS(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_TFISI(UPARAM(ref) TArray<double>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_TFIS(UPARAM(ref) TArray<double>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_TSISI(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_TSIS(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_TUISI(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_TUIS(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_TVISI(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_TVIS(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_TPISI(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_TPIS(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_T2ISI(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_T2IS(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_T3ISI(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_T3IS(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_T4ISI(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_T4IS(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_TDISI(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Detail_TDIS(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name,UPARAM(ref) FVexKit_VexContextInstance& VexContext);


	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_IISI(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_FISI(UPARAM(ref) double& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_SISI(UPARAM(ref) FString& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_UISI(UPARAM(ref) FVector2D& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_VISI(UPARAM(ref) FVector& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_PISI(UPARAM(ref) FVector4& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_2ISI(UPARAM(ref) FVexKit_Mat2& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_3ISI(UPARAM(ref) FVexKit_Mat3& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_4ISI(UPARAM(ref) FMatrix& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_DISI(UPARAM(ref) FVexKit_Dict& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_TIISI(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_TFISI(UPARAM(ref) TArray<double>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_TSISI(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_TUISI(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_TVISI(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_TPISI(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_T2ISI(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_T3ISI(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_T4ISI(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Prim_TDISI(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_IISI(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_FISI(UPARAM(ref) double& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_SISI(UPARAM(ref) FString& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_UISI(UPARAM(ref) FVector2D& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_VISI(UPARAM(ref) FVector& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_PISI(UPARAM(ref) FVector4& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_2ISI(UPARAM(ref) FVexKit_Mat2& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_3ISI(UPARAM(ref) FVexKit_Mat3& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_4ISI(UPARAM(ref) FMatrix& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_DISI(UPARAM(ref) FVexKit_Dict& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_TIISI(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_TFISI(UPARAM(ref) TArray<double>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_TSISI(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_TUISI(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_TVISI(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_TPISI(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_T2ISI(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_T3ISI(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_T4ISI(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Point_TDISI(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_IISI(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_IISII(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_FISI(UPARAM(ref) double& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_FISII(UPARAM(ref) double& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_SISI(UPARAM(ref) FString& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_SISII(UPARAM(ref) FString& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_UISI(UPARAM(ref) FVector2D& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_UISII(UPARAM(ref) FVector2D& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_VISI(UPARAM(ref) FVector& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_VISII(UPARAM(ref) FVector& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_PISI(UPARAM(ref) FVector4& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_PISII(UPARAM(ref) FVector4& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_2ISI(UPARAM(ref) FVexKit_Mat2& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_2ISII(UPARAM(ref) FVexKit_Mat2& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_3ISI(UPARAM(ref) FVexKit_Mat3& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_3ISII(UPARAM(ref) FVexKit_Mat3& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_4ISI(UPARAM(ref) FMatrix& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_4ISII(UPARAM(ref) FMatrix& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_DISI(UPARAM(ref) FVexKit_Dict& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_DISII(UPARAM(ref) FVexKit_Dict& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_TIISI(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_TIISII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_TFISI(UPARAM(ref) TArray<double>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_TFISII(UPARAM(ref) TArray<double>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_TSISI(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_TSISII(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_TUISI(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_TUISII(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_TVISI(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_TVISII(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_TPISI(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_TPISII(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_T2ISI(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_T2ISII(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_T3ISI(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_T3ISII(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_T4ISI(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_T4ISII(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_TDISI(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Vertex_TDISII(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_IISSI(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_IISII(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_IISI(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_IISII(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_IISII(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_IISII(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_FISSI(UPARAM(ref) double& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_FISII(UPARAM(ref) double& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_FISI(UPARAM(ref) double& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_FISII(UPARAM(ref) double& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_FISII(UPARAM(ref) double& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_FISII(UPARAM(ref) double& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_SISSI(UPARAM(ref) FString& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_SISII(UPARAM(ref) FString& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_SISI(UPARAM(ref) FString& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_SISII(UPARAM(ref) FString& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_SISII(UPARAM(ref) FString& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_SISII(UPARAM(ref) FString& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_UISSI(UPARAM(ref) FVector2D& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_UISII(UPARAM(ref) FVector2D& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_UISI(UPARAM(ref) FVector2D& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_UISII(UPARAM(ref) FVector2D& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_UISII(UPARAM(ref) FVector2D& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_UISII(UPARAM(ref) FVector2D& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_VISSI(UPARAM(ref) FVector& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_VISII(UPARAM(ref) FVector& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_VISI(UPARAM(ref) FVector& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_VISII(UPARAM(ref) FVector& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_VISII(UPARAM(ref) FVector& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_VISII(UPARAM(ref) FVector& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_PISSI(UPARAM(ref) FVector4& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_PISII(UPARAM(ref) FVector4& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_PISI(UPARAM(ref) FVector4& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_PISII(UPARAM(ref) FVector4& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_PISII(UPARAM(ref) FVector4& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_PISII(UPARAM(ref) FVector4& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_2ISSI(UPARAM(ref) FVexKit_Mat2& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_2ISII(UPARAM(ref) FVexKit_Mat2& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_2ISI(UPARAM(ref) FVexKit_Mat2& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_2ISII(UPARAM(ref) FVexKit_Mat2& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_2ISII(UPARAM(ref) FVexKit_Mat2& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_2ISII(UPARAM(ref) FVexKit_Mat2& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_3ISSI(UPARAM(ref) FVexKit_Mat3& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_3ISII(UPARAM(ref) FVexKit_Mat3& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_3ISI(UPARAM(ref) FVexKit_Mat3& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_3ISII(UPARAM(ref) FVexKit_Mat3& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_3ISII(UPARAM(ref) FVexKit_Mat3& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_3ISII(UPARAM(ref) FVexKit_Mat3& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_4ISSI(UPARAM(ref) FMatrix& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_4ISII(UPARAM(ref) FMatrix& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_4ISI(UPARAM(ref) FMatrix& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_4ISII(UPARAM(ref) FMatrix& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_4ISII(UPARAM(ref) FMatrix& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_4ISII(UPARAM(ref) FMatrix& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_DISSI(UPARAM(ref) FVexKit_Dict& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_DISII(UPARAM(ref) FVexKit_Dict& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_DISI(UPARAM(ref) FVexKit_Dict& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_DISII(UPARAM(ref) FVexKit_Dict& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_DISII(UPARAM(ref) FVexKit_Dict& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_DISII(UPARAM(ref) FVexKit_Dict& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_TIISSI(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_TIISII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_TIISI(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_TIISII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_TIISII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_TIISII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_TFISSI(UPARAM(ref) TArray<double>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_TFISII(UPARAM(ref) TArray<double>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_TFISI(UPARAM(ref) TArray<double>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_TFISII(UPARAM(ref) TArray<double>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_TFISII(UPARAM(ref) TArray<double>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_TFISII(UPARAM(ref) TArray<double>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_TSISSI(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_TSISII(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_TSISI(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_TSISII(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_TSISII(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_TSISII(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_TUISSI(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_TUISII(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_TUISI(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_TUISII(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_TUISII(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_TUISII(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_TVISSI(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_TVISII(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_TVISI(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_TVISII(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_TVISII(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_TVISII(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_TPISSI(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_TPISII(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_TPISI(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_TPISII(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_TPISII(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_TPISII(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_T2ISSI(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_T2ISII(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_T2ISI(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_T2ISII(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_T2ISII(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_T2ISII(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_T3ISSI(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_T3ISII(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_T3ISI(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_T3ISII(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_T3ISII(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_T3ISII(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_T4ISSI(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_T4ISII(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_T4ISI(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_T4ISII(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_T4ISII(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_T4ISII(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Attrib_TDISSI(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& AttribClass,UPARAM(ref) FString& Name,UPARAM(ref) int64& ElementNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_TDISII(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Ignore, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void DetailAttrib_TDISI(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimAttrib_TDISII(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PrimNumber, UPARAM(ref) int64& Success, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointAttrib_TDISII(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& PointNumber, UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexAttrib_TDISII(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FString& Name, UPARAM(ref) int64& LinearVertexIndex,UPARAM(ref) int64& Success,UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	// op for array.

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0TII(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<int64>& Array, UPARAM(ref) int64& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0TITI(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<int64>& Array, UPARAM(ref) TArray<int64>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0TIII(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<int64>& Array, UPARAM(ref) int64& Index, UPARAM(ref) int64& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0TIITI(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<int64>& Array, UPARAM(ref) int64& Index, UPARAM(ref) TArray<int64>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void IsValidIndex_ITII(UPARAM(ref) int64& Result, UPARAM(ref) TArray<int64>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Len_ITI(UPARAM(ref) int64& Result, UPARAM(ref) TArray<int64>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Pop_ITI(UPARAM(ref) int64& Result, UPARAM(ref) TArray<int64>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0TII(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<int64>& Array, UPARAM(ref) int64& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0TITI(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<int64>& Array, UPARAM(ref) TArray<int64>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveIndex_ITII(UPARAM(ref) int64& Result, UPARAM(ref) TArray<int64>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveValue_ITII(UPARAM(ref) int64& Result, UPARAM(ref) TArray<int64>& Array, UPARAM(ref) int64& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0TII(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<int64>& Array, UPARAM(ref) int64& Size, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0TIII(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<int64>& Array, UPARAM(ref) int64& Size, UPARAM(ref) int64& Val, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Reverse_TITI(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) TArray<int64>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_TITIII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) TArray<int64>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_TITIIII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) TArray<int64>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) int64& Step, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0TITI(FVexKit_Void& Result, TArray<int64>& Op0, TArray<int64>& Op1, FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0TFF(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<double>& Array, UPARAM(ref) double& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0TFTF(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<double>& Array, UPARAM(ref) TArray<double>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0TFIF(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<double>& Array, UPARAM(ref) int64& Index, UPARAM(ref) double& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0TFITF(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<double>& Array, UPARAM(ref) int64& Index, UPARAM(ref) TArray<double>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void IsValidIndex_ITFI(UPARAM(ref) int64& Result, UPARAM(ref) TArray<double>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Len_ITF(UPARAM(ref) int64& Result, UPARAM(ref) TArray<double>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Pop_FTF(UPARAM(ref) double& Result, UPARAM(ref) TArray<double>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0TFF(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<double>& Array, UPARAM(ref) double& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0TFTF(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<double>& Array, UPARAM(ref) TArray<double>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveIndex_FTFI(UPARAM(ref) double& Result, UPARAM(ref) TArray<double>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveValue_ITFF(UPARAM(ref) int64& Result, UPARAM(ref) TArray<double>& Array, UPARAM(ref) double& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0TFI(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<double>& Array, UPARAM(ref) int64& Size, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0TFIF(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<double>& Array, UPARAM(ref) int64& Size, UPARAM(ref) double& Val, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Reverse_TFTF(UPARAM(ref) TArray<double>& Result, UPARAM(ref) TArray<double>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_TFTFII(UPARAM(ref) TArray<double>& Result, UPARAM(ref) TArray<double>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_TFTFIII(UPARAM(ref) TArray<double>& Result, UPARAM(ref) TArray<double>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) int64& Step, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0TFTF(FVexKit_Void& Result, TArray<double>& Op0, TArray<double>& Op1, FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0TSS(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FString>& Array, UPARAM(ref) FString& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0TSTS(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FString>& Array, UPARAM(ref) TArray<FString>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0TSIS(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FString>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FString& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0TSITS(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FString>& Array, UPARAM(ref) int64& Index, UPARAM(ref) TArray<FString>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void IsValidIndex_ITSI(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FString>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Len_ITS(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FString>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Pop_STS(UPARAM(ref) FString& Result, UPARAM(ref) TArray<FString>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0TSS(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FString>& Array, UPARAM(ref) FString& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0TSTS(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FString>& Array, UPARAM(ref) TArray<FString>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveIndex_STSI(UPARAM(ref) FString& Result, UPARAM(ref) TArray<FString>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveValue_ITSS(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FString>& Array, UPARAM(ref) FString& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0TSI(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FString>& Array, UPARAM(ref) int64& Size, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0TSIS(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FString>& Array, UPARAM(ref) int64& Size, UPARAM(ref) FString& Val, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Reverse_TSTS(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) TArray<FString>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_TSTSII(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) TArray<FString>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_TSTSIII(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) TArray<FString>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) int64& Step, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0TSTS(FVexKit_Void& Result, TArray<FString>& Op0, TArray<FString>& Op1, FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0TUU(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector2D>& Array, UPARAM(ref) FVector2D& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0TUTU(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector2D>& Array, UPARAM(ref) TArray<FVector2D>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0TUIU(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector2D>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVector2D& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0TUITU(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector2D>& Array, UPARAM(ref) int64& Index, UPARAM(ref) TArray<FVector2D>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void IsValidIndex_ITUI(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FVector2D>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Len_ITU(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FVector2D>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Pop_UTU(UPARAM(ref) FVector2D& Result, UPARAM(ref) TArray<FVector2D>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0TUU(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector2D>& Array, UPARAM(ref) FVector2D& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0TUTU(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector2D>& Array, UPARAM(ref) TArray<FVector2D>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveIndex_UTUI(UPARAM(ref) FVector2D& Result, UPARAM(ref) TArray<FVector2D>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveValue_ITUU(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FVector2D>& Array, UPARAM(ref) FVector2D& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0TUI(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector2D>& Array, UPARAM(ref) int64& Size, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0TUIU(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector2D>& Array, UPARAM(ref) int64& Size, UPARAM(ref) FVector2D& Val, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Reverse_TUTU(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) TArray<FVector2D>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_TUTUII(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) TArray<FVector2D>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_TUTUIII(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) TArray<FVector2D>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) int64& Step, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0TUTU(FVexKit_Void& Result, TArray<FVector2D>& Op0, TArray<FVector2D>& Op1, FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0TVV(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector>& Array, UPARAM(ref) FVector& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0TVTV(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector>& Array, UPARAM(ref) TArray<FVector>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0TVIV(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVector& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0TVITV(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector>& Array, UPARAM(ref) int64& Index, UPARAM(ref) TArray<FVector>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void IsValidIndex_ITVI(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FVector>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Len_ITV(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FVector>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Pop_VTV(UPARAM(ref) FVector& Result, UPARAM(ref) TArray<FVector>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0TVV(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector>& Array, UPARAM(ref) FVector& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0TVTV(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector>& Array, UPARAM(ref) TArray<FVector>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveIndex_VTVI(UPARAM(ref) FVector& Result, UPARAM(ref) TArray<FVector>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveValue_ITVV(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FVector>& Array, UPARAM(ref) FVector& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0TVI(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector>& Array, UPARAM(ref) int64& Size, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0TVIV(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector>& Array, UPARAM(ref) int64& Size, UPARAM(ref) FVector& Val, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Reverse_TVTV(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) TArray<FVector>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_TVTVII(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) TArray<FVector>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_TVTVIII(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) TArray<FVector>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) int64& Step, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0TVTV(FVexKit_Void& Result, TArray<FVector>& Op0, TArray<FVector>& Op1, FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0TPP(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector4>& Array, UPARAM(ref) FVector4& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0TPTP(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector4>& Array, UPARAM(ref) TArray<FVector4>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0TPIP(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector4>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVector4& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0TPITP(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector4>& Array, UPARAM(ref) int64& Index, UPARAM(ref) TArray<FVector4>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void IsValidIndex_ITPI(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FVector4>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Len_ITP(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FVector4>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Pop_PTP(UPARAM(ref) FVector4& Result, UPARAM(ref) TArray<FVector4>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0TPP(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector4>& Array, UPARAM(ref) FVector4& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0TPTP(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector4>& Array, UPARAM(ref) TArray<FVector4>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveIndex_PTPI(UPARAM(ref) FVector4& Result, UPARAM(ref) TArray<FVector4>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveValue_ITPP(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FVector4>& Array, UPARAM(ref) FVector4& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0TPI(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector4>& Array, UPARAM(ref) int64& Size, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0TPIP(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVector4>& Array, UPARAM(ref) int64& Size, UPARAM(ref) FVector4& Val, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Reverse_TPTP(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) TArray<FVector4>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_TPTPII(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) TArray<FVector4>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_TPTPIII(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) TArray<FVector4>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) int64& Step, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0TPTP(FVexKit_Void& Result, TArray<FVector4>& Op0, TArray<FVector4>& Op1, FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0T22(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Mat2>& Array, UPARAM(ref) FVexKit_Mat2& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0T2T2(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Mat2>& Array, UPARAM(ref) TArray<FVexKit_Mat2>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0T2I2(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Mat2>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_Mat2& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0T2IT2(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Mat2>& Array, UPARAM(ref) int64& Index, UPARAM(ref) TArray<FVexKit_Mat2>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void IsValidIndex_IT2I(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FVexKit_Mat2>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Len_IT2(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FVexKit_Mat2>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Pop_2T2(UPARAM(ref) FVexKit_Mat2& Result, UPARAM(ref) TArray<FVexKit_Mat2>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0T22(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Mat2>& Array, UPARAM(ref) FVexKit_Mat2& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0T2T2(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Mat2>& Array, UPARAM(ref) TArray<FVexKit_Mat2>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveIndex_2T2I(UPARAM(ref) FVexKit_Mat2& Result, UPARAM(ref) TArray<FVexKit_Mat2>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveValue_IT22(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FVexKit_Mat2>& Array, UPARAM(ref) FVexKit_Mat2& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0T2I(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Mat2>& Array, UPARAM(ref) int64& Size, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0T2I2(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Mat2>& Array, UPARAM(ref) int64& Size, UPARAM(ref) FVexKit_Mat2& Val, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Reverse_T2T2(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) TArray<FVexKit_Mat2>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_T2T2II(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) TArray<FVexKit_Mat2>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_T2T2III(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) TArray<FVexKit_Mat2>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) int64& Step, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0T2T2(FVexKit_Void& Result, TArray<FVexKit_Mat2>& Op0, TArray<FVexKit_Mat2>& Op1, FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0T33(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Mat3>& Array, UPARAM(ref) FVexKit_Mat3& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0T3T3(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Mat3>& Array, UPARAM(ref) TArray<FVexKit_Mat3>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0T3I3(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Mat3>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_Mat3& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0T3IT3(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Mat3>& Array, UPARAM(ref) int64& Index, UPARAM(ref) TArray<FVexKit_Mat3>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void IsValidIndex_IT3I(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FVexKit_Mat3>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Len_IT3(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FVexKit_Mat3>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Pop_3T3(UPARAM(ref) FVexKit_Mat3& Result, UPARAM(ref) TArray<FVexKit_Mat3>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0T33(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Mat3>& Array, UPARAM(ref) FVexKit_Mat3& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0T3T3(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Mat3>& Array, UPARAM(ref) TArray<FVexKit_Mat3>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveIndex_3T3I(UPARAM(ref) FVexKit_Mat3& Result, UPARAM(ref) TArray<FVexKit_Mat3>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveValue_IT33(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FVexKit_Mat3>& Array, UPARAM(ref) FVexKit_Mat3& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0T3I(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Mat3>& Array, UPARAM(ref) int64& Size, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0T3I3(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Mat3>& Array, UPARAM(ref) int64& Size, UPARAM(ref) FVexKit_Mat3& Val, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Reverse_T3T3(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) TArray<FVexKit_Mat3>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_T3T3II(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) TArray<FVexKit_Mat3>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_T3T3III(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) TArray<FVexKit_Mat3>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) int64& Step, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0T3T3(FVexKit_Void& Result, TArray<FVexKit_Mat3>& Op0, TArray<FVexKit_Mat3>& Op1, FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0T44(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FMatrix>& Array, UPARAM(ref) FMatrix& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0T4T4(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FMatrix>& Array, UPARAM(ref) TArray<FMatrix>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0T4I4(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FMatrix>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FMatrix& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0T4IT4(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FMatrix>& Array, UPARAM(ref) int64& Index, UPARAM(ref) TArray<FMatrix>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void IsValidIndex_IT4I(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FMatrix>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Len_IT4(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FMatrix>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Pop_4T4(UPARAM(ref) FMatrix& Result, UPARAM(ref) TArray<FMatrix>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0T44(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FMatrix>& Array, UPARAM(ref) FMatrix& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0T4T4(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FMatrix>& Array, UPARAM(ref) TArray<FMatrix>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveIndex_4T4I(UPARAM(ref) FMatrix& Result, UPARAM(ref) TArray<FMatrix>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveValue_IT44(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FMatrix>& Array, UPARAM(ref) FMatrix& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0T4I(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FMatrix>& Array, UPARAM(ref) int64& Size, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0T4I4(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FMatrix>& Array, UPARAM(ref) int64& Size, UPARAM(ref) FMatrix& Val, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Reverse_T4T4(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) TArray<FMatrix>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_T4T4II(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) TArray<FMatrix>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_T4T4III(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) TArray<FMatrix>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) int64& Step, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0T4T4(FVexKit_Void& Result, TArray<FMatrix>& Op0, TArray<FMatrix>& Op1, FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0TDD(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Dict>& Array, UPARAM(ref) FVexKit_Dict& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Append_0TDTD(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Dict>& Array, UPARAM(ref) TArray<FVexKit_Dict>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0TDID(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Dict>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_Dict& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Insert_0TDITD(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Dict>& Array, UPARAM(ref) int64& Index, UPARAM(ref) TArray<FVexKit_Dict>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void IsValidIndex_ITDI(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FVexKit_Dict>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Len_ITD(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FVexKit_Dict>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Pop_DTD(UPARAM(ref) FVexKit_Dict& Result, UPARAM(ref) TArray<FVexKit_Dict>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0TDD(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Dict>& Array, UPARAM(ref) FVexKit_Dict& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Push_0TDTD(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Dict>& Array, UPARAM(ref) TArray<FVexKit_Dict>& Values, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveIndex_DTDI(UPARAM(ref) FVexKit_Dict& Result, UPARAM(ref) TArray<FVexKit_Dict>& Array, UPARAM(ref) int64& Index, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveValue_ITDD(UPARAM(ref) int64& Result, UPARAM(ref) TArray<FVexKit_Dict>& Array, UPARAM(ref) FVexKit_Dict& Value, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0TDI(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Dict>& Array, UPARAM(ref) int64& Size, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Resize_0TDID(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) TArray<FVexKit_Dict>& Array, UPARAM(ref) int64& Size, UPARAM(ref) FVexKit_Dict& Val, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Reverse_TDTD(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) TArray<FVexKit_Dict>& Array, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_TDTDII(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) TArray<FVexKit_Dict>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Slice_TDTDIII(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) TArray<FVexKit_Dict>& Array, UPARAM(ref) int64& Start, UPARAM(ref) int64& End, UPARAM(ref) int64& Step, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void OP_EQUAL_0TDTD(FVexKit_Void& Result, TArray<FVexKit_Dict>& Op0, TArray<FVexKit_Dict>& Op1, FVexKit_VexContextInstance& VexContext);


	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TIII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TIIII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) int64& Op2, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TIIIII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) int64& Op2, UPARAM(ref) int64& Op3, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TIIIIII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) int64& Op2, UPARAM(ref) int64& Op3, UPARAM(ref) int64& Op4, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TIIIIIII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) int64& Op2, UPARAM(ref) int64& Op3, UPARAM(ref) int64& Op4, UPARAM(ref) int64& Op5, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TIIIIIIII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) int64& Op2, UPARAM(ref) int64& Op3, UPARAM(ref) int64& Op4, UPARAM(ref) int64& Op5, UPARAM(ref) int64& Op6, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TIIIIIIIII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) int64& Op2, UPARAM(ref) int64& Op3, UPARAM(ref) int64& Op4, UPARAM(ref) int64& Op5, UPARAM(ref) int64& Op6, UPARAM(ref) int64& Op7, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TIIIIIIIIII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) int64& Op2, UPARAM(ref) int64& Op3, UPARAM(ref) int64& Op4, UPARAM(ref) int64& Op5, UPARAM(ref) int64& Op6, UPARAM(ref) int64& Op7, UPARAM(ref) int64& Op8, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TIIIIIIIIIII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Op0, UPARAM(ref) int64& Op1, UPARAM(ref) int64& Op2, UPARAM(ref) int64& Op3, UPARAM(ref) int64& Op4, UPARAM(ref) int64& Op5, UPARAM(ref) int64& Op6, UPARAM(ref) int64& Op7, UPARAM(ref) int64& Op8, UPARAM(ref) int64& Op9, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TFF(UPARAM(ref) TArray<double>& Result, UPARAM(ref) double& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TFFF(UPARAM(ref) TArray<double>& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TFFFF(UPARAM(ref) TArray<double>& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) double& Op2, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TFFFFF(UPARAM(ref) TArray<double>& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) double& Op2, UPARAM(ref) double& Op3, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TFFFFFF(UPARAM(ref) TArray<double>& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) double& Op2, UPARAM(ref) double& Op3, UPARAM(ref) double& Op4, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TFFFFFFF(UPARAM(ref) TArray<double>& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) double& Op2, UPARAM(ref) double& Op3, UPARAM(ref) double& Op4, UPARAM(ref) double& Op5, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TFFFFFFFF(UPARAM(ref) TArray<double>& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) double& Op2, UPARAM(ref) double& Op3, UPARAM(ref) double& Op4, UPARAM(ref) double& Op5, UPARAM(ref) double& Op6, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TFFFFFFFFF(UPARAM(ref) TArray<double>& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) double& Op2, UPARAM(ref) double& Op3, UPARAM(ref) double& Op4, UPARAM(ref) double& Op5, UPARAM(ref) double& Op6, UPARAM(ref) double& Op7, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TFFFFFFFFFF(UPARAM(ref) TArray<double>& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) double& Op2, UPARAM(ref) double& Op3, UPARAM(ref) double& Op4, UPARAM(ref) double& Op5, UPARAM(ref) double& Op6, UPARAM(ref) double& Op7, UPARAM(ref) double& Op8, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TFFFFFFFFFFF(UPARAM(ref) TArray<double>& Result, UPARAM(ref) double& Op0, UPARAM(ref) double& Op1, UPARAM(ref) double& Op2, UPARAM(ref) double& Op3, UPARAM(ref) double& Op4, UPARAM(ref) double& Op5, UPARAM(ref) double& Op6, UPARAM(ref) double& Op7, UPARAM(ref) double& Op8, UPARAM(ref) double& Op9, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TSS(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) FString& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TSSS(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) FString& Op0, UPARAM(ref) FString& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TSSSS(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) FString& Op0, UPARAM(ref) FString& Op1, UPARAM(ref) FString& Op2, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TSSSSS(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) FString& Op0, UPARAM(ref) FString& Op1, UPARAM(ref) FString& Op2, UPARAM(ref) FString& Op3, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TSSSSSS(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) FString& Op0, UPARAM(ref) FString& Op1, UPARAM(ref) FString& Op2, UPARAM(ref) FString& Op3, UPARAM(ref) FString& Op4, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TSSSSSSS(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) FString& Op0, UPARAM(ref) FString& Op1, UPARAM(ref) FString& Op2, UPARAM(ref) FString& Op3, UPARAM(ref) FString& Op4, UPARAM(ref) FString& Op5, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TSSSSSSSS(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) FString& Op0, UPARAM(ref) FString& Op1, UPARAM(ref) FString& Op2, UPARAM(ref) FString& Op3, UPARAM(ref) FString& Op4, UPARAM(ref) FString& Op5, UPARAM(ref) FString& Op6, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TSSSSSSSSS(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) FString& Op0, UPARAM(ref) FString& Op1, UPARAM(ref) FString& Op2, UPARAM(ref) FString& Op3, UPARAM(ref) FString& Op4, UPARAM(ref) FString& Op5, UPARAM(ref) FString& Op6, UPARAM(ref) FString& Op7, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TSSSSSSSSSS(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) FString& Op0, UPARAM(ref) FString& Op1, UPARAM(ref) FString& Op2, UPARAM(ref) FString& Op3, UPARAM(ref) FString& Op4, UPARAM(ref) FString& Op5, UPARAM(ref) FString& Op6, UPARAM(ref) FString& Op7, UPARAM(ref) FString& Op8, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TSSSSSSSSSSS(UPARAM(ref) TArray<FString>& Result, UPARAM(ref) FString& Op0, UPARAM(ref) FString& Op1, UPARAM(ref) FString& Op2, UPARAM(ref) FString& Op3, UPARAM(ref) FString& Op4, UPARAM(ref) FString& Op5, UPARAM(ref) FString& Op6, UPARAM(ref) FString& Op7, UPARAM(ref) FString& Op8, UPARAM(ref) FString& Op9, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TUU(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TUUU(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TUUUU(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVector2D& Op2, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TUUUUU(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVector2D& Op2, UPARAM(ref) FVector2D& Op3, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TUUUUUU(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVector2D& Op2, UPARAM(ref) FVector2D& Op3, UPARAM(ref) FVector2D& Op4, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TUUUUUUU(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVector2D& Op2, UPARAM(ref) FVector2D& Op3, UPARAM(ref) FVector2D& Op4, UPARAM(ref) FVector2D& Op5, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TUUUUUUUU(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVector2D& Op2, UPARAM(ref) FVector2D& Op3, UPARAM(ref) FVector2D& Op4, UPARAM(ref) FVector2D& Op5, UPARAM(ref) FVector2D& Op6, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TUUUUUUUUU(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVector2D& Op2, UPARAM(ref) FVector2D& Op3, UPARAM(ref) FVector2D& Op4, UPARAM(ref) FVector2D& Op5, UPARAM(ref) FVector2D& Op6, UPARAM(ref) FVector2D& Op7, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TUUUUUUUUUU(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVector2D& Op2, UPARAM(ref) FVector2D& Op3, UPARAM(ref) FVector2D& Op4, UPARAM(ref) FVector2D& Op5, UPARAM(ref) FVector2D& Op6, UPARAM(ref) FVector2D& Op7, UPARAM(ref) FVector2D& Op8, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TUUUUUUUUUUU(UPARAM(ref) TArray<FVector2D>& Result, UPARAM(ref) FVector2D& Op0, UPARAM(ref) FVector2D& Op1, UPARAM(ref) FVector2D& Op2, UPARAM(ref) FVector2D& Op3, UPARAM(ref) FVector2D& Op4, UPARAM(ref) FVector2D& Op5, UPARAM(ref) FVector2D& Op6, UPARAM(ref) FVector2D& Op7, UPARAM(ref) FVector2D& Op8, UPARAM(ref) FVector2D& Op9, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TVV(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TVVV(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TVVVV(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVector& Op2, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TVVVVV(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVector& Op2, UPARAM(ref) FVector& Op3, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TVVVVVV(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVector& Op2, UPARAM(ref) FVector& Op3, UPARAM(ref) FVector& Op4, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TVVVVVVV(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVector& Op2, UPARAM(ref) FVector& Op3, UPARAM(ref) FVector& Op4, UPARAM(ref) FVector& Op5, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TVVVVVVVV(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVector& Op2, UPARAM(ref) FVector& Op3, UPARAM(ref) FVector& Op4, UPARAM(ref) FVector& Op5, UPARAM(ref) FVector& Op6, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TVVVVVVVVV(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVector& Op2, UPARAM(ref) FVector& Op3, UPARAM(ref) FVector& Op4, UPARAM(ref) FVector& Op5, UPARAM(ref) FVector& Op6, UPARAM(ref) FVector& Op7, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TVVVVVVVVVV(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVector& Op2, UPARAM(ref) FVector& Op3, UPARAM(ref) FVector& Op4, UPARAM(ref) FVector& Op5, UPARAM(ref) FVector& Op6, UPARAM(ref) FVector& Op7, UPARAM(ref) FVector& Op8, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TVVVVVVVVVVV(UPARAM(ref) TArray<FVector>& Result, UPARAM(ref) FVector& Op0, UPARAM(ref) FVector& Op1, UPARAM(ref) FVector& Op2, UPARAM(ref) FVector& Op3, UPARAM(ref) FVector& Op4, UPARAM(ref) FVector& Op5, UPARAM(ref) FVector& Op6, UPARAM(ref) FVector& Op7, UPARAM(ref) FVector& Op8, UPARAM(ref) FVector& Op9, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TPP(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TPPP(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TPPPP(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVector4& Op2, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TPPPPP(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVector4& Op2, UPARAM(ref) FVector4& Op3, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TPPPPPP(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVector4& Op2, UPARAM(ref) FVector4& Op3, UPARAM(ref) FVector4& Op4, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TPPPPPPP(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVector4& Op2, UPARAM(ref) FVector4& Op3, UPARAM(ref) FVector4& Op4, UPARAM(ref) FVector4& Op5, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TPPPPPPPP(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVector4& Op2, UPARAM(ref) FVector4& Op3, UPARAM(ref) FVector4& Op4, UPARAM(ref) FVector4& Op5, UPARAM(ref) FVector4& Op6, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TPPPPPPPPP(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVector4& Op2, UPARAM(ref) FVector4& Op3, UPARAM(ref) FVector4& Op4, UPARAM(ref) FVector4& Op5, UPARAM(ref) FVector4& Op6, UPARAM(ref) FVector4& Op7, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TPPPPPPPPPP(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVector4& Op2, UPARAM(ref) FVector4& Op3, UPARAM(ref) FVector4& Op4, UPARAM(ref) FVector4& Op5, UPARAM(ref) FVector4& Op6, UPARAM(ref) FVector4& Op7, UPARAM(ref) FVector4& Op8, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TPPPPPPPPPPP(UPARAM(ref) TArray<FVector4>& Result, UPARAM(ref) FVector4& Op0, UPARAM(ref) FVector4& Op1, UPARAM(ref) FVector4& Op2, UPARAM(ref) FVector4& Op3, UPARAM(ref) FVector4& Op4, UPARAM(ref) FVector4& Op5, UPARAM(ref) FVector4& Op6, UPARAM(ref) FVector4& Op7, UPARAM(ref) FVector4& Op8, UPARAM(ref) FVector4& Op9, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T22(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) FVexKit_Mat2& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T222(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) FVexKit_Mat2& Op0, UPARAM(ref) FVexKit_Mat2& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T2222(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) FVexKit_Mat2& Op0, UPARAM(ref) FVexKit_Mat2& Op1, UPARAM(ref) FVexKit_Mat2& Op2, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T22222(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) FVexKit_Mat2& Op0, UPARAM(ref) FVexKit_Mat2& Op1, UPARAM(ref) FVexKit_Mat2& Op2, UPARAM(ref) FVexKit_Mat2& Op3, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T222222(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) FVexKit_Mat2& Op0, UPARAM(ref) FVexKit_Mat2& Op1, UPARAM(ref) FVexKit_Mat2& Op2, UPARAM(ref) FVexKit_Mat2& Op3, UPARAM(ref) FVexKit_Mat2& Op4, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T2222222(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) FVexKit_Mat2& Op0, UPARAM(ref) FVexKit_Mat2& Op1, UPARAM(ref) FVexKit_Mat2& Op2, UPARAM(ref) FVexKit_Mat2& Op3, UPARAM(ref) FVexKit_Mat2& Op4, UPARAM(ref) FVexKit_Mat2& Op5, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T22222222(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) FVexKit_Mat2& Op0, UPARAM(ref) FVexKit_Mat2& Op1, UPARAM(ref) FVexKit_Mat2& Op2, UPARAM(ref) FVexKit_Mat2& Op3, UPARAM(ref) FVexKit_Mat2& Op4, UPARAM(ref) FVexKit_Mat2& Op5, UPARAM(ref) FVexKit_Mat2& Op6, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T222222222(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) FVexKit_Mat2& Op0, UPARAM(ref) FVexKit_Mat2& Op1, UPARAM(ref) FVexKit_Mat2& Op2, UPARAM(ref) FVexKit_Mat2& Op3, UPARAM(ref) FVexKit_Mat2& Op4, UPARAM(ref) FVexKit_Mat2& Op5, UPARAM(ref) FVexKit_Mat2& Op6, UPARAM(ref) FVexKit_Mat2& Op7, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T2222222222(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) FVexKit_Mat2& Op0, UPARAM(ref) FVexKit_Mat2& Op1, UPARAM(ref) FVexKit_Mat2& Op2, UPARAM(ref) FVexKit_Mat2& Op3, UPARAM(ref) FVexKit_Mat2& Op4, UPARAM(ref) FVexKit_Mat2& Op5, UPARAM(ref) FVexKit_Mat2& Op6, UPARAM(ref) FVexKit_Mat2& Op7, UPARAM(ref) FVexKit_Mat2& Op8, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T22222222222(UPARAM(ref) TArray<FVexKit_Mat2>& Result, UPARAM(ref) FVexKit_Mat2& Op0, UPARAM(ref) FVexKit_Mat2& Op1, UPARAM(ref) FVexKit_Mat2& Op2, UPARAM(ref) FVexKit_Mat2& Op3, UPARAM(ref) FVexKit_Mat2& Op4, UPARAM(ref) FVexKit_Mat2& Op5, UPARAM(ref) FVexKit_Mat2& Op6, UPARAM(ref) FVexKit_Mat2& Op7, UPARAM(ref) FVexKit_Mat2& Op8, UPARAM(ref) FVexKit_Mat2& Op9, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T33(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) FVexKit_Mat3& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T333(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) FVexKit_Mat3& Op0, UPARAM(ref) FVexKit_Mat3& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T3333(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) FVexKit_Mat3& Op0, UPARAM(ref) FVexKit_Mat3& Op1, UPARAM(ref) FVexKit_Mat3& Op2, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T33333(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) FVexKit_Mat3& Op0, UPARAM(ref) FVexKit_Mat3& Op1, UPARAM(ref) FVexKit_Mat3& Op2, UPARAM(ref) FVexKit_Mat3& Op3, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T333333(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) FVexKit_Mat3& Op0, UPARAM(ref) FVexKit_Mat3& Op1, UPARAM(ref) FVexKit_Mat3& Op2, UPARAM(ref) FVexKit_Mat3& Op3, UPARAM(ref) FVexKit_Mat3& Op4, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T3333333(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) FVexKit_Mat3& Op0, UPARAM(ref) FVexKit_Mat3& Op1, UPARAM(ref) FVexKit_Mat3& Op2, UPARAM(ref) FVexKit_Mat3& Op3, UPARAM(ref) FVexKit_Mat3& Op4, UPARAM(ref) FVexKit_Mat3& Op5, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T33333333(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) FVexKit_Mat3& Op0, UPARAM(ref) FVexKit_Mat3& Op1, UPARAM(ref) FVexKit_Mat3& Op2, UPARAM(ref) FVexKit_Mat3& Op3, UPARAM(ref) FVexKit_Mat3& Op4, UPARAM(ref) FVexKit_Mat3& Op5, UPARAM(ref) FVexKit_Mat3& Op6, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T333333333(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) FVexKit_Mat3& Op0, UPARAM(ref) FVexKit_Mat3& Op1, UPARAM(ref) FVexKit_Mat3& Op2, UPARAM(ref) FVexKit_Mat3& Op3, UPARAM(ref) FVexKit_Mat3& Op4, UPARAM(ref) FVexKit_Mat3& Op5, UPARAM(ref) FVexKit_Mat3& Op6, UPARAM(ref) FVexKit_Mat3& Op7, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T3333333333(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) FVexKit_Mat3& Op0, UPARAM(ref) FVexKit_Mat3& Op1, UPARAM(ref) FVexKit_Mat3& Op2, UPARAM(ref) FVexKit_Mat3& Op3, UPARAM(ref) FVexKit_Mat3& Op4, UPARAM(ref) FVexKit_Mat3& Op5, UPARAM(ref) FVexKit_Mat3& Op6, UPARAM(ref) FVexKit_Mat3& Op7, UPARAM(ref) FVexKit_Mat3& Op8, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T33333333333(UPARAM(ref) TArray<FVexKit_Mat3>& Result, UPARAM(ref) FVexKit_Mat3& Op0, UPARAM(ref) FVexKit_Mat3& Op1, UPARAM(ref) FVexKit_Mat3& Op2, UPARAM(ref) FVexKit_Mat3& Op3, UPARAM(ref) FVexKit_Mat3& Op4, UPARAM(ref) FVexKit_Mat3& Op5, UPARAM(ref) FVexKit_Mat3& Op6, UPARAM(ref) FVexKit_Mat3& Op7, UPARAM(ref) FVexKit_Mat3& Op8, UPARAM(ref) FVexKit_Mat3& Op9, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T44(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) FMatrix& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T444(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) FMatrix& Op0, UPARAM(ref) FMatrix& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T4444(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) FMatrix& Op0, UPARAM(ref) FMatrix& Op1, UPARAM(ref) FMatrix& Op2, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T44444(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) FMatrix& Op0, UPARAM(ref) FMatrix& Op1, UPARAM(ref) FMatrix& Op2, UPARAM(ref) FMatrix& Op3, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T444444(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) FMatrix& Op0, UPARAM(ref) FMatrix& Op1, UPARAM(ref) FMatrix& Op2, UPARAM(ref) FMatrix& Op3, UPARAM(ref) FMatrix& Op4, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T4444444(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) FMatrix& Op0, UPARAM(ref) FMatrix& Op1, UPARAM(ref) FMatrix& Op2, UPARAM(ref) FMatrix& Op3, UPARAM(ref) FMatrix& Op4, UPARAM(ref) FMatrix& Op5, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T44444444(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) FMatrix& Op0, UPARAM(ref) FMatrix& Op1, UPARAM(ref) FMatrix& Op2, UPARAM(ref) FMatrix& Op3, UPARAM(ref) FMatrix& Op4, UPARAM(ref) FMatrix& Op5, UPARAM(ref) FMatrix& Op6, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T444444444(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) FMatrix& Op0, UPARAM(ref) FMatrix& Op1, UPARAM(ref) FMatrix& Op2, UPARAM(ref) FMatrix& Op3, UPARAM(ref) FMatrix& Op4, UPARAM(ref) FMatrix& Op5, UPARAM(ref) FMatrix& Op6, UPARAM(ref) FMatrix& Op7, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T4444444444(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) FMatrix& Op0, UPARAM(ref) FMatrix& Op1, UPARAM(ref) FMatrix& Op2, UPARAM(ref) FMatrix& Op3, UPARAM(ref) FMatrix& Op4, UPARAM(ref) FMatrix& Op5, UPARAM(ref) FMatrix& Op6, UPARAM(ref) FMatrix& Op7, UPARAM(ref) FMatrix& Op8, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_T44444444444(UPARAM(ref) TArray<FMatrix>& Result, UPARAM(ref) FMatrix& Op0, UPARAM(ref) FMatrix& Op1, UPARAM(ref) FMatrix& Op2, UPARAM(ref) FMatrix& Op3, UPARAM(ref) FMatrix& Op4, UPARAM(ref) FMatrix& Op5, UPARAM(ref) FMatrix& Op6, UPARAM(ref) FMatrix& Op7, UPARAM(ref) FMatrix& Op8, UPARAM(ref) FMatrix& Op9, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TDD(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) FVexKit_Dict& Op0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TDDD(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) FVexKit_Dict& Op0, UPARAM(ref) FVexKit_Dict& Op1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TDDDD(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) FVexKit_Dict& Op0, UPARAM(ref) FVexKit_Dict& Op1, UPARAM(ref) FVexKit_Dict& Op2, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TDDDDD(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) FVexKit_Dict& Op0, UPARAM(ref) FVexKit_Dict& Op1, UPARAM(ref) FVexKit_Dict& Op2, UPARAM(ref) FVexKit_Dict& Op3, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TDDDDDD(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) FVexKit_Dict& Op0, UPARAM(ref) FVexKit_Dict& Op1, UPARAM(ref) FVexKit_Dict& Op2, UPARAM(ref) FVexKit_Dict& Op3, UPARAM(ref) FVexKit_Dict& Op4, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TDDDDDDD(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) FVexKit_Dict& Op0, UPARAM(ref) FVexKit_Dict& Op1, UPARAM(ref) FVexKit_Dict& Op2, UPARAM(ref) FVexKit_Dict& Op3, UPARAM(ref) FVexKit_Dict& Op4, UPARAM(ref) FVexKit_Dict& Op5, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TDDDDDDDD(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) FVexKit_Dict& Op0, UPARAM(ref) FVexKit_Dict& Op1, UPARAM(ref) FVexKit_Dict& Op2, UPARAM(ref) FVexKit_Dict& Op3, UPARAM(ref) FVexKit_Dict& Op4, UPARAM(ref) FVexKit_Dict& Op5, UPARAM(ref) FVexKit_Dict& Op6, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TDDDDDDDDD(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) FVexKit_Dict& Op0, UPARAM(ref) FVexKit_Dict& Op1, UPARAM(ref) FVexKit_Dict& Op2, UPARAM(ref) FVexKit_Dict& Op3, UPARAM(ref) FVexKit_Dict& Op4, UPARAM(ref) FVexKit_Dict& Op5, UPARAM(ref) FVexKit_Dict& Op6, UPARAM(ref) FVexKit_Dict& Op7, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TDDDDDDDDDD(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) FVexKit_Dict& Op0, UPARAM(ref) FVexKit_Dict& Op1, UPARAM(ref) FVexKit_Dict& Op2, UPARAM(ref) FVexKit_Dict& Op3, UPARAM(ref) FVexKit_Dict& Op4, UPARAM(ref) FVexKit_Dict& Op5, UPARAM(ref) FVexKit_Dict& Op6, UPARAM(ref) FVexKit_Dict& Op7, UPARAM(ref) FVexKit_Dict& Op8, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Array_TDDDDDDDDDDD(UPARAM(ref) TArray<FVexKit_Dict>& Result, UPARAM(ref) FVexKit_Dict& Op0, UPARAM(ref) FVexKit_Dict& Op1, UPARAM(ref) FVexKit_Dict& Op2, UPARAM(ref) FVexKit_Dict& Op3, UPARAM(ref) FVexKit_Dict& Op4, UPARAM(ref) FVexKit_Dict& Op5, UPARAM(ref) FVexKit_Dict& Op6, UPARAM(ref) FVexKit_Dict& Op7, UPARAM(ref) FVexKit_Dict& Op8, UPARAM(ref) FVexKit_Dict& Op9, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	// op for math.
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Abs_II(UPARAM(ref) int64& Result, UPARAM(ref) int64& N, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Abs_FF(UPARAM(ref) double& Result, UPARAM(ref) double& N, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Abs_VV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& N, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void ACos_FF(UPARAM(ref) double& Result, UPARAM(ref) double& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void ACos_UU(UPARAM(ref) FVector2D& Result, UPARAM(ref) FVector2D& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void ACos_VV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void ACos_PP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void ASin_FF(UPARAM(ref) double& Result, UPARAM(ref) double& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void ASin_UU(UPARAM(ref) FVector2D& Result, UPARAM(ref) FVector2D& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void ASin_VV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void ASin_PP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void ATan_FF(UPARAM(ref) double& Result, UPARAM(ref) double& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void ATan_FFF(UPARAM(ref) double& Result, UPARAM(ref) double& Y, UPARAM(ref) double& X, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
    static void ATan2_FFF(UPARAM(ref) double& Result, UPARAM(ref) double& Y, UPARAM(ref) double& X, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void ATan_VV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Ceil_FF(UPARAM(ref) double& Result, UPARAM(ref) double& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Ceil_VV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Floor_FF(UPARAM(ref) double& Result, UPARAM(ref) double& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Floor_VV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Sqrt_FF(UPARAM(ref) double& Result, UPARAM(ref) double& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Sqrt_VV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Pow_FFF(UPARAM(ref) double& Result, UPARAM(ref) double& V, UPARAM(ref) double& Exponent, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Pow_VVF(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) double& Exponent, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Cos_FF(UPARAM(ref) double& Result, UPARAM(ref) double& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Cos_UU(UPARAM(ref) FVector2D& Result, UPARAM(ref) FVector2D& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Cos_VV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Cos_PP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Sin_FF(UPARAM(ref) double& Result, UPARAM(ref) double& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Sin_UU(UPARAM(ref) FVector2D& Result, UPARAM(ref) FVector2D& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Sin_VV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Sin_PP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Tan_FF(UPARAM(ref) double& Result, UPARAM(ref) double& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Tan_UU(UPARAM(ref) FVector2D& Result, UPARAM(ref) FVector2D& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Tan_VV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Tan_PP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Trunc_FF(UPARAM(ref) double& Result, UPARAM(ref) double& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Trunc_UU(UPARAM(ref) FVector2D& Result, UPARAM(ref) FVector2D& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Trunc_VV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Trunc_PP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Cross_VVV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& A, UPARAM(ref) FVector& B, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Dot_FUU(UPARAM(ref) double& Result, UPARAM(ref) FVector2D& A, UPARAM(ref) FVector2D& B, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Dot_FVV(UPARAM(ref) double& Result, UPARAM(ref) FVector& A, UPARAM(ref) FVector& B, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Dot_FPP(UPARAM(ref) double& Result, UPARAM(ref) FVector4& A, UPARAM(ref) FVector4& B, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Exp_FF(UPARAM(ref) double& Result, UPARAM(ref) double& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Exp_UU(UPARAM(ref) FVector2D& Result, UPARAM(ref) FVector2D& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Exp_VV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Exp_PP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Frac_FF(UPARAM(ref) double& Result, UPARAM(ref) double& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Frac_UU(UPARAM(ref) FVector2D& Result, UPARAM(ref) FVector2D& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Frac_VV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Frac_PP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Length_FF(UPARAM(ref) double& Result, UPARAM(ref) double& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Length_FU(UPARAM(ref) double& Result, UPARAM(ref) FVector2D& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Length_FV(UPARAM(ref) double& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Length_FP(UPARAM(ref) double& Result, UPARAM(ref) FVector4& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Length2_FU(UPARAM(ref) double& Result, UPARAM(ref) FVector2D& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Length2_FV(UPARAM(ref) double& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Length2_FP(UPARAM(ref) double& Result, UPARAM(ref) FVector4& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Log_FF(UPARAM(ref) double& Result, UPARAM(ref) double& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Log_UU(UPARAM(ref) FVector2D& Result, UPARAM(ref) FVector2D& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Log_VV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Log_PP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Log10_FF(UPARAM(ref) double& Result, UPARAM(ref) double& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Log10_UU(UPARAM(ref) FVector2D& Result, UPARAM(ref) FVector2D& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Log10_VV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Log10_PP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Normalize_VV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void QDistance_FPP(UPARAM(ref) double& Result, UPARAM(ref) FVector4& V1, UPARAM(ref) FVector4& V2, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void QInvert_PP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& V1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void QMultiply_PPP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& V1, UPARAM(ref) FVector4& V2, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void QRotate_PPP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& V1, UPARAM(ref) FVector4& V2, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Sign_II(UPARAM(ref) int64& Result, UPARAM(ref) int64& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Sign_FF(UPARAM(ref) double& Result, UPARAM(ref) double& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Sign_UU(UPARAM(ref) FVector2D& Result, UPARAM(ref) FVector2D& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Sign_VV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Sign_PP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Radians_FF(UPARAM(ref) double& Result, UPARAM(ref) double& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Radians_UU(UPARAM(ref) FVector2D& Result, UPARAM(ref) FVector2D& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Radians_VV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Radians_PP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Degrees_FF(UPARAM(ref) double& Result, UPARAM(ref) double& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Degrees_UU(UPARAM(ref) FVector2D& Result, UPARAM(ref) FVector2D& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Degrees_VV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Degrees_PP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& V, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Rand_FF(UPARAM(ref) double& Result, UPARAM(ref) double& Seed, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Fit_FFFFFF(UPARAM(ref) double& Result, UPARAM(ref) double& value, UPARAM(ref) double& omin, UPARAM(ref) double& omax, UPARAM(ref) double& nmin, UPARAM(ref) double& nmax, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Fit_UUUUUU(UPARAM(ref) FVector2D& Result, UPARAM(ref) FVector2D& value, UPARAM(ref) FVector2D& omin, UPARAM(ref) FVector2D& omax, UPARAM(ref) FVector2D& nmin, UPARAM(ref) FVector2D& nmax, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Fit_VVVVVV(UPARAM(ref) FVector& Result, UPARAM(ref) FVector& value, UPARAM(ref) FVector& omin, UPARAM(ref) FVector& omax, UPARAM(ref) FVector& nmin, UPARAM(ref) FVector& nmax, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Fit_PPPPPP(UPARAM(ref) FVector4& Result, UPARAM(ref) FVector4& value, UPARAM(ref) FVector4& omin, UPARAM(ref) FVector4& omax, UPARAM(ref) FVector4& nmin, UPARAM(ref) FVector4& nmax, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	// op for geometry.
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPoint_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) int64& PointNumber, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPoint_IIV(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FVector& Pos, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemovePoint_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) int64& PointNumber, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemovePoint_IIII(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) int64& PointNumber,UPARAM(ref) int64& AndPrims, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemovePrim_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) int64& PrimNumber, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemovePrim_IIII(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) int64& PrimNumber,UPARAM(ref) int64& AndPoints, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void RemoveVertex_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) int64& LinearVertexIndex, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrim_IIS(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Type, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrim_IISI(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Type, UPARAM(ref) int64& Pt0, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrim_IISTI(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Type, UPARAM(ref) TArray<int64>& Points, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrim_IISII(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Type, UPARAM(ref) int64& Pt0,UPARAM(ref) int64& Pt1, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrim_IISIII(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Type, UPARAM(ref) int64& Pt0,UPARAM(ref) int64& Pt1,UPARAM(ref) int64& Pt2, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrim_IISIIII(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Type, UPARAM(ref) int64& Pt0,UPARAM(ref) int64& Pt1,UPARAM(ref) int64& Pt2,UPARAM(ref) int64& Pt3, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrim_IISIIIIIIII(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Type, UPARAM(ref) int64& Pt0,UPARAM(ref) int64& Pt1,UPARAM(ref) int64& Pt2,UPARAM(ref) int64& Pt3,UPARAM(ref) int64& Pt4,UPARAM(ref) int64& Pt5,UPARAM(ref) int64& Pt6,UPARAM(ref) int64& Pt7, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrim_0IISITI(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Type, UPARAM(ref) int64& Pt0, UPARAM(ref) TArray<int64>& Vertices, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrim_0IISTITI(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Type, UPARAM(ref) TArray<int64>& Points, UPARAM(ref) TArray<int64>& Vertices, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrim_0IISIITI(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Type, UPARAM(ref) int64& Pt0, UPARAM(ref) int64& Pt1, UPARAM(ref) TArray<int64>& Vertices, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrim_0IISIIITI(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Type, UPARAM(ref) int64& Pt0, UPARAM(ref) int64& Pt1, UPARAM(ref) int64& Pt2, UPARAM(ref) TArray<int64>& Vertices, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrim_0IISIIIITI(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Type, UPARAM(ref) int64& Pt0, UPARAM(ref) int64& Pt1, UPARAM(ref) int64& Pt2, UPARAM(ref) int64& Pt3, UPARAM(ref) TArray<int64>& Vertices, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddPrim_0IISIIIIIIIITI(UPARAM(ref) FVexKit_Void& Result, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& GeoHandle, UPARAM(ref) FString& Type, UPARAM(ref) int64& Pt0, UPARAM(ref) int64& Pt1, UPARAM(ref) int64& Pt2, UPARAM(ref) int64& Pt3,UPARAM(ref) int64& Pt4,UPARAM(ref) int64& Pt5,UPARAM(ref) int64& Pt6,UPARAM(ref) int64& Pt7, UPARAM(ref) TArray<int64>& Vertices, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void AddVertex_IIII(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& PointNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetVertexPoint_IIIII(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) int64& Prim, UPARAM(ref) int64& VtxToPrim, UPARAM(ref) int64& PointNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void SetPrimVertex_IIIII(UPARAM(ref) int64& Result, UPARAM(ref) int64& GeoHandle, UPARAM(ref) int64& Prim, UPARAM(ref) int64& VtxToPrim, UPARAM(ref) int64& PointNum, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void NPoints_II(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void NPrimitives_II(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void NVertices_II(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointPrims_TIII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) int64& PtNum, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointVertex_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) int64& PtNum, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PointVertices_TIII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) int64& PtNum, FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimPoint_IIII(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimPoints_TIII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) int64& PrimNum,FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimVertex_IIII(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimVertexCount_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) int64& PrimNum, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void PrimVertices_TIII(UPARAM(ref) TArray<int64>& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) int64& PrimNum, FVexKit_VexContextInstance& VexContext);

	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexIndex_IIII(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) int64& PrimNum, UPARAM(ref) int64& VertexNum, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexPoint_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexPrim_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexPrimIndex_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexNext_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void VertexPrev_III(UPARAM(ref) int64& Result, UPARAM(ref) int64& Geometry, UPARAM(ref) int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext);

	// op for channel
	UFUNCTION(BlueprintCallable, Category="VexKit")
    static void CH_SS(UPARAM(ref) FString& Result, UPARAM(ref) FString& Channel, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CHI_IS(UPARAM(ref) int64& Result, UPARAM(ref) FString& Channel, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CHF_FS(UPARAM(ref) double& Result, UPARAM(ref) FString& Channel, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CHS_SS(UPARAM(ref) FString& Result, UPARAM(ref) FString& Channel, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CHU_US(UPARAM(ref) FVector2D& Result, UPARAM(ref) FString& Channel, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CHV_VS(UPARAM(ref) FVector& Result, UPARAM(ref) FString& Channel, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CHP_PS(UPARAM(ref) FVector4& Result, UPARAM(ref) FString& Channel, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CH2_2S(UPARAM(ref) FVexKit_Mat2& Result, UPARAM(ref) FString& Channel, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CH3_3S(UPARAM(ref) FVexKit_Mat3& Result, UPARAM(ref) FString& Channel, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void CH4_4S(UPARAM(ref) FMatrix& Result, UPARAM(ref) FString& Channel, FVexKit_VexContextInstance& VexContext);
	template<typename T>
	static void CH(T& Result, FString& Channel, FVexKit_VexContextInstance& VexContext);

	// op for set
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Set_UFF(UPARAM(ref) FVector2D& Result, UPARAM(ref) double& V1, UPARAM(ref) double& V2, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Set_VFFF(UPARAM(ref) FVector& Result, UPARAM(ref) double& V1, UPARAM(ref) double& V2, UPARAM(ref) double& V3, FVexKit_VexContextInstance& VexContext);
	UFUNCTION(BlueprintCallable, Category="VexKit")
	static void Set_PFFFF(UPARAM(ref) FVector4& Result, UPARAM(ref) double& V1, UPARAM(ref) double& V2, UPARAM(ref) double& V3, UPARAM(ref) double& V4, FVexKit_VexContextInstance& VexContext);
};


UE_ENABLE_OPTIMIZATION
