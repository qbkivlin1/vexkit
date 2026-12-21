#include "VexKitFunctionLibrary.h"

#include "StructUtils/InstancedStruct.h"
#include <type_traits>

namespace
{
	template <typename T>
	void InitInstancedStructFromValue_Library(const UScriptStruct* ScriptStruct, const T& Value, FInstancedStruct& OutStruct)
	{
		if (!ScriptStruct)
		{
			return;
		}

		OutStruct.InitializeAs(ScriptStruct);
		uint8* Memory = OutStruct.GetMutableMemory();
		if (!Memory)
		{
			return;
		}

		if constexpr (std::is_same_v<T, int64>)
		{
			if (ScriptStruct == FVexKit_Int::StaticStruct())
			{
				reinterpret_cast<FVexKit_Int*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, double>)
		{
			if (ScriptStruct == FVexKit_Float::StaticStruct())
			{
				reinterpret_cast<FVexKit_Float*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, FString>)
		{
			if (ScriptStruct == FVexKit_String::StaticStruct())
			{
				reinterpret_cast<FVexKit_String*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<int64>>)
		{
			if (ScriptStruct == FVexKit_IntArray::StaticStruct())
			{
				reinterpret_cast<FVexKit_IntArray*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<double>>)
		{
			if (ScriptStruct == FVexKit_FloatArray::StaticStruct())
			{
				reinterpret_cast<FVexKit_FloatArray*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<FString>>)
		{
			if (ScriptStruct == FVexKit_StringArray::StaticStruct())
			{
				reinterpret_cast<FVexKit_StringArray*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<FVector2D>>)
		{
			if (ScriptStruct == FVexKit_Vec2Array::StaticStruct())
			{
				reinterpret_cast<FVexKit_Vec2Array*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<FVector>>)
		{
			if (ScriptStruct == FVexKit_Vec3Array::StaticStruct())
			{
				reinterpret_cast<FVexKit_Vec3Array*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<FVector4>>)
		{
			if (ScriptStruct == FVexKit_Vec4Array::StaticStruct())
			{
				reinterpret_cast<FVexKit_Vec4Array*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<FVexKit_Mat2>>)
		{
			if (ScriptStruct == FVexKit_Mat2Array::StaticStruct())
			{
				reinterpret_cast<FVexKit_Mat2Array*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<FVexKit_Mat3>>)
		{
			if (ScriptStruct == FVexKit_Mat3Array::StaticStruct())
			{
				reinterpret_cast<FVexKit_Mat3Array*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<FMatrix>>)
		{
			if (ScriptStruct == FVexKit_Mat4Array::StaticStruct())
			{
				const TArray<FVexKit_Mat4>& ValueAsMat4 = *reinterpret_cast<const TArray<FVexKit_Mat4>*>(&Value);
				reinterpret_cast<FVexKit_Mat4Array*>(Memory)->Value = ValueAsMat4;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<FVexKit_Dict>>)
		{
			if (ScriptStruct == FVexKit_DictArray::StaticStruct())
			{
				reinterpret_cast<FVexKit_DictArray*>(Memory)->Value = Value;
				return;
			}
		}
		else if constexpr (std::is_same_v<T, TArray<FVexKit_Void>>)
		{
			if (ScriptStruct == FVexKit_VoidArray::StaticStruct())
			{
				reinterpret_cast<FVexKit_VoidArray*>(Memory)->Value = Value;
				return;
			}
		}

		ScriptStruct->CopyScriptStruct(Memory, reinterpret_cast<const uint8*>(&Value));
	}
}

UE_DISABLE_OPTIMIZATION

void UVexKitFunctionLibrary::OP_MINUS_III(int64& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 - Op1;
}

void UVexKitFunctionLibrary::OP_PLUS_III(int64& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 + Op1;
}

void UVexKitFunctionLibrary::OP_MINUS_EQUAL_0II(FVexKit_Void& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 -= Op1;
}

void UVexKitFunctionLibrary::OP_PLUS_EQUAL_0II(FVexKit_Void& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 += Op1;
}

void UVexKitFunctionLibrary::OP_MOD_III(int64& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 % Op1;
}

void UVexKitFunctionLibrary::OP_MOD_EQUAL_0II(FVexKit_Void& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 %= Op1;
}

void UVexKitFunctionLibrary::OP_SLASH_III(int64& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 / Op1;
}

void UVexKitFunctionLibrary::OP_STAR_III(int64& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 * Op1;
}

void UVexKitFunctionLibrary::OP_SLASH_EQUAL_0II(FVexKit_Void& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 /= Op1;
}

void UVexKitFunctionLibrary::OP_STAR_EQUAL_0II(FVexKit_Void& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 *= Op1;
}

void UVexKitFunctionLibrary::OP_MINUS_MINUS_II(int64& Result, int64& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result = --Op0;
}

void UVexKitFunctionLibrary::OP_PLUS_PLUS_II(int64& Result, int64& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result = ++Op0;
}

void UVexKitFunctionLibrary::OP_MINUS_MINUS_RIGHT_II(int64& Result, int64& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0--;
}

void UVexKitFunctionLibrary::OP_PLUS_PLUS_RIGHT_II(int64& Result, int64& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0++;
}

void UVexKitFunctionLibrary::OP_BANG_II(int64& Result, int64& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result = !Op0;
}

void UVexKitFunctionLibrary::OP_BANG_EQUAL_III(int64& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 != Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_0II(FVexKit_Void& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_EQUAL_III(int64& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 == Op1;
}

void UVexKitFunctionLibrary::OP_GREATER_III(int64& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 > Op1;
}

void UVexKitFunctionLibrary::OP_GREATER_EQUAL_III(int64& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 >= Op1;
}

void UVexKitFunctionLibrary::OP_LESS_III(int64& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 < Op1;
}

void UVexKitFunctionLibrary::OP_LESS_EQUAL_III(int64& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 <= Op1;
}

void UVexKitFunctionLibrary::OP_BITWISE_AND_III(int64& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 & Op1;
}

void UVexKitFunctionLibrary::OP_BITWISE_OR_III(int64& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 | Op1;
}

void UVexKitFunctionLibrary::OP_BITWISE_AND_EQUAL_0II(FVexKit_Void& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 &= Op1;
}

void UVexKitFunctionLibrary::OP_BITWISE_OR_EQUAL_0II(FVexKit_Void& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 |= Op1;
}

void UVexKitFunctionLibrary::OP_BITWISE_XOR_III(int64& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 ^ Op1;
}

void UVexKitFunctionLibrary::OP_BITWISE_XOR_EQUAL_0II(FVexKit_Void& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 ^= Op1;
}

void UVexKitFunctionLibrary::OP_TILDE_II(int64& Result, int64& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result = ~Op0;
}

void UVexKitFunctionLibrary::OP_MINUS_FFF(double& Result, double& Op0, double& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 - Op1;
}

void UVexKitFunctionLibrary::OP_PLUS_FFF(double& Result, double& Op0, double& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 + Op1;
}

void UVexKitFunctionLibrary::OP_MINUS_EQUAL_0FF(FVexKit_Void& Result, double& Op0, double& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 -= Op1;
}

void UVexKitFunctionLibrary::OP_PLUS_EQUAL_0FF(FVexKit_Void& Result, double& Op0, double& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 += Op1;
}

void UVexKitFunctionLibrary::OP_SLASH_FFF(double& Result, double& Op0, double& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 / Op1;
}

void UVexKitFunctionLibrary::OP_STAR_FFF(double& Result, double& Op0, double& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 * Op1;
}

void UVexKitFunctionLibrary::OP_SLASH_EQUAL_0FF(FVexKit_Void& Result, double& Op0, double& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 /= Op1;
}

void UVexKitFunctionLibrary::OP_STAR_EQUAL_0FF(FVexKit_Void& Result, double& Op0, double& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 *= Op1;
}

void UVexKitFunctionLibrary::OP_MINUS_MINUS_FFF(double& Result, double& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result = --Op0;
}

void UVexKitFunctionLibrary::OP_PLUS_PLUS_FFF(double& Result, double& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result = ++Op0;
}

void UVexKitFunctionLibrary::OP_MINUS_MINUS_RIGHT_FFF(double& Result, double& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0--;
}

void UVexKitFunctionLibrary::OP_PLUS_PLUS_RIGHT_FFF(double& Result, double& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0++;
}

void UVexKitFunctionLibrary::OP_BANG_IF(int64& Result, double& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result = !Op0;
}

void UVexKitFunctionLibrary::OP_BANG_EQUAL_IFF(int64& Result, double& Op0, double& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 != Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_0FF(FVexKit_Void& Result, double& Op0, double& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_EQUAL_IFF(int64& Result, double& Op0, double& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 == Op1;
}

void UVexKitFunctionLibrary::OP_GREATER_IFF(int64& Result, double& Op0, double& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 > Op1;
}

void UVexKitFunctionLibrary::OP_GREATER_EQUAL_IFF(int64& Result, double& Op0, double& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 >= Op1;
}

void UVexKitFunctionLibrary::OP_LESS_IFF(int64& Result, double& Op0, double& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 < Op1;
}

void UVexKitFunctionLibrary::OP_LESS_EQUAL_IFF(int64& Result, double& Op0, double& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 <= Op1;
}

void UVexKitFunctionLibrary::OP_BANG_EQUAL_ISS(int64& Result, FString& Op0, FString& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 != Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_0SS(FVexKit_Void& Result, FString& Op0, FString& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_EQUAL_ISS(int64& Result, FString& Op0, FString& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 == Op1;
}

void UVexKitFunctionLibrary::OP_GREATER_ISS(int64& Result, FString& Op0, FString& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 > Op1;
}

void UVexKitFunctionLibrary::OP_GREATER_EQUAL_ISS(int64& Result, FString& Op0, FString& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 >= Op1;
}

void UVexKitFunctionLibrary::OP_LESS_ISS(int64& Result, FString& Op0, FString& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 < Op1;
}

void UVexKitFunctionLibrary::OP_LESS_EQUAL_ISS(int64& Result, FString& Op0, FString& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 <= Op1;
}

void UVexKitFunctionLibrary::Append_0SS(FVexKit_Void& Result, FString& Op0, FString& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0.Append(Op1);
}

void UVexKitFunctionLibrary::Insert_0SIS(FVexKit_Void& Result, FString& Str, int64& Index, FString& Value, FVexKit_VexContextInstance& VexContext)
{
	Str.InsertAt(Index, Value);
}

void UVexKitFunctionLibrary::IsValidIndex_ISI(int64& Result, FString& Str, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Str.IsValidIndex(Index);
}

void UVexKitFunctionLibrary::Len_IS(int64& Result, FString& Str, FVexKit_VexContextInstance& VexContext)
{
	Result = Str.Len();
}

void UVexKitFunctionLibrary::Reverse_SS(FString& Result, FString& Str, FVexKit_VexContextInstance& VexContext)
{
	Result = Str.Reverse();
}

void UVexKitFunctionLibrary::Slice_SSII(FString& Result, FString& Str, int64& Start, int64& End, FVexKit_VexContextInstance& VexContext)
{
	static int64 Step = 1;
	Slice_SSIII(Result, Str, Start, End, Step, VexContext);
}

void UVexKitFunctionLibrary::Abs_II(int64& Result, int64& N, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::Abs(N);
}

void UVexKitFunctionLibrary::Abs_FF(double& Result, double& N, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::Abs(N);
}

void UVexKitFunctionLibrary::Abs_VV(FVector& Result, FVector& N, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Abs(N.X);
	Result.Y = FMath::Abs(N.Y);
	Result.Z = FMath::Abs(N.Z);
}

void UVexKitFunctionLibrary::ACos_FF(double& Result, double& V, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::Acos(V);
}

void UVexKitFunctionLibrary::ASin_FF(double& Result, double& V, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::Asin(V);
}

void UVexKitFunctionLibrary::ATan_FF(double& Result, double& V, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::Atan(V);
}

void UVexKitFunctionLibrary::ATan2_FFF(double& Result, double& Y, double& X, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::Atan2(Y,X);
}

void UVexKitFunctionLibrary::ATan_FFF(double& Result, double& Y, double& X, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::Atan2(Y,X);
}

void UVexKitFunctionLibrary::ATan_VV(FVector& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Atan(V.X);
	Result.Y = FMath::Atan(V.Y);
	Result.Z = FMath::Atan(V.Z);
}

void UVexKitFunctionLibrary::Ceil_FF(double& Result, double& V, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::CeilToFloat(V);
}

void UVexKitFunctionLibrary::Ceil_VV(FVector& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::CeilToFloat(V.X);
	Result.Y = FMath::CeilToFloat(V.Y);
	Result.Z = FMath::CeilToFloat(V.Z);
}

void UVexKitFunctionLibrary::Floor_FF(double& Result, double& V, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::FloorToFloat(V);
}

void UVexKitFunctionLibrary::Floor_VV(FVector& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::FloorToFloat(V.X);
	Result.Y = FMath::FloorToFloat(V.Y);
	Result.Z = FMath::FloorToFloat(V.Z);
}

void UVexKitFunctionLibrary::Sqrt_FF(double& Result, double& V, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::Sqrt(V);
}

void UVexKitFunctionLibrary::Sqrt_VV(FVector& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Sqrt(V.X);
	Result.Y = FMath::Sqrt(V.Y);
	Result.Z = FMath::Sqrt(V.Z);
}

void UVexKitFunctionLibrary::Pow_FFF(double& Result, double& V, double& Exponent, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::Pow(V, Exponent);
}

void UVexKitFunctionLibrary::Pow_VVF(FVector& Result, FVector& V, double& Exponent, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Pow(V.X, Exponent);
	Result.Y = FMath::Pow(V.Y, Exponent);
	Result.Z = FMath::Pow(V.Z, Exponent);
}

void UVexKitFunctionLibrary::Cos_FF(double& Result, double& V, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::Cos(V);
}

void UVexKitFunctionLibrary::Cos_UU(FVector2D& Result, FVector2D& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Cos(V.X);
	Result.Y = FMath::Cos(V.Y);
}

void UVexKitFunctionLibrary::Cos_VV(FVector& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Cos(V.X);
	Result.Y = FMath::Cos(V.Y);
	Result.Z = FMath::Cos(V.Z);
}

void UVexKitFunctionLibrary::Cos_PP(FVector4& Result, FVector4& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Cos(V.X);
	Result.Y = FMath::Cos(V.Y);
	Result.Z = FMath::Cos(V.Z);
	Result.W = FMath::Cos(V.W);
}

void UVexKitFunctionLibrary::Sin_FF(double& Result, double& V, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::Sin(V);
}

void UVexKitFunctionLibrary::Sin_UU(FVector2D& Result, FVector2D& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Sin(V.X);
	Result.Y = FMath::Sin(V.Y);
}

void UVexKitFunctionLibrary::Sin_VV(FVector& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Sin(V.X);
	Result.Y = FMath::Sin(V.Y);
	Result.Z = FMath::Sin(V.Z);
}

void UVexKitFunctionLibrary::Sin_PP(FVector4& Result, FVector4& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Sin(V.X);
	Result.Y = FMath::Sin(V.Y);
	Result.Z = FMath::Sin(V.Z);
	Result.W = FMath::Sin(V.W);
}

void UVexKitFunctionLibrary::Tan_FF(double& Result, double& V, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::Tan(V);
}

void UVexKitFunctionLibrary::Tan_UU(FVector2D& Result, FVector2D& V, FVexKit_VexContextInstance& VexContext)
{
Result.X = FMath::Tan(V.X);
Result.Y = FMath::Tan(V.Y);
}

void UVexKitFunctionLibrary::Tan_VV(FVector& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
Result.X = FMath::Tan(V.X);
Result.Y = FMath::Tan(V.Y);
Result.Z = FMath::Tan(V.Z);
}

void UVexKitFunctionLibrary::Tan_PP(FVector4& Result, FVector4& V, FVexKit_VexContextInstance& VexContext)
{
Result.X = FMath::Tan(V.X);
Result.Y = FMath::Tan(V.Y);
Result.W = FMath::Tan(V.W);
}

void UVexKitFunctionLibrary::Trunc_FF(double& Result, double& V, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::TruncToFloat(V);
}

void UVexKitFunctionLibrary::Trunc_UU(FVector2D& Result, FVector2D& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::TruncToFloat(V.X);
	Result.Y = FMath::TruncToFloat(V.Y);
}

void UVexKitFunctionLibrary::Trunc_VV(FVector& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::TruncToFloat(V.X);
	Result.Y = FMath::TruncToFloat(V.Y);
	Result.Z = FMath::TruncToFloat(V.Z);
}

void UVexKitFunctionLibrary::Trunc_PP(FVector4& Result, FVector4& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::TruncToFloat(V.X);
	Result.Y = FMath::TruncToFloat(V.Y);
	Result.Z = FMath::TruncToFloat(V.Z);
	Result.W = FMath::TruncToFloat(V.W);
}

void UVexKitFunctionLibrary::Cross_VVV(FVector& Result, FVector& A, FVector& B, FVexKit_VexContextInstance& VexContext)
{
	Result = A ^ B;
}

void UVexKitFunctionLibrary::Dot_FUU(double& Result, FVector2D& A, FVector2D& B, FVexKit_VexContextInstance& VexContext)
{
	Result = A | B;
}

void UVexKitFunctionLibrary::Dot_FVV(double& Result, FVector& A, FVector& B, FVexKit_VexContextInstance& VexContext)
{
	Result = A | B;
}

void UVexKitFunctionLibrary::Dot_FPP(double& Result, FVector4& A, FVector4& B, FVexKit_VexContextInstance& VexContext)
{
	Result = A.X*B.X + A.Y*B.Y + A.Z*B.Z + A.W*B.W;
}

void UVexKitFunctionLibrary::Exp_FF(double& Result, double& V, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::Exp(V);
}

void UVexKitFunctionLibrary::Exp_UU(FVector2D& Result, FVector2D& V, FVexKit_VexContextInstance& VexContext)
{
Result.X = FMath::Exp(V.X);
Result.Y = FMath::Exp(V.Y);

}

void UVexKitFunctionLibrary::Exp_VV(FVector& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
Result.X = FMath::Exp(V.X);
Result.Y = FMath::Exp(V.Y);
Result.Z = FMath::Exp(V.Z);
}

void UVexKitFunctionLibrary::Exp_PP(FVector4& Result, FVector4& V, FVexKit_VexContextInstance& VexContext)
{
Result.X = FMath::Exp(V.X);
Result.Y = FMath::Exp(V.Y);
Result.Z = FMath::Exp(V.Z);
Result.W = FMath::Exp(V.W);
}

void UVexKitFunctionLibrary::Frac_FF(double& Result, double& V, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::Frac(V);
}

void UVexKitFunctionLibrary::Length_FF(double& Result, double& V, FVexKit_VexContextInstance& VexContext)
{
	Result = V;
}

void UVexKitFunctionLibrary::Length_FU(double& Result, FVector2D& V, FVexKit_VexContextInstance& VexContext)
{
	Result = V.Size();
}

void UVexKitFunctionLibrary::Length_FV(double& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
	Result = V.Size();
}

void UVexKitFunctionLibrary::Length_FP(double& Result, FVector4& V, FVexKit_VexContextInstance& VexContext)
{
	Result = V.Size();
}

void UVexKitFunctionLibrary::Length2_FU(double& Result, FVector2D& V, FVexKit_VexContextInstance& VexContext)
{
	Result = V.SizeSquared();
}

void UVexKitFunctionLibrary::Length2_FV(double& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
	Result = V.SizeSquared();
}

void UVexKitFunctionLibrary::Length2_FP(double& Result, FVector4& V, FVexKit_VexContextInstance& VexContext)
{
	Result = V.SizeSquared();
}

void UVexKitFunctionLibrary::Log_FF(double& Result, double& V, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::Loge(V);
}

void UVexKitFunctionLibrary::Log10_FF(double& Result, double& V, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::LogX(10,V);
}

void UVexKitFunctionLibrary::Log10_UU(FVector2D& Result, FVector2D& V, FVexKit_VexContextInstance& VexContext)
{
Result.X = FMath::LogX(10,V.X);
Result.Y = FMath::LogX(10,V.Y);
}

void UVexKitFunctionLibrary::Log10_VV(FVector& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::LogX(10,V.X);
	Result.Y = FMath::LogX(10, V.Y);
	Result.Z = FMath::LogX(10, V.Z);
}

void UVexKitFunctionLibrary::Log10_PP(FVector4& Result, FVector4& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::LogX(10,V.X);
	Result.Y = FMath::LogX(10, V.Y);
	Result.Z = FMath::LogX(10, V.Z);
	Result.W = FMath::LogX(10, V.W);
}

void UVexKitFunctionLibrary::Normalize_VV(FVector& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
	 Result = V.GetSafeNormal();
}

void UVexKitFunctionLibrary::QDistance_FPP(double& Result, FVector4& V1, FVector4& V2, FVexKit_VexContextInstance& VexContext)
{
	FQuat Q1(V1.X,V1.Y,V1.Z,V1.W);
	FQuat Q2(V2.X,V2.Y,V2.Z,V2.W);
	Result = Q1.AngularDistance(Q2);
}

void UVexKitFunctionLibrary::QInvert_PP(FVector4& Result, FVector4& V1, FVexKit_VexContextInstance& VexContext)
{
	FQuat Q1(V1.X,V1.Y,V1.Z,V1.W);
	FQuat Q2 = Q1.Inverse();
	Result.X = Q2.X;
	Result.Y = Q2.Y;
	Result.Z = Q2.Z;
	Result.W = Q2.W;
}

void UVexKitFunctionLibrary::QMultiply_PPP(FVector4& Result, FVector4& V1, FVector4& V2, FVexKit_VexContextInstance& VexContext)
{
	FQuat Q1(V1.X,V1.Y,V1.Z,V1.W);
	FQuat Q2(V2.X,V2.Y,V2.Z,V2.W);
	FQuat Q3 = Q1*Q2;
	Result.X = Q3.X;
	Result.Y = Q3.Y;
	Result.Z = Q3.Z;
	Result.W = Q3.W;
}

void UVexKitFunctionLibrary::QRotate_PPP(FVector4& Result, FVector4& V1, FVector4& V2, FVexKit_VexContextInstance& VexContext)
{
	FQuat Q1(V1.X,V1.Y,V1.Z,V1.W);
	Result = Q1.RotateVector(V2);
}

void UVexKitFunctionLibrary::Sign_II(int64& Result, int64& V, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::Sign(V);
}

void UVexKitFunctionLibrary::Sign_FF(double& Result, double& V, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::Sign(V);
}

void UVexKitFunctionLibrary::Sign_UU(FVector2D& Result, FVector2D& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Sign(V.X);
	Result.Y = FMath::Sign(V.Y);
}

void UVexKitFunctionLibrary::Sign_VV(FVector& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Sign(V.X);
	Result.Y = FMath::Sign(V.Y);
	Result.Z = FMath::Sign(V.Z);
}

void UVexKitFunctionLibrary::Sign_PP(FVector4& Result, FVector4& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Sign(V.X);
	Result.Y = FMath::Sign(V.Y);
	Result.Z = FMath::Sign(V.Z);
	Result.W = FMath::Sign(V.W);
}

void UVexKitFunctionLibrary::Radians_FF(double& Result, double& V, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::DegreesToRadians(V);
}

void UVexKitFunctionLibrary::Radians_UU(FVector2D& Result, FVector2D& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::DegreesToRadians(V.X);
	Result.Y = FMath::DegreesToRadians(V.Y);
}

void UVexKitFunctionLibrary::Radians_VV(FVector& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::DegreesToRadians(V.X);
	Result.Y = FMath::DegreesToRadians(V.Y);
	Result.Z = FMath::DegreesToRadians(V.Z);
}

void UVexKitFunctionLibrary::Radians_PP(FVector4& Result, FVector4& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::DegreesToRadians(V.X);
	Result.Y = FMath::DegreesToRadians(V.Y);
	Result.Z = FMath::DegreesToRadians(V.Z);
	Result.W = FMath::DegreesToRadians(V.W);
}

void UVexKitFunctionLibrary::Degrees_FF(double& Result, double& V, FVexKit_VexContextInstance& VexContext)
{
	Result = FMath::RadiansToDegrees(V);
}

void UVexKitFunctionLibrary::Degrees_UU(FVector2D& Result, FVector2D& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::RadiansToDegrees(V.X);
	Result.Y = FMath::RadiansToDegrees(V.Y);
}

void UVexKitFunctionLibrary::Degrees_VV(FVector& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::RadiansToDegrees(V.X);
	Result.Y = FMath::RadiansToDegrees(V.Y);
	Result.Z = FMath::RadiansToDegrees(V.Z);
}

void UVexKitFunctionLibrary::Degrees_PP(FVector4& Result, FVector4& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::RadiansToDegrees(V.X);
	Result.Y = FMath::RadiansToDegrees(V.Y);
	Result.Z = FMath::RadiansToDegrees(V.Z);
	Result.W = FMath::RadiansToDegrees(V.W);
}

void UVexKitFunctionLibrary::Log_UU(FVector2D& Result, FVector2D& V, FVexKit_VexContextInstance& VexContext)
{
Result.X = FMath::Loge(V.X);
Result.Y = FMath::Loge(V.Y);
}

void UVexKitFunctionLibrary::Log_VV(FVector& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
Result.X = FMath::Loge(V.X);
Result.Y = FMath::Loge(V.Y);
Result.Z = FMath::Loge(V.Z);
}

void UVexKitFunctionLibrary::Log_PP(FVector4& Result, FVector4& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Loge(V.X);
	Result.Y = FMath::Loge(V.Y);
	Result.Z = FMath::Loge(V.Z);
	Result.W = FMath::Loge(V.W);
}

void UVexKitFunctionLibrary::Frac_UU(FVector2D& Result, FVector2D& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Frac(V.X);
	Result.Y = FMath::Frac(V.Y);
}

void UVexKitFunctionLibrary::Frac_VV(FVector& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Frac(V.X);
	Result.Y = FMath::Frac(V.Y);
	Result.Z = FMath::Frac(V.Z);
}

void UVexKitFunctionLibrary::Frac_PP(FVector4& Result, FVector4& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Frac(V.X);
	Result.Y = FMath::Frac(V.Y);
	Result.Z = FMath::Frac(V.Z);
	Result.W = FMath::Frac(V.W);
}

void UVexKitFunctionLibrary::ASin_UU(FVector2D& Result, FVector2D& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Asin(V.X);
	Result.Y = FMath::Asin(V.Y);
}

void UVexKitFunctionLibrary::ASin_VV(FVector& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Asin(V.X);
	Result.Y = FMath::Asin(V.Y);
	Result.Z = FMath::Asin(V.Z);
}

void UVexKitFunctionLibrary::ASin_PP(FVector4& Result, FVector4& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Asin(V.X);
	Result.Y = FMath::Asin(V.Y);
	Result.Z = FMath::Asin(V.Z);
	Result.W = FMath::Asin(V.W);
}

void UVexKitFunctionLibrary::ACos_UU(FVector2D& Result, FVector2D& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Acos(V.X);
	Result.Y = FMath::Acos(V.Y);
}

void UVexKitFunctionLibrary::ACos_VV(FVector& Result, FVector& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Acos(V.X);
	Result.Y = FMath::Acos(V.Y);
	Result.Z = FMath::Acos(V.Z);
}

void UVexKitFunctionLibrary::ACos_PP(FVector4& Result, FVector4& V, FVexKit_VexContextInstance& VexContext)
{
	Result.X = FMath::Acos(V.X);
	Result.Y = FMath::Acos(V.Y);
	Result.Z = FMath::Acos(V.Z);
	Result.W = FMath::Acos(V.W);
}

void UVexKitFunctionLibrary::Rand_FF(double& Result, double& Seed, FVexKit_VexContextInstance& VexContext)
{
	FMath::SRandInit(Seed);
	Result = FMath::SRand();
}

void UVexKitFunctionLibrary::Fit_FFFFFF(double& Result, double& value, double& omin, double& omax, double& nmin, double& nmax, FVexKit_VexContextInstance& VexContext)
{
	// 处理除零情况
	if (omin == omax) {
		Result = (nmin + nmax) * 0.5f; // 返回新范围的中间值
		return;
	}
    
	// 标准化到[0,1]范围
	float normalized = (value - omin) / (omax - omin);
    
	// 映射到新范围
	Result = nmin + normalized * (nmax - nmin);
}

void UVexKitFunctionLibrary::Fit_UUUUUU(FVector2D& Result, FVector2D& value, FVector2D& omin, FVector2D& omax, FVector2D& nmin, FVector2D& nmax, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0; I < 2; I++)
	{
		Fit_FFFFFF(Result[I],value[I],omin[I],omax[I],nmin[I],nmax[I], VexContext);
	}
}


void UVexKitFunctionLibrary::Fit_VVVVVV(FVector& Result, FVector& value, FVector& omin, FVector& omax, FVector& nmin, FVector& nmax, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0; I < 3; I++)
	{
		Fit_FFFFFF(Result[I],value[I],omin[I],omax[I],nmin[I],nmax[I], VexContext);
	}
}


void UVexKitFunctionLibrary::Fit_PPPPPP(FVector4& Result, FVector4& value, FVector4& omin, FVector4& omax, FVector4& nmin, FVector4& nmax, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0; I < 4; I++)
	{
		Fit_FFFFFF(Result[I],value[I],omin[I],omax[I],nmin[I],nmax[I], VexContext);
	}
	
}

void UVexKitFunctionLibrary::Slice_SSIII(FString& Result, FString& Str, int64& Start, int64& End, int64& Step, FVexKit_VexContextInstance& VexContext)
{
	if (Step == 0)
	{
		Result.Reset();
		return;
	};
	int64 Num = Str.Len();
	int64 MyStart = Start < 0 ? FMath::Max(Num - Start, 0) : FMath::Min(Start, Num);
	int64 MyEnd = End < 0 ? FMath::Max(Num - End, 0) : FMath::Min(End, Num);
	if (Step < 0) { ::Swap(MyStart, MyEnd); };
	for (int32 I = Start, N = End; I < N; I += Step)
	{
		Result.AppendChar(Str[I]);
	}
}

void UVexKitFunctionLibrary::OP_MINUS_UUU(FVector2D& Result, FVector2D& Op0, FVector2D& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 - Op1;
}

void UVexKitFunctionLibrary::OP_PLUS_UUU(FVector2D& Result, FVector2D& Op0, FVector2D& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 + Op1;
}

void UVexKitFunctionLibrary::OP_MINUS_EQUAL_0UU(FVexKit_Void& Result, FVector2D& Op0, FVector2D& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 -= Op1;
}

void UVexKitFunctionLibrary::OP_PLUS_EQUAL_0UU(FVexKit_Void& Result, FVector2D& Op0, FVector2D& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 += Op1;
}

void UVexKitFunctionLibrary::OP_SLASH_UUU(FVector2D& Result, FVector2D& Op0, FVector2D& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 / Op1;
}

void UVexKitFunctionLibrary::OP_STAR_UUU(FVector2D& Result, FVector2D& Op0, FVector2D& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 * Op1;
}

void UVexKitFunctionLibrary::OP_SLASH_EQUAL_0UU(FVexKit_Void& Result, FVector2D& Op0, FVector2D& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 /= Op1;
}

void UVexKitFunctionLibrary::OP_STAR_EQUAL_0UU(FVexKit_Void& Result, FVector2D& Op0, FVector2D& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 *= Op1;
}

void UVexKitFunctionLibrary::OP_BANG_EQUAL_IUU(int64& Result, FVector2D& Op0, FVector2D& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 != Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_0UU(FVexKit_Void& Result, FVector2D& Op0, FVector2D& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_EQUAL_IUU(int64& Result, FVector2D& Op0, FVector2D& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 == Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_0UTI(FVexKit_Void& Result, FVector2D& Op0, TArray<int64>& Op1, FVexKit_VexContextInstance& VexContext)
{
	const int64 Count = FMath::Min(Op1.Num(), 2);
	for(int32 I = 0; I < Count; I++)
	{
		Op0[I] = Op1[I];
	}
}
void UVexKitFunctionLibrary::OP_EQUAL_0UTF(FVexKit_Void& Result, FVector2D& Op0, TArray<double>& Op1, FVexKit_VexContextInstance& VexContext)
{
	const int64 Count = FMath::Min(Op1.Num(), 2);
	for(int32 I = 0; I < Count; I++)
	{
		Op0[I] = Op1[I];
	}
}

void UVexKitFunctionLibrary::OP_MINUS_VVV(FVector& Result, FVector& Op0, FVector& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 - Op1;
}

void UVexKitFunctionLibrary::OP_PLUS_VVV(FVector& Result, FVector& Op0, FVector& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 + Op1;
}

void UVexKitFunctionLibrary::OP_MINUS_EQUAL_0VV(FVexKit_Void& Result, FVector& Op0, FVector& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 -= Op1;
}

void UVexKitFunctionLibrary::OP_PLUS_EQUAL_0VV(FVexKit_Void& Result, FVector& Op0, FVector& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 += Op1;
}

void UVexKitFunctionLibrary::OP_SLASH_VVV(FVector& Result, FVector& Op0, FVector& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 / Op1;
}

void UVexKitFunctionLibrary::OP_STAR_VVV(FVector& Result, FVector& Op0, FVector& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 * Op1;
}

void UVexKitFunctionLibrary::OP_SLASH_EQUAL_0VV(FVexKit_Void& Result, FVector& Op0, FVector& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 /= Op1;
}

void UVexKitFunctionLibrary::OP_STAR_EQUAL_0VV(FVexKit_Void& Result, FVector& Op0, FVector& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 *= Op1;
}

void UVexKitFunctionLibrary::OP_BANG_EQUAL_IVV(int64& Result, FVector& Op0, FVector& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 != Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_0VV(FVexKit_Void& Result, FVector& Op0, FVector& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_EQUAL_IVV(int64& Result, FVector& Op0, FVector& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 == Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_0VTI(FVexKit_Void& Result, FVector& Op0, TArray<int64>& Op1, FVexKit_VexContextInstance& VexContext)
{
	const int64 Count = FMath::Min(Op1.Num(), 3);
	for(int32 I = 0; I < Count; I++)
	{
		Op0[I] = Op1[I];
	}
}
void UVexKitFunctionLibrary::OP_EQUAL_0VTF(FVexKit_Void& Result, FVector& Op0, TArray<double>& Op1, FVexKit_VexContextInstance& VexContext)
{
	const int64 Count = FMath::Min(Op1.Num(), 3);
	for(int32 I = 0; I < Count; I++)
	{
		Op0[I] = Op1[I];
	}
}

void UVexKitFunctionLibrary::OP_MINUS_PPP(FVector4& Result, FVector4& Op0, FVector4& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 - Op1;
}

void UVexKitFunctionLibrary::OP_PLUS_PPP(FVector4& Result, FVector4& Op0, FVector4& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 + Op1;
}

void UVexKitFunctionLibrary::OP_MINUS_EQUAL_0PP(FVexKit_Void& Result, FVector4& Op0, FVector4& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 -= Op1;
}

void UVexKitFunctionLibrary::OP_PLUS_EQUAL_0PP(FVexKit_Void& Result, FVector4& Op0, FVector4& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 += Op1;
}

void UVexKitFunctionLibrary::OP_SLASH_PPP(FVector4& Result, FVector4& Op0, FVector4& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 / Op1;
}

void UVexKitFunctionLibrary::OP_STAR_PPP(FVector4& Result, FVector4& Op0, FVector4& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 * Op1;
}

void UVexKitFunctionLibrary::OP_SLASH_EQUAL_0PP(FVexKit_Void& Result, FVector4& Op0, FVector4& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 /= Op1;
}

void UVexKitFunctionLibrary::OP_STAR_EQUAL_0PP(FVexKit_Void& Result, FVector4& Op0, FVector4& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 *= Op1;
}

void UVexKitFunctionLibrary::OP_BANG_EQUAL_IPP(int64& Result, FVector4& Op0, FVector4& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 != Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_0PP(FVexKit_Void& Result, FVector4& Op0, FVector4& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_EQUAL_IPP(int64& Result, FVector4& Op0, FVector4& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 == Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_0PTI(FVexKit_Void& Result, FVector4& Op0, TArray<int64>& Op1, FVexKit_VexContextInstance& VexContext)
{
	const int64 Count = FMath::Min(Op1.Num(), 4);
	for(int32 I = 0; I < Count; I++)
	{
		Op0[I] = Op1[I];
	}
}

void UVexKitFunctionLibrary::OP_EQUAL_0PTF(FVexKit_Void& Result, FVector4& Op0, TArray<double>& Op1, FVexKit_VexContextInstance& VexContext)
{
	const int64 Count = FMath::Min(Op1.Num(), 4);
	for(int32 I = 0; I < Count; I++)
	{
		Op0[I] = Op1[I];
	}
}

void UVexKitFunctionLibrary::OP_MINUS_222(FVexKit_Mat2& Result, FVexKit_Mat2& Op0, FVexKit_Mat2& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 - Op1;
}

void UVexKitFunctionLibrary::OP_PLUS_222(FVexKit_Mat2& Result, FVexKit_Mat2& Op0, FVexKit_Mat2& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 + Op1;
}

void UVexKitFunctionLibrary::OP_MINUS_EQUAL_022(FVexKit_Void& Result, FVexKit_Mat2& Op0, FVexKit_Mat2& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 -= Op1;
}

void UVexKitFunctionLibrary::OP_PLUS_EQUAL_022(FVexKit_Void& Result, FVexKit_Mat2& Op0, FVexKit_Mat2& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 += Op1;
}

void UVexKitFunctionLibrary::OP_STAR_222(FVexKit_Mat2& Result, FVexKit_Mat2& Op0, FVexKit_Mat2& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 * Op1;
}

void UVexKitFunctionLibrary::OP_STAR_EQUAL_022(FVexKit_Void& Result, FVexKit_Mat2& Op0, FVexKit_Mat2& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 *= Op1;
}

void UVexKitFunctionLibrary::OP_BANG_EQUAL_I22(int64& Result, FVexKit_Mat2& Op0, FVexKit_Mat2& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 != Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_022(FVexKit_Void& Result, FVexKit_Mat2& Op0, FVexKit_Mat2& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_EQUAL_I22(int64& Result, FVexKit_Mat2& Op0, FVexKit_Mat2& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 == Op1;
}

void UVexKitFunctionLibrary::OP_MINUS_333(FVexKit_Mat3& Result, FVexKit_Mat3& Op0, FVexKit_Mat3& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 - Op1;
}

void UVexKitFunctionLibrary::OP_PLUS_333(FVexKit_Mat3& Result, FVexKit_Mat3& Op0, FVexKit_Mat3& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 + Op1;
}

void UVexKitFunctionLibrary::OP_MINUS_EQUAL_033(FVexKit_Void& Result, FVexKit_Mat3& Op0, FVexKit_Mat3& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 -= Op1;
}

void UVexKitFunctionLibrary::OP_PLUS_EQUAL_033(FVexKit_Void& Result, FVexKit_Mat3& Op0, FVexKit_Mat3& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 += Op1;
}

void UVexKitFunctionLibrary::OP_STAR_333(FVexKit_Mat3& Result, FVexKit_Mat3& Op0, FVexKit_Mat3& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 * Op1;
}

void UVexKitFunctionLibrary::OP_STAR_EQUAL_033(FVexKit_Void& Result, FVexKit_Mat3& Op0, FVexKit_Mat3& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 *= Op1;
}

void UVexKitFunctionLibrary::OP_BANG_EQUAL_I33(int64& Result, FVexKit_Mat3& Op0, FVexKit_Mat3& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 != Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_033(FVexKit_Void& Result, FVexKit_Mat3& Op0, FVexKit_Mat3& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_EQUAL_I33(int64& Result, FVexKit_Mat3& Op0, FVexKit_Mat3& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 == Op1;
}

void UVexKitFunctionLibrary::OP_MINUS_444(FMatrix& Result, FMatrix& Op0, FMatrix& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 + (Op1 * -1);
}

void UVexKitFunctionLibrary::OP_PLUS_444(FMatrix& Result, FMatrix& Op0, FMatrix& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 + Op1;
}

void UVexKitFunctionLibrary::OP_MINUS_EQUAL_044(FVexKit_Void& Result, FMatrix& Op0, FMatrix& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = (Op0 + (Op1 * -1));
}

void UVexKitFunctionLibrary::OP_PLUS_EQUAL_044(FVexKit_Void& Result, FMatrix& Op0, FMatrix& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 += Op1;
}

void UVexKitFunctionLibrary::OP_STAR_444(FMatrix& Result, FMatrix& Op0, FMatrix& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 * Op1;
}

void UVexKitFunctionLibrary::OP_STAR_EQUAL_044(FVexKit_Void& Result, FMatrix& Op0, FMatrix& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 *= Op1;
}

void UVexKitFunctionLibrary::OP_BANG_EQUAL_I44(int64& Result, FMatrix& Op0, FMatrix& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 != Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_044(FVexKit_Void& Result, FMatrix& Op0, FMatrix& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_EQUAL_I44(int64& Result, FMatrix& Op0, FMatrix& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result = Op0 == Op1;
}

void UVexKitFunctionLibrary::CONV_IF(int64& To, double& From, FVexKit_VexContextInstance& VexContext)
{
	To = From;
}

void UVexKitFunctionLibrary::CONV_FI(double& To, int64& From, FVexKit_VexContextInstance& VexContext)
{
	To = From;
}

void UVexKitFunctionLibrary::CONV_SI(FString& To, int64& From, FVexKit_VexContextInstance& VexContext)
{
	To = FString::FromInt(From);
}

void UVexKitFunctionLibrary::CONV_SF(FString& To, double& From, FVexKit_VexContextInstance& VexContext)
{
	To = FString::SanitizeFloat(From);
}

void UVexKitFunctionLibrary::CONV_SV(FString& To, FVector& From, FVexKit_VexContextInstance& VexContext)
{
	To = From.ToString();
}

void UVexKitFunctionLibrary::CONV_UTI(FVector2D& To, TArray<int64>& From, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0, N = FMath::Min(From.Num(), 2); I < N; I++)
	{
		To[I] = From[I];
	}
}

void UVexKitFunctionLibrary::CONV_UTF(FVector2D& To, TArray<double>& From, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0, N = FMath::Min(From.Num(), 2); I < N; I++)
	{
		To[I] = From[I];
	}
}

void UVexKitFunctionLibrary::CONV_UF(FVector2D& To, double& From, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0, N = 2; I < N; I++)
	{
		To[I] = From;
	}
}

void UVexKitFunctionLibrary::CONV_UI(FVector2D& To, int64& From, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0, N = 2; I < N; I++)
	{
		To[I] = From;
	}
}

void UVexKitFunctionLibrary::CONV_VTI(FVector& To, TArray<int64>& From, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0, N = FMath::Min(From.Num(), 3); I < N; I++)
	{
		To[I] = From[I];
	}
}

void UVexKitFunctionLibrary::CONV_VTF(FVector& To, TArray<double>& From, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0, N = FMath::Min(From.Num(), 3); I < N; I++)
	{
		To[I] = From[I];
	}
}

void UVexKitFunctionLibrary::CONV_VF(FVector& To, double& From, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0, N = 3; I < N; I++)
	{
		To[I] = From;
	}
}

void UVexKitFunctionLibrary::CONV_VI(FVector& To, int64& From, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0, N = 3; I < N; I++)
	{
		To[I] = From;
	}
}

void UVexKitFunctionLibrary::CONV_VU(UPARAM(ref) FVector& To, UPARAM(ref) FVector2D& From, UPARAM(ref) FVexKit_VexContextInstance& VexContext)
{
	To.X = From.X;
	To.Y = From.Y;
	To.Z = 0.0;
}

void UVexKitFunctionLibrary::CONV_PTI(FVector4& To, TArray<int64>& From, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0, N = FMath::Min(From.Num(), 4); I < N; I++)
	{
		To[I] = From[I];
	}
}

void UVexKitFunctionLibrary::CONV_PTF(FVector4& To, TArray<double>& From, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0, N = FMath::Min(From.Num(), 4); I < N; I++)
	{
		To[I] = From[I];
	}
}

void UVexKitFunctionLibrary::CONV_PF(FVector4& To, double& From, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0, N = 4; I < N; I++)
	{
		To[I] = From;
	}
}

void UVexKitFunctionLibrary::CONV_PI(FVector4& To, int64& From, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0, N = 4; I < N; I++)
	{
		To[I] = From;
	}
}

void UVexKitFunctionLibrary::CONV_2TI(FVexKit_Mat2& To, TArray<int64>& From, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0, N = FMath::Min(From.Num(), 4); I < N; I++)
	{
		To[I] = From[I];
	}
}

void UVexKitFunctionLibrary::CONV_2TF(FVexKit_Mat2& To, TArray<double>& From, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0, N = FMath::Min(From.Num(), 4); I < N; I++)
	{
		To[I] = From[I];
	}
}

void UVexKitFunctionLibrary::CONV_3TI(FVexKit_Mat3& To, TArray<int64>& From, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0, N = FMath::Min(From.Num(), 9); I < N; I++)
	{
		To[I] = From[I];
	}
}

void UVexKitFunctionLibrary::CONV_3TF(FVexKit_Mat3& To, TArray<double>& From, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0, N = FMath::Min(From.Num(), 9); I < N; I++)
	{
		To[I] = From[I];
	}
}

void UVexKitFunctionLibrary::CONV_4TI(FMatrix& To, TArray<int64>& From, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0, N = FMath::Min(From.Num(), 16); I < N; I++)
	{
		To.M[I/4][I%4] = From[I];
	}
}

void UVexKitFunctionLibrary::CONV_4TF(FMatrix& To, TArray<double>& From, FVexKit_VexContextInstance& VexContext)
{
	for(int32 I = 0, N = FMath::Min(From.Num(), 16); I < N; I++)
	{
		To.M[I/4][I%4] = From[I];
	}
}

void UVexKitFunctionLibrary::INDEX_ITII(int64& Result, int64& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	TArray<int64>* ArrayPtr = reinterpret_cast<TArray<int64>*>(Array);
	Result = reinterpret_cast<int64>(&(*ArrayPtr)[Index]);
}

void UVexKitFunctionLibrary::INDEX_ITFI(int64& Result, int64& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	TArray<double>* ArrayPtr = reinterpret_cast<TArray<double>*>(Array);
	Result = reinterpret_cast<int64>(&(*ArrayPtr)[Index]);
}

void UVexKitFunctionLibrary::INDEX_ITSI(int64& Result, int64& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	TArray<FString>* ArrayPtr = reinterpret_cast<TArray<FString>*>(Array);
	Result = reinterpret_cast<int64>(&(*ArrayPtr)[Index]);
}

void UVexKitFunctionLibrary::INDEX_ITUI(int64& Result, int64& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	TArray<FVector2D>* ArrayPtr = reinterpret_cast<TArray<FVector2D>*>(Array);
	Result = reinterpret_cast<int64>(&(*ArrayPtr)[Index]);
}

void UVexKitFunctionLibrary::INDEX_ITVI(int64& Result, int64& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	TArray<FVector>* ArrayPtr = reinterpret_cast<TArray<FVector>*>(Array);
	Result = reinterpret_cast<int64>(&(*ArrayPtr)[Index]);
}

void UVexKitFunctionLibrary::INDEX_ITPI(int64& Result, int64& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	TArray<FVector4>* ArrayPtr = reinterpret_cast<TArray<FVector4>*>(Array);
	Result = reinterpret_cast<int64>(&(*ArrayPtr)[Index]);
}

void UVexKitFunctionLibrary::INDEX_IT2I(int64& Result, int64& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	TArray<FVexKit_Mat2>* ArrayPtr = reinterpret_cast<TArray<FVexKit_Mat2>*>(Array);
	Result = reinterpret_cast<int64>(&(*ArrayPtr)[Index]);
}

void UVexKitFunctionLibrary::INDEX_IT3I(int64& Result, int64& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	TArray<FVexKit_Mat3>* ArrayPtr = reinterpret_cast<TArray<FVexKit_Mat3>*>(Array);
	Result = reinterpret_cast<int64>(&(*ArrayPtr)[Index]);
}

void UVexKitFunctionLibrary::INDEX_IT4I(int64& Result, int64& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	TArray<FMatrix>* ArrayPtr = reinterpret_cast<TArray<FMatrix>*>(Array);
	Result = reinterpret_cast<int64>(&(*ArrayPtr)[Index]);
}

void UVexKitFunctionLibrary::INDEX_ITDI(int64& Result, int64& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	TArray<FVexKit_Dict>* ArrayPtr = reinterpret_cast<TArray<FVexKit_Dict>*>(Array);
	Result = reinterpret_cast<int64>(&(*ArrayPtr)[Index]);
}

void UVexKitFunctionLibrary::INDEX_IUI(int64& Result, int64& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	FVector2D* ArrayPtr = reinterpret_cast<FVector2D*>(Array);
	Result = reinterpret_cast<int64>(&(*ArrayPtr)[Index]);
}

void UVexKitFunctionLibrary::INDEX_IVI(int64& Result, int64& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	FVector* ArrayPtr = reinterpret_cast<FVector*>(Array);
	Result = reinterpret_cast<int64>(&(*ArrayPtr)[Index]);
}

void UVexKitFunctionLibrary::INDEX_IPI(int64& Result, int64& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	FVector4* ArrayPtr = reinterpret_cast<FVector4*>(Array);
	Result = reinterpret_cast<int64>(&(*ArrayPtr)[Index]);
}

void UVexKitFunctionLibrary::PRINTF_0SS(FVexKit_Void& Result, FString& Format, FString& S0, FVexKit_VexContextInstance& VexContext)
{
	VexContext.GeoCommandQueue.Log.Push({.LogLevel = EVexKit_LogLevel::VERBOSE, .Message = FString::Format(*Format, {S0})});
}

void UVexKitFunctionLibrary::PRINTF_0S(FVexKit_Void& Result, FString& S0, FVexKit_VexContextInstance& VexContext)
{
	VexContext.GeoCommandQueue.Log.Push({.LogLevel = EVexKit_LogLevel::VERBOSE, .Message = FString::Format(TEXT("{0}"), {S0})});
}

void UVexKitFunctionLibrary::Swizzle_UUII(FVector2D& Result, FVector2D& V, int64& I0, int64& I1, FVexKit_VexContextInstance& VexContext)
{
	Result = FVector2D(V[I0], V[I1]);
}

void UVexKitFunctionLibrary::Swizzle_VVIII(FVector& Result, FVector& V, int64& I0, int64& I1, int64& I2, FVexKit_VexContextInstance& VexContext)
{
	Result = FVector(V[I0], V[I1], V[I2]);
}

void UVexKitFunctionLibrary::Swizzle_PPIIII(FVector4& Result, FVector4& V, int64& I0, int64& I1, int64& I2, int64& I3, FVexKit_VexContextInstance& VexContext)
{
	Result = FVector4(V[I0], V[I1], V[I2], V[I3]);
}

void UVexKitFunctionLibrary::RemoveDetailAttrib_IIS(int64& Result, int64& GeoHandle, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	RemoveAttrib(Result, GeoHandle, AttribClass, Name, VexContext);
}

void UVexKitFunctionLibrary::RemovePointAttrib_IIS(int64& Result, int64& GeoHandle, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	RemoveAttrib(Result, GeoHandle, AttribClass, Name, VexContext);
}

void UVexKitFunctionLibrary::RemovePrimAttrib_IIS(int64& Result, int64& GeoHandle, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	RemoveAttrib(Result, GeoHandle, AttribClass, Name, VexContext);
}

void UVexKitFunctionLibrary::RemoveVertexAttrib_IIS(int64& Result, int64& GeoHandle, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	RemoveAttrib(Result, GeoHandle, AttribClass, Name, VexContext);
}

void UVexKitFunctionLibrary::RemovePointGroup_IIS(int64& Result, int64& GeoHandle, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("pointgroup");
	RemoveAttrib(Result, GeoHandle, AttribClass, Name, VexContext);
}

void UVexKitFunctionLibrary::RemovePrimGroup_IIS(int64& Result, int64& GeoHandle, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("primgroup");
	RemoveAttrib(Result, GeoHandle, AttribClass, Name, VexContext);
}

void UVexKitFunctionLibrary::RemoveVertexGroup_IIS(int64& Result, int64& GeoHandle, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertexgroup");
	RemoveAttrib(Result, GeoHandle, AttribClass, Name, VexContext);
}

void UVexKitFunctionLibrary::AddPoint_III(int64& Result, int64& GeoHandle, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	VexContext.GeoCommandQueue.PointAdd.Add({.SrcPt = PointNumber});
	Result = VexContext.NumPoint + VexContext.GeoCommandQueue.PointAdd.Num()-1;
}

void UVexKitFunctionLibrary::AddPoint_IIV(int64& Result, int64& GeoHandle, FVector& Pos, FVexKit_VexContextInstance& VexContext)
{
	VexContext.GeoCommandQueue.PointAdd.Add({.Pos = Pos});
	Result = VexContext.NumPoint + VexContext.GeoCommandQueue.PointAdd.Num()-1;
}

void UVexKitFunctionLibrary::RemovePoint_III(int64& Result, int64& GeoHandle, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	if(PointNumber == VexKit_INDEX_NONE_64) { Result = VexKit_INDEX_NONE_64; return; }
	VexContext.GeoCommandQueue.PointRemove.Add({.ObjId = PointNumber, .bRemoveWith = false});
	Result = GeoHandle;
}

void UVexKitFunctionLibrary::RemovePoint_IIII(int64& Result, int64& GeoHandle, int64& PointNumber, int64& AndPrims, FVexKit_VexContextInstance& VexContext)
{
	if(PointNumber == VexKit_INDEX_NONE_64) { Result = VexKit_INDEX_NONE_64; return; }
	VexContext.GeoCommandQueue.PointRemove.Add({.ObjId = PointNumber, .bRemoveWith = !!AndPrims});
	Result = GeoHandle;
}

void UVexKitFunctionLibrary::RemovePrim_III(int64& Result, int64& GeoHandle, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	if(PrimNumber == VexKit_INDEX_NONE_64) { Result = VexKit_INDEX_NONE_64; return; }
	VexContext.GeoCommandQueue.PrimRemove.Add({.ObjId = PrimNumber, .bRemoveWith = false});
	Result = GeoHandle;
}

void UVexKitFunctionLibrary::RemoveVertex_III(int64& Result, int64& GeoHandle, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	if(LinearVertexIndex == VexKit_INDEX_NONE_64) { Result = VexKit_INDEX_NONE_64; return; }
	VexContext.GeoCommandQueue.VertexRemove.Add({.ObjId = LinearVertexIndex, .bRemoveWith = false});
	Result = GeoHandle;
}

void UVexKitFunctionLibrary::RemovePrim_IIII(int64& Result, int64& GeoHandle, int64& PrimNumber, int64& AndPoints, FVexKit_VexContextInstance& VexContext)
{
	if(PrimNumber == VexKit_INDEX_NONE_64) { Result = VexKit_INDEX_NONE_64; return; }
	VexContext.GeoCommandQueue.PrimRemove.Add({.ObjId = PrimNumber, .bRemoveWith = !!AndPoints});
	Result = GeoHandle;
}

void UVexKitFunctionLibrary::AddPrim_IIS(int64& Result, int64& GeoHandle, FString& Type, FVexKit_VexContextInstance& VexContext)
{
	EVexKit_PrimitiveType PrimType = EVexKit_PrimitiveType::NONE;
	if(Type == TEXT("poly")) { PrimType = EVexKit_PrimitiveType::POLYGON; }
	else if(Type == TEXT("polyline")) { PrimType = EVexKit_PrimitiveType::POLYLINE; }
	else { Result = VexKit_INDEX_NONE_64; return; };

	VexContext.GeoCommandQueue.PrimAdd.Add({.PrimType = PrimType });
	Result = VexContext.NumPrimitive + VexContext.GeoCommandQueue.PrimAdd.Num()-1;
	
}

void UVexKitFunctionLibrary::AddPrim_IISI(int64& Result, int64& GeoHandle, FString& Type, int64& Pt0, FVexKit_VexContextInstance& VexContext)
{
	AddPrim_IIS(Result, GeoHandle, Type, VexContext);
	if(Result != VexKit_INDEX_NONE_64)
	{
		int64 DummyVertexResult;
		AddVertex_IIII(DummyVertexResult, GeoHandle, Result, Pt0, VexContext);
	}
}

void UVexKitFunctionLibrary::AddPrim_IISTI(int64& Result, int64& GeoHandle, FString& Type, TArray<int64>& Points, FVexKit_VexContextInstance& VexContext)
{
	AddPrim_IIS(Result, GeoHandle, Type, VexContext);
	if(Result != VexKit_INDEX_NONE_64)
	{
		int64 DummyVertexResult;
		for (int64& Pt : Points)
		{
			AddVertex_IIII(DummyVertexResult, GeoHandle, Result, Pt, VexContext);
		}
	}
}

void UVexKitFunctionLibrary::AddPrim_IISII(int64& Result, int64& GeoHandle, FString& Type, int64& Pt0, int64& Pt1, FVexKit_VexContextInstance& VexContext)
{
	AddPrim_IIS(Result, GeoHandle, Type, VexContext);
	if(Result != VexKit_INDEX_NONE_64)
	{
		int64 DummyVertexResult;
		AddVertex_IIII(DummyVertexResult, GeoHandle, Result, Pt0, VexContext);
		AddVertex_IIII(DummyVertexResult, GeoHandle, Result, Pt1, VexContext);
	}
}

void UVexKitFunctionLibrary::AddPrim_IISIII(int64& Result, int64& GeoHandle, FString& Type, int64& Pt0, int64& Pt1, int64& Pt2, FVexKit_VexContextInstance& VexContext)
{
	AddPrim_IIS(Result, GeoHandle, Type, VexContext);
	if(Result != VexKit_INDEX_NONE_64)
	{
		int64 DummyVertexResult;
		AddVertex_IIII(DummyVertexResult, GeoHandle, Result, Pt0, VexContext);
		AddVertex_IIII(DummyVertexResult, GeoHandle, Result, Pt1, VexContext);
		AddVertex_IIII(DummyVertexResult, GeoHandle, Result, Pt2, VexContext);
	}
}

void UVexKitFunctionLibrary::AddPrim_IISIIII(int64& Result, int64& GeoHandle, FString& Type, int64& Pt0, int64& Pt1, int64& Pt2, int64& Pt3, FVexKit_VexContextInstance& VexContext)
{
	AddPrim_IIS(Result, GeoHandle, Type, VexContext);
	if(Result != VexKit_INDEX_NONE_64)
	{
		int64 DummyVertexResult;
		AddVertex_IIII(DummyVertexResult, GeoHandle, Result, Pt0, VexContext);
		AddVertex_IIII(DummyVertexResult, GeoHandle, Result, Pt1, VexContext);
		AddVertex_IIII(DummyVertexResult, GeoHandle, Result, Pt2, VexContext);
		AddVertex_IIII(DummyVertexResult, GeoHandle, Result, Pt3, VexContext);
	}
}

void UVexKitFunctionLibrary::AddPrim_IISIIIIIIII(int64& Result, int64& GeoHandle, FString& Type, int64& Pt0, int64& Pt1, int64& Pt2, int64& Pt3, int64& Pt4, int64& Pt5, int64& Pt6, int64& Pt7, FVexKit_VexContextInstance& VexContext)
{
	AddPrim_IIS(Result, GeoHandle, Type, VexContext);
	if(Result != VexKit_INDEX_NONE_64)
	{
		int64 DummyVertexResult;
		AddVertex_IIII(DummyVertexResult, GeoHandle, Result, Pt0, VexContext);
		AddVertex_IIII(DummyVertexResult, GeoHandle, Result, Pt1, VexContext);
		AddVertex_IIII(DummyVertexResult, GeoHandle, Result, Pt2, VexContext);
		AddVertex_IIII(DummyVertexResult, GeoHandle, Result, Pt3, VexContext);
		AddVertex_IIII(DummyVertexResult, GeoHandle, Result, Pt4, VexContext);
		AddVertex_IIII(DummyVertexResult, GeoHandle, Result, Pt5, VexContext);
		AddVertex_IIII(DummyVertexResult, GeoHandle, Result, Pt6, VexContext);
		AddVertex_IIII(DummyVertexResult, GeoHandle, Result, Pt7, VexContext);
	}
}

void UVexKitFunctionLibrary::AddPrim_0IISITI(FVexKit_Void& Result, int64& PrimNum, int64& GeoHandle, FString& Type, int64& Pt0, TArray<int64>& Vertices, FVexKit_VexContextInstance& VexContext)
{
	AddPrim_IIS(PrimNum, GeoHandle, Type, VexContext);
	if(PrimNum != VexKit_INDEX_NONE_64)
	{
		int64 VertexResult;
		AddVertex_IIII(VertexResult, GeoHandle, PrimNum, Pt0, VexContext); Vertices.Add(VertexResult);
	}
}

void UVexKitFunctionLibrary::AddPrim_0IISTITI(FVexKit_Void& Result, int64& PrimNum, int64& GeoHandle, FString& Type, TArray<int64>& Points, TArray<int64>& Vertices, FVexKit_VexContextInstance& VexContext)
{
	AddPrim_IIS(PrimNum, GeoHandle, Type, VexContext);
	if(PrimNum != VexKit_INDEX_NONE_64)
	{
		int64 VertexResult;
		for (int64& Pt : Points)
		{
			AddVertex_IIII(VertexResult, GeoHandle, PrimNum, Pt, VexContext); Vertices.Add(VertexResult);
		}
	}
}

void UVexKitFunctionLibrary::AddPrim_0IISIITI(FVexKit_Void& Result, int64& PrimNum, int64& GeoHandle, FString& Type, int64& Pt0, int64& Pt1, TArray<int64>& Vertices, FVexKit_VexContextInstance& VexContext)
{
	AddPrim_IIS(PrimNum, GeoHandle, Type, VexContext);
	if(PrimNum != VexKit_INDEX_NONE_64)
	{
		int64 VertexResult;
		AddVertex_IIII(VertexResult, GeoHandle, PrimNum, Pt0, VexContext); Vertices.Add(VertexResult);
		AddVertex_IIII(VertexResult, GeoHandle, PrimNum, Pt1, VexContext); Vertices.Add(VertexResult);
	}
}

void UVexKitFunctionLibrary::AddPrim_0IISIIITI(FVexKit_Void& Result, int64& PrimNum, int64& GeoHandle, FString& Type, int64& Pt0, int64& Pt1, int64& Pt2, TArray<int64>& Vertices, FVexKit_VexContextInstance& VexContext)
{
	AddPrim_IIS(PrimNum, GeoHandle, Type, VexContext);
	if(PrimNum != VexKit_INDEX_NONE_64)
	{
		int64 VertexResult;
		AddVertex_IIII(VertexResult, GeoHandle, PrimNum, Pt0, VexContext); Vertices.Add(VertexResult);
		AddVertex_IIII(VertexResult, GeoHandle, PrimNum, Pt1, VexContext); Vertices.Add(VertexResult);
		AddVertex_IIII(VertexResult, GeoHandle, PrimNum, Pt2, VexContext); Vertices.Add(VertexResult);
	}
}

void UVexKitFunctionLibrary::AddPrim_0IISIIIITI(FVexKit_Void& Result, int64& PrimNum, int64& GeoHandle, FString& Type, int64& Pt0, int64& Pt1, int64& Pt2, int64& Pt3, TArray<int64>& Vertices, FVexKit_VexContextInstance& VexContext)
{
	AddPrim_IIS(PrimNum, GeoHandle, Type, VexContext);
	if(PrimNum != VexKit_INDEX_NONE_64)
	{
		int64 VertexResult;
		AddVertex_IIII(VertexResult, GeoHandle, PrimNum, Pt0, VexContext); Vertices.Add(VertexResult);
		AddVertex_IIII(VertexResult, GeoHandle, PrimNum, Pt1, VexContext); Vertices.Add(VertexResult);
		AddVertex_IIII(VertexResult, GeoHandle, PrimNum, Pt2, VexContext); Vertices.Add(VertexResult);
		AddVertex_IIII(VertexResult, GeoHandle, PrimNum, Pt3, VexContext); Vertices.Add(VertexResult);
	}
}

void UVexKitFunctionLibrary::AddPrim_0IISIIIIIIIITI(FVexKit_Void& Result, int64& PrimNum, int64& GeoHandle, FString& Type, int64& Pt0, int64& Pt1, int64& Pt2, int64& Pt3, int64& Pt4, int64& Pt5, int64& Pt6, int64& Pt7, TArray<int64>& Vertices, FVexKit_VexContextInstance& VexContext)
{
	AddPrim_IIS(PrimNum, GeoHandle, Type, VexContext);
	if(PrimNum != VexKit_INDEX_NONE_64)
	{
		int64 VertexResult;
		AddVertex_IIII(VertexResult, GeoHandle, PrimNum, Pt0, VexContext); Vertices.Add(VertexResult);
		AddVertex_IIII(VertexResult, GeoHandle, PrimNum, Pt1, VexContext); Vertices.Add(VertexResult);
		AddVertex_IIII(VertexResult, GeoHandle, PrimNum, Pt2, VexContext); Vertices.Add(VertexResult);
		AddVertex_IIII(VertexResult, GeoHandle, PrimNum, Pt3, VexContext); Vertices.Add(VertexResult);
		AddVertex_IIII(VertexResult, GeoHandle, PrimNum, Pt4, VexContext); Vertices.Add(VertexResult);
		AddVertex_IIII(VertexResult, GeoHandle, PrimNum, Pt5, VexContext); Vertices.Add(VertexResult);
		AddVertex_IIII(VertexResult, GeoHandle, PrimNum, Pt6, VexContext); Vertices.Add(VertexResult);
		AddVertex_IIII(VertexResult, GeoHandle, PrimNum, Pt7, VexContext); Vertices.Add(VertexResult);
	}
}

void UVexKitFunctionLibrary::AddVertex_IIII(int64& Result, int64& GeoHandle, int64& PrimNum, int64& PointNum, FVexKit_VexContextInstance& VexContext)
{
	VexContext.GeoCommandQueue.VertexAdd.Add({.PrimNum = PrimNum, .PtNum = PointNum});
	Result = VexContext.NumVertex + VexContext.GeoCommandQueue.VertexAdd.Num()-1;
}

void UVexKitFunctionLibrary::SetVertexPoint_IIIII(int64& Result, int64& GeoHandle, int64& Prim, int64& VtxToPrim, int64& PointNum, FVexKit_VexContextInstance& VexContext)
{
	VexContext.GeoCommandQueue.VertexRewires.Add({.PrimNum = Prim, .VtxIdx = VtxToPrim, .PtNum = PointNum});
	Result = GeoHandle;
}

void UVexKitFunctionLibrary::SetPrimVertex_IIIII(int64& Result, int64& GeoHandle, int64& Prim, int64& VtxToPrim, int64& PointNum, FVexKit_VexContextInstance& VexContext)
{
	VexContext.GeoCommandQueue.VertexRewires.Add({.PrimNum = Prim, .VtxIdx = VtxToPrim, .PtNum = PointNum});
	Result = GeoHandle;
}

void UVexKitFunctionLibrary::AddAttrib_IISSI(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, int64& DefValue, FVexKit_VexContextInstance& VexContext)
{
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddAttrib_IISSF(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, double& DefValue, FVexKit_VexContextInstance& VexContext)
{
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddAttrib_IISSS(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, FString& DefValue, FVexKit_VexContextInstance& VexContext)
{
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddAttrib_IISSU(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, FVector2D& DefValue, FVexKit_VexContextInstance& VexContext)
{
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddAttrib_IISSV(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, FVector& DefValue, FVexKit_VexContextInstance& VexContext)
{
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddAttrib_IISSP(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, FVector4& DefValue, FVexKit_VexContextInstance& VexContext)
{
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddAttrib_IISS2(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, FVexKit_Mat2& DefValue, FVexKit_VexContextInstance& VexContext)
{
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddAttrib_IISS3(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, FVexKit_Mat3& DefValue, FVexKit_VexContextInstance& VexContext)
{
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddAttrib_IISS4(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, FMatrix& DefValue, FVexKit_VexContextInstance& VexContext)
{
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddAttrib_IISSD(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, FVexKit_Dict& DefValue, FVexKit_VexContextInstance& VexContext)
{
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddAttrib_IISSTI(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, TArray<int64>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddAttrib_IISSTF(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, TArray<double>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddAttrib_IISSTS(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, TArray<FString>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddAttrib_IISSTU(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, TArray<FVector2D>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddAttrib_IISSTV(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, TArray<FVector>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddAttrib_IISSTP(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, TArray<FVector4>& DefValue, FVexKit_VexContextInstance& VexContext)
{
}

void UVexKitFunctionLibrary::AddAttrib_IISST2(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, TArray<FVexKit_Mat2>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddAttrib_IISST3(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, TArray<FVexKit_Mat3>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddAttrib_IISST4(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, TArray<FMatrix>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddAttrib_IISSTD(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, TArray<FVexKit_Dict>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IISI(int64& Result, int64& GeoHandle, FString& Name, int64& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IISF(int64& Result, int64& GeoHandle, FString& Name, double& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IISS(int64& Result, int64& GeoHandle, FString& Name, FString& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IISU(int64& Result, int64& GeoHandle, FString& Name, FVector2D& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IISV(int64& Result, int64& GeoHandle, FString& Name, FVector& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IISP(int64& Result, int64& GeoHandle, FString& Name, FVector4& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IIS2(int64& Result, int64& GeoHandle, FString& Name, FVexKit_Mat2& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IIS3(int64& Result, int64& GeoHandle, FString& Name, FVexKit_Mat3& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IIS4(int64& Result, int64& GeoHandle, FString& Name, FMatrix& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IISD(int64& Result, int64& GeoHandle, FString& Name, FVexKit_Dict& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IISTI(int64& Result, int64& GeoHandle, FString& Name, TArray<int64>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IISTF(int64& Result, int64& GeoHandle, FString& Name, TArray<double>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
    AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IISTS(int64& Result, int64& GeoHandle, FString& Name, TArray<FString>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IISTU(int64& Result, int64& GeoHandle, FString& Name, TArray<FVector2D>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IISTV(int64& Result, int64& GeoHandle, FString& Name, TArray<FVector>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IISTP(int64& Result, int64& GeoHandle, FString& Name, TArray<FVector4>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IIST2(int64& Result, int64& GeoHandle, FString& Name, TArray<FVexKit_Mat2>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
    AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IIST3(int64& Result, int64& GeoHandle, FString& Name, TArray<FVexKit_Mat3>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IIST4(int64& Result, int64& GeoHandle, FString& Name, TArray<FMatrix>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddDetailAttrib_IISTD(int64& Result, int64& GeoHandle, FString& Name, TArray<FVexKit_Dict>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IISI(int64& Result, int64& GeoHandle, FString& Name, int64& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IISF(int64& Result, int64& GeoHandle, FString& Name, double& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IISS(int64& Result, int64& GeoHandle, FString& Name, FString& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IISU(int64& Result, int64& GeoHandle, FString& Name, FVector2D& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IISV(int64& Result, int64& GeoHandle, FString& Name, FVector& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
    AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IISP(int64& Result, int64& GeoHandle, FString& Name, FVector4& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IIS2(int64& Result, int64& GeoHandle, FString& Name, FVexKit_Mat2& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IIS3(int64& Result, int64& GeoHandle, FString& Name, FVexKit_Mat3& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IIS4(int64& Result, int64& GeoHandle, FString& Name, FMatrix& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IISD(int64& Result, int64& GeoHandle, FString& Name, FVexKit_Dict& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IISTI(int64& Result, int64& GeoHandle, FString& Name, TArray<int64>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IISTF(int64& Result, int64& GeoHandle, FString& Name, TArray<double>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IISTS(int64& Result, int64& GeoHandle, FString& Name, TArray<FString>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IISTU(int64& Result, int64& GeoHandle, FString& Name, TArray<FVector2D>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IISTV(int64& Result, int64& GeoHandle, FString& Name, TArray<FVector>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IISTP(int64& Result, int64& GeoHandle, FString& Name, TArray<FVector4>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IIST2(int64& Result, int64& GeoHandle, FString& Name, TArray<FVexKit_Mat2>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IIST3(int64& Result, int64& GeoHandle, FString& Name, TArray<FVexKit_Mat3>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IIST4(int64& Result, int64& GeoHandle, FString& Name, TArray<FMatrix>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPointAttrib_IISTD(int64& Result, int64& GeoHandle, FString& Name, TArray<FVexKit_Dict>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IISI(int64& Result, int64& GeoHandle, FString& Name, int64& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IISF(int64& Result, int64& GeoHandle, FString& Name, double& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IISS(int64& Result, int64& GeoHandle, FString& Name, FString& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
    AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IISU(int64& Result, int64& GeoHandle, FString& Name, FVector2D& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IISV(int64& Result, int64& GeoHandle, FString& Name, FVector& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IISP(int64& Result, int64& GeoHandle, FString& Name, FVector4& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
    AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IIS2(int64& Result, int64& GeoHandle, FString& Name, FVexKit_Mat2& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IIS3(int64& Result, int64& GeoHandle, FString& Name, FVexKit_Mat3& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IIS4(int64& Result, int64& GeoHandle, FString& Name, FMatrix& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IISD(int64& Result, int64& GeoHandle, FString& Name, FVexKit_Dict& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IISTI(int64& Result, int64& GeoHandle, FString& Name, TArray<int64>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IISTF(int64& Result, int64& GeoHandle, FString& Name, TArray<double>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IISTS(int64& Result, int64& GeoHandle, FString& Name, TArray<FString>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IISTU(int64& Result, int64& GeoHandle, FString& Name, TArray<FVector2D>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IISTV(int64& Result, int64& GeoHandle, FString& Name, TArray<FVector>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IISTP(int64& Result, int64& GeoHandle, FString& Name, TArray<FVector4>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IIST2(int64& Result, int64& GeoHandle, FString& Name, TArray<FVexKit_Mat2>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IIST3(int64& Result, int64& GeoHandle, FString& Name, TArray<FVexKit_Mat3>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
    AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IIST4(int64& Result, int64& GeoHandle, FString& Name, TArray<FMatrix>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddPrimAttrib_IISTD(int64& Result, int64& GeoHandle, FString& Name, TArray<FVexKit_Dict>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
    AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IISI(int64& Result, int64& GeoHandle, FString& Name, int64& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IISF(int64& Result, int64& GeoHandle, FString& Name, double& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IISS(int64& Result, int64& GeoHandle, FString& Name, FString& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IISU(int64& Result, int64& GeoHandle, FString& Name, FVector2D& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IISV(int64& Result, int64& GeoHandle, FString& Name, FVector& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IISP(int64& Result, int64& GeoHandle, FString& Name, FVector4& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IIS2(int64& Result, int64& GeoHandle, FString& Name, FVexKit_Mat2& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IIS3(int64& Result, int64& GeoHandle, FString& Name, FVexKit_Mat3& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IIS4(int64& Result, int64& GeoHandle, FString& Name, FMatrix& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IISD(int64& Result, int64& GeoHandle, FString& Name, FVexKit_Dict& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IISTI(int64& Result, int64& GeoHandle, FString& Name, TArray<int64>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IISTF(int64& Result, int64& GeoHandle, FString& Name, TArray<double>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
    AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IISTS(int64& Result, int64& GeoHandle, FString& Name, TArray<FString>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IISTU(int64& Result, int64& GeoHandle, FString& Name, TArray<FVector2D>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IISTV(int64& Result, int64& GeoHandle, FString& Name, TArray<FVector>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IISTP(int64& Result, int64& GeoHandle, FString& Name, TArray<FVector4>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
    AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IIST2(int64& Result, int64& GeoHandle, FString& Name, TArray<FVexKit_Mat2>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IIST3(int64& Result, int64& GeoHandle, FString& Name, TArray<FVexKit_Mat3>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IIST4(int64& Result, int64& GeoHandle, FString& Name, TArray<FMatrix>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::AddVertexAttrib_IISTD(int64& Result, int64& GeoHandle, FString& Name, TArray<FVexKit_Dict>& DefValue, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	AddAttrib(Result, GeoHandle, AttribClass, Name, DefValue, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIIIS(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, int64& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIII(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, int64& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIIFS(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, double& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIIF(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, double& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIISS(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, FString& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIIS(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, FString& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIIUS(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, FVector2D& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIIU(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, FVector2D& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIIVS(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, FVector& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIIV(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, FVector& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIIPS(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, FVector4& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIIP(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, FVector4& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSII2S(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, FVexKit_Mat2& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSII2(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, FVexKit_Mat2& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSII3S(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, FVexKit_Mat3& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSII3(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, FVexKit_Mat3& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSII4S(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, FMatrix& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSII4(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, FMatrix& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIIDS(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, FVexKit_Dict& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIID(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, FVexKit_Dict& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIITIS(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<int64>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIITI(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<int64>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIITFS(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<double>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIITF(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<double>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIITSS(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<FString>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIITS(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<FString>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIITUS(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<FVector2D>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIITU(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<FVector2D>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIITVS(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<FVector>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIITV(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<FVector>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIITPS(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<FVector4>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIITP(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<FVector4>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIIT2S(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<FVexKit_Mat2>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIIT2(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<FVexKit_Mat2>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIIT3S(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<FVexKit_Mat3>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIIT3(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<FVexKit_Mat3>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIIT4S(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<FMatrix>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIIT4(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<FMatrix>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIITDS(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<FVexKit_Dict>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetAttrib_IISSIITD(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, TArray<FVexKit_Dict>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, ElementNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISIS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISI(int64& Result, int64& GeoHandle, FString& AttributeName, int64& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISFS(int64& Result, int64& GeoHandle, FString& AttributeName, double& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISF(int64& Result, int64& GeoHandle, FString& AttributeName, double& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISSS(int64& Result, int64& GeoHandle, FString& AttributeName, FString& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISS(int64& Result, int64& GeoHandle, FString& AttributeName, FString& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISUS(int64& Result, int64& GeoHandle, FString& AttributeName, FVector2D& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISU(int64& Result, int64& GeoHandle, FString& AttributeName, FVector2D& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISVS(int64& Result, int64& GeoHandle, FString& AttributeName, FVector& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISV(int64& Result, int64& GeoHandle, FString& AttributeName, FVector& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISPS(int64& Result, int64& GeoHandle, FString& AttributeName, FVector4& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISP(int64& Result, int64& GeoHandle, FString& AttributeName, FVector4& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IIS2S(int64& Result, int64& GeoHandle, FString& AttributeName, FVexKit_Mat2& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IIS2(int64& Result, int64& GeoHandle, FString& AttributeName, FVexKit_Mat2& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IIS3S(int64& Result, int64& GeoHandle, FString& AttributeName, FVexKit_Mat3& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IIS3(int64& Result, int64& GeoHandle, FString& AttributeName, FVexKit_Mat3& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IIS4S(int64& Result, int64& GeoHandle, FString& AttributeName, FMatrix& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IIS4(int64& Result, int64& GeoHandle, FString& AttributeName, FMatrix& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISDS(int64& Result, int64& GeoHandle, FString& AttributeName, FVexKit_Dict& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISD(int64& Result, int64& GeoHandle, FString& AttributeName, FVexKit_Dict& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISTIS(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<int64>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISTI(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<int64>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISTFS(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<double>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISTF(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<double>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISTSS(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<FString>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISTS(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<FString>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISTUS(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<FVector2D>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISTU(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<FVector2D>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISTVS(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<FVector>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISTV(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<FVector>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISTPS(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<FVector4>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISTP(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<FVector4>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IIST2S(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<FVexKit_Mat2>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IIST2(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<FVexKit_Mat2>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IIST3S(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<FVexKit_Mat3>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
    static int64 DummyInt = -1;
    SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IIST3(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<FVexKit_Mat3>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IIST4S(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<FMatrix>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IIST4(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<FMatrix>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISTDS(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<FVexKit_Dict>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetDetailAttrib_IISTD(int64& Result, int64& GeoHandle, FString& AttributeName, TArray<FVexKit_Dict>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, DummyInt, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISIIS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, int64& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISII(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, int64& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISIFS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, double& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISIF(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, double& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISISS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, FString& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISIS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, FString& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISIUS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, FVector2D& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISIU(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, FVector2D& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISIVS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, FVector& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISIV(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, FVector& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISIPS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, FVector4& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISIP(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, FVector4& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
    static int64 DummyInt = -1;
    static FString Mode = TEXT("set");
    SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISI2S(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, FVexKit_Mat2& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISI2(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, FVexKit_Mat2& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISI3S(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, FVexKit_Mat3& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISI3(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, FVexKit_Mat3& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISI4S(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, FMatrix& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISI4(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, FMatrix& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISIDS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, FVexKit_Dict& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISID(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, FVexKit_Dict& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISITIS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<int64>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISITI(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<int64>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISITFS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<double>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISITF(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<double>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISITSS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<FString>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISITS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<FString>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISITUS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<FVector2D>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISITU(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<FVector2D>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
    static int64 DummyInt = -1;
    static FString Mode = TEXT("set");
    SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISITVS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<FVector>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISITV(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<FVector>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
    static int64 DummyInt = -1;
    static FString Mode = TEXT("set");
    SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISITPS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<FVector4>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
    static int64 DummyInt = -1;
    SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISITP(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<FVector4>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISIT2S(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<FVexKit_Mat2>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISIT2(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<FVexKit_Mat2>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISIT3S(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<FVexKit_Mat3>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISIT3(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<FVexKit_Mat3>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISIT4S(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<FMatrix>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISIT4(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<FMatrix>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISITDS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<FVexKit_Dict>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPointAttrib_IISITD(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PointNum, TArray<FVexKit_Dict>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PointNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISIIS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISII(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISIFS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, double& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISIF(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, double& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISISS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, FString& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISIS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, FString& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISIUS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, FVector2D& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISIU(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, FVector2D& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISIVS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, FVector& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISIV(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, FVector& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISIPS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, FVector4& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISIP(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, FVector4& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISI2S(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, FVexKit_Mat2& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISI2(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, FVexKit_Mat2& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISI3S(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, FVexKit_Mat3& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISI3(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, FVexKit_Mat3& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISI4S(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, FMatrix& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISI4(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, FMatrix& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISIDS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, FVexKit_Dict& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISID(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, FVexKit_Dict& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISITIS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<int64>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISITI(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<int64>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISITFS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<double>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISITF(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<double>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISITSS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<FString>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISITS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<FString>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISITUS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<FVector2D>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISITU(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<FVector2D>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
    static int64 DummyInt = -1;
    static FString Mode = TEXT("set");
    SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISITVS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<FVector>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISITV(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<FVector>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISITPS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<FVector4>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISITP(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<FVector4>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
    static int64 DummyInt = -1;
    static FString Mode = TEXT("set");
    SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISIT2S(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<FVexKit_Mat2>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISIT2(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<FVexKit_Mat2>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISIT3S(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<FVexKit_Mat3>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISIT3(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<FVexKit_Mat3>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
    static int64 DummyInt = -1;
    static FString Mode = TEXT("set");
    SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISIT4S(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<FMatrix>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISIT4(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<FMatrix>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
    static int64 DummyInt = -1;
    static FString Mode = TEXT("set");
    SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISITDS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<FVexKit_Dict>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetPrimAttrib_IISITD(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, TArray<FVexKit_Dict>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	static int64 DummyInt = -1;
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, DummyInt, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIIIS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, int64& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIII(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, int64& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIIFS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, double& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIIF(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, double& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
    static FString Mode = TEXT("set");
    SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIISS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, FString& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIIS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, FString& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIIUS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, FVector2D& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIIU(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, FVector2D& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIIVS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, FVector& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIIV(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, FVector& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIIPS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, FVector4& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIIP(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, FVector4& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISII2S(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, FVexKit_Mat2& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISII2(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, FVexKit_Mat2& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISII3S(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, FVexKit_Mat3& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISII3(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, FVexKit_Mat3& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
    static FString Mode = TEXT("set");
    SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISII4S(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, FMatrix& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISII4(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, FMatrix& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIIDS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, FVexKit_Dict& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIID(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, FVexKit_Dict& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIITIS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<int64>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIITI(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<int64>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIITFS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<double>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIITF(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<double>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIITSS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<FString>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIITS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<FString>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIITUS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<FVector2D>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIITU(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<FVector2D>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIITVS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<FVector>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIITV(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<FVector>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIITPS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<FVector4>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIITP(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<FVector4>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIIT2S(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<FVexKit_Mat2>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIIT2(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<FVexKit_Mat2>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
    static FString Mode = TEXT("set");
    SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIIT3S(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<FVexKit_Mat3>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIIT3(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<FVexKit_Mat3>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIIT4S(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<FMatrix>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIIT4(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<FMatrix>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIITDS(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<FVexKit_Dict>& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::SetVertexAttrib_IISIITD(int64& Result, int64& GeoHandle, FString& AttributeName, int64& PrimNum, int64& VertexNum, TArray<FVexKit_Dict>& Value, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	static FString Mode = TEXT("set");
	SetAttrib(Result, GeoHandle, AttribClass, AttributeName, PrimNum, VertexNum, Value, Mode, VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_IISSII(int64& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_FISSII(double& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_SISSII(FString& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_UISSII(FVector2D& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_VISSII(FVector& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_PISSII(FVector4& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_2ISSII(FVexKit_Mat2& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_3ISSII(FVexKit_Mat3& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_4ISSII(FMatrix& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_DISSII(FVexKit_Dict& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_TIISSII(TArray<int64>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_TFISSII(TArray<double>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_TSISSII(TArray<FString>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_TUISSII(TArray<FVector2D>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_TVISSII(TArray<FVector>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_TPISSII(TArray<FVector4>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_T2ISSII(TArray<FVexKit_Mat2>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_T3ISSII(TArray<FVexKit_Mat3>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_T4ISSII(TArray<FMatrix>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::GetAttrib_TDISSII(TArray<FVexKit_Dict>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_IISI(int64& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_IIS(int64& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_FISI(double& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_FIS(double& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_SISI(FString& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_SIS(FString& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_UISI(FVector2D& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_UIS(FVector2D& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_VISI(FVector& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_VIS(FVector& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_PISI(FVector4& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_PIS(FVector4& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_2ISI(FVexKit_Mat2& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_2IS(FVexKit_Mat2& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_3ISI(FVexKit_Mat3& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_3IS(FVexKit_Mat3& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_4ISI(FMatrix& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_4IS(FMatrix& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_DISI(FVexKit_Dict& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_DIS(FVexKit_Dict& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_TIISI(TArray<int64>& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_TIIS(TArray<int64>& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_TFISI(TArray<double>& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_TFIS(TArray<double>& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_TSISI(TArray<FString>& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_TSIS(TArray<FString>& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_TUISI(TArray<FVector2D>& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_TUIS(TArray<FVector2D>& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_TVISI(TArray<FVector>& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_TVIS(TArray<FVector>& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_TPISI(TArray<FVector4>& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_TPIS(TArray<FVector4>& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_T2ISI(TArray<FVexKit_Mat2>& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_T2IS(TArray<FVexKit_Mat2>& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_T3ISI(TArray<FVexKit_Mat3>& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_T3IS(TArray<FVexKit_Mat3>& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_T4ISI(TArray<FMatrix>& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_T4IS(TArray<FMatrix>& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_TDISI(TArray<FVexKit_Dict>& Result, int64& Geometry, FString& Name, int64& Ignore, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Detail_TDIS(TArray<FVexKit_Dict>& Result, int64& Geometry, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_IISI(int64& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_FISI(double& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_SISI(FString& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_UISI(FVector2D& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_VISI(FVector& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_PISI(FVector4& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_2ISI(FVexKit_Mat2& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_3ISI(FVexKit_Mat3& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_4ISI(FMatrix& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_DISI(FVexKit_Dict& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_TIISI(TArray<int64>& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_TFISI(TArray<double>& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_TSISI(TArray<FString>& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_TUISI(TArray<FVector2D>& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_TVISI(TArray<FVector>& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_TPISI(TArray<FVector4>& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_T2ISI(TArray<FVexKit_Mat2>& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_T3ISI(TArray<FVexKit_Mat3>& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_T4ISI(TArray<FMatrix>& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Prim_TDISI(TArray<FVexKit_Dict>& Result, int64& Geometry, FString& Name, int64& PrimNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_IISI(int64& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_FISI(double& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_SISI(FString& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_UISI(FVector2D& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_VISI(FVector& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_PISI(FVector4& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_2ISI(FVexKit_Mat2& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_3ISI(FVexKit_Mat3& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_4ISI(FMatrix& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_DISI(FVexKit_Dict& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_TIISI(TArray<int64>& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_TFISI(TArray<double>& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_TSISI(TArray<FString>& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_TUISI(TArray<FVector2D>& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_TVISI(TArray<FVector>& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_TPISI(TArray<FVector4>& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_T2ISI(TArray<FVexKit_Mat2>& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_T3ISI(TArray<FVexKit_Mat3>& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_T4ISI(TArray<FMatrix>& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Point_TDISI(TArray<FVexKit_Dict>& Result, int64& Geometry, FString& Name, int64& PointNumber, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_IISI(int64& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_IISII(int64& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_FISI(double& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_FISII(double& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_SISI(FString& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_SISII(FString& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_UISI(FVector2D& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_UISII(FVector2D& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_VISI(FVector& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_VISII(FVector& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_PISI(FVector4& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_PISII(FVector4& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_2ISI(FVexKit_Mat2& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_2ISII(FVexKit_Mat2& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_3ISI(FVexKit_Mat3& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_3ISII(FVexKit_Mat3& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_4ISI(FMatrix& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_4ISII(FMatrix& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_DISI(FVexKit_Dict& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_DISII(FVexKit_Dict& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_TIISI(TArray<int64>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_TIISII(TArray<int64>& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_TFISI(TArray<double>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_TFISII(TArray<double>& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_TSISI(TArray<FString>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_TSISII(TArray<FString>& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_TUISI(TArray<FVector2D>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_TUISII(TArray<FVector2D>& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_TVISI(TArray<FVector>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_TVISII(TArray<FVector>& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_TPISI(TArray<FVector4>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_TPISII(TArray<FVector4>& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_T2ISI(TArray<FVexKit_Mat2>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_T2ISII(TArray<FVexKit_Mat2>& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_T3ISI(TArray<FVexKit_Mat3>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_T3ISII(TArray<FVexKit_Mat3>& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_T4ISI(TArray<FMatrix>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_T4ISII(TArray<FMatrix>& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_TDISI(TArray<FVexKit_Dict>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Vertex_TDISII(TArray<FVexKit_Dict>& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetVertexAttrib(Result,Geometry,Name,PrimNum,VertexNum,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_IISSI(int64& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_IISII(int64& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_IISI(int64& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_IISII(int64& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_IISII(int64& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_IISII(int64& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_FISSI(double& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_FISII(double& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_FISI(double& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_FISII(double& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_FISII(double& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_FISII(double& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_SISSI(FString& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_SISII(FString& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_SISI(FString& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_SISII(FString& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_SISII(FString& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_SISII(FString& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_UISSI(FVector2D& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_UISII(FVector2D& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_UISI(FVector2D& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_UISII(FVector2D& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_UISII(FVector2D& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_UISII(FVector2D& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_VISSI(FVector& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_VISII(FVector& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_VISI(FVector& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_VISII(FVector& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_VISII(FVector& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_VISII(FVector& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_PISSI(FVector4& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_PISII(FVector4& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_PISI(FVector4& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_PISII(FVector4& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_PISII(FVector4& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_PISII(FVector4& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_2ISSI(FVexKit_Mat2& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_2ISII(FVexKit_Mat2& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_2ISI(FVexKit_Mat2& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_2ISII(FVexKit_Mat2& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_2ISII(FVexKit_Mat2& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_2ISII(FVexKit_Mat2& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_3ISSI(FVexKit_Mat3& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_3ISII(FVexKit_Mat3& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_3ISI(FVexKit_Mat3& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_3ISII(FVexKit_Mat3& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_3ISII(FVexKit_Mat3& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_3ISII(FVexKit_Mat3& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_4ISSI(FMatrix& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_4ISII(FMatrix& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_4ISI(FMatrix& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_4ISII(FMatrix& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_4ISII(FMatrix& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_4ISII(FMatrix& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_DISSI(FVexKit_Dict& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_DISII(FVexKit_Dict& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_DISI(FVexKit_Dict& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_DISII(FVexKit_Dict& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_DISII(FVexKit_Dict& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_DISII(FVexKit_Dict& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_TIISSI(TArray<int64>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_TIISII(TArray<int64>& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_TIISI(TArray<int64>& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_TIISII(TArray<int64>& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_TIISII(TArray<int64>& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_TIISII(TArray<int64>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_TFISSI(TArray<double>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_TFISII(TArray<double>& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_TFISI(TArray<double>& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_TFISII(TArray<double>& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_TFISII(TArray<double>& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_TFISII(TArray<double>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_TSISSI(TArray<FString>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_TSISII(TArray<FString>& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_TSISI(TArray<FString>& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_TSISII(TArray<FString>& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_TSISII(TArray<FString>& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_TSISII(TArray<FString>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_TUISSI(TArray<FVector2D>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_TUISII(TArray<FVector2D>& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_TUISI(TArray<FVector2D>& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_TUISII(TArray<FVector2D>& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_TUISII(TArray<FVector2D>& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_TUISII(TArray<FVector2D>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_TVISSI(TArray<FVector>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_TVISII(TArray<FVector>& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_TVISI(TArray<FVector>& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_TVISII(TArray<FVector>& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_TVISII(TArray<FVector>& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_TVISII(TArray<FVector>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_TPISSI(TArray<FVector4>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_TPISII(TArray<FVector4>& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_TPISI(TArray<FVector4>& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_TPISII(TArray<FVector4>& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_TPISII(TArray<FVector4>& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_TPISII(TArray<FVector4>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_T2ISSI(TArray<FVexKit_Mat2>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_T2ISII(TArray<FVexKit_Mat2>& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_T2ISI(TArray<FVexKit_Mat2>& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_T2ISII(TArray<FVexKit_Mat2>& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_T2ISII(TArray<FVexKit_Mat2>& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_T2ISII(TArray<FVexKit_Mat2>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_T3ISSI(TArray<FVexKit_Mat3>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_T3ISII(TArray<FVexKit_Mat3>& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_T3ISI(TArray<FVexKit_Mat3>& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_T3ISII(TArray<FVexKit_Mat3>& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_T3ISII(TArray<FVexKit_Mat3>& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_T3ISII(TArray<FVexKit_Mat3>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_T4ISSI(TArray<FMatrix>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_T4ISII(TArray<FMatrix>& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_T4ISI(TArray<FMatrix>& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_T4ISII(TArray<FMatrix>& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_T4ISII(TArray<FMatrix>& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_T4ISII(TArray<FMatrix>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Attrib_TDISSI(TArray<FVexKit_Dict>& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, FVexKit_VexContextInstance& VexContext)
{
	int64 Success = 1;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_TDISII(TArray<FVexKit_Dict>& Result, int64& Geometry, FString& Name, int64& Ignore, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::DetailAttrib_TDISI(TArray<FVexKit_Dict>& Result, int64& Geometry, FString& Name, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("detail");
	static int64 ElementNum = 0;
	GetAttrib(Result,Geometry,AttribClass,Name,ElementNum,Success,VexContext);
}

void UVexKitFunctionLibrary::PrimAttrib_TDISII(TArray<FVexKit_Dict>& Result, int64& Geometry, FString& Name, int64& PrimNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("prim");
	GetAttrib(Result,Geometry,AttribClass,Name,PrimNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::PointAttrib_TDISII(TArray<FVexKit_Dict>& Result, int64& Geometry, FString& Name, int64& PointNumber, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("point");
	GetAttrib(Result,Geometry,AttribClass,Name,PointNumber,Success,VexContext);
}

void UVexKitFunctionLibrary::VertexAttrib_TDISII(TArray<FVexKit_Dict>& Result, int64& Geometry, FString& Name, int64& LinearVertexIndex, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result,Geometry,AttribClass,Name,LinearVertexIndex,Success,VexContext);
}

void UVexKitFunctionLibrary::Append_0TII(FVexKit_Void& Result, TArray<int64>& Array, int64& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Append_0TITI(FVexKit_Void& Result, TArray<int64>& Array, TArray<int64>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::Insert_0TIII(FVexKit_Void& Result, TArray<int64>& Array, int64& Index, int64& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Value, Index);
}

void UVexKitFunctionLibrary::Insert_0TIITI(FVexKit_Void& Result, TArray<int64>& Array, int64& Index, TArray<int64>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Values, Index);
}

void UVexKitFunctionLibrary::IsValidIndex_ITII(int64& Result, TArray<int64>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.IsValidIndex(Index);
}

void UVexKitFunctionLibrary::Len_ITI(int64& Result, TArray<int64>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Num();
}

void UVexKitFunctionLibrary::Pop_ITI(int64& Result, TArray<int64>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Pop();
}

void UVexKitFunctionLibrary::Push_0TII(FVexKit_Void& Result, TArray<int64>& Array, int64& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Push_0TITI(FVexKit_Void& Result, TArray<int64>& Array, TArray<int64>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::RemoveIndex_ITII(int64& Result, TArray<int64>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array[Index];
	Array.RemoveAt(Index);
}

void UVexKitFunctionLibrary::RemoveValue_ITII(int64& Result, TArray<int64>& Array, int64& Value, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.RemoveSingle(Value);
}

void UVexKitFunctionLibrary::Resize_0TII(FVexKit_Void& Result, TArray<int64>& Array, int64& Size, FVexKit_VexContextInstance& VexContext)
{
	Array.SetNum(Size);
}

void UVexKitFunctionLibrary::Resize_0TIII(FVexKit_Void& Result, TArray<int64>& Array, int64& Size, int64& Val, FVexKit_VexContextInstance& VexContext)
{
	int32 Num = Array.Num();
	Array.SetNum(Size);
	for (int32 I = Num, N = Size; I < N; I++) { Array[I] = Val; };
}

void UVexKitFunctionLibrary::Reverse_TITI(TArray<int64>& Result, TArray<int64>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array;
	Algo::Reverse(Result);
}

void UVexKitFunctionLibrary::Slice_TITIII(TArray<int64>& Result, TArray<int64>& Array, int64& Start, int64& End, FVexKit_VexContextInstance& VexContext)
{
	static int64 Step = 1;
	Slice_TITIIII(Result, Array, Start, End, Step, VexContext);
}

void UVexKitFunctionLibrary::Slice_TITIIII(TArray<int64>& Result, TArray<int64>& Array, int64& Start, int64& End, int64& Step, FVexKit_VexContextInstance& VexContext)
{
	if (Step == 0)
	{
		Result.Reset();
		return;
	};
	int64 Num = Array.Num();
	int64 MyStart = Start < 0 ? FMath::Max(Num - Start, 0) : FMath::Min(Start, Num);
	int64 MyEnd = End < 0 ? FMath::Max(Num - End, 0) : FMath::Min(End, Num);
	if (Step < 0) { ::Swap(MyStart, MyEnd); };
	for (int32 I = Start, N = End; I < N; I += Step)
	{
		Result.Add(Array[I]);
	}
}

void UVexKitFunctionLibrary::OP_EQUAL_0TITI(FVexKit_Void& Result, TArray<int64>& Op0, TArray<int64>& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_0TFTF(FVexKit_Void& Result, TArray<double>& Op0, TArray<double>& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_0TSTS(FVexKit_Void& Result, TArray<FString>& Op0, TArray<FString>& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_0TUTU(FVexKit_Void& Result, TArray<FVector2D>& Op0, TArray<FVector2D>& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_0TVTV(FVexKit_Void& Result, TArray<FVector>& Op0, TArray<FVector>& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_0TPTP(FVexKit_Void& Result, TArray<FVector4>& Op0, TArray<FVector4>& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_0T2T2(FVexKit_Void& Result, TArray<FVexKit_Mat2>& Op0, TArray<FVexKit_Mat2>& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_0T3T3(FVexKit_Void& Result, TArray<FVexKit_Mat3>& Op0, TArray<FVexKit_Mat3>& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_0T4T4(FVexKit_Void& Result, TArray<FMatrix>& Op0, TArray<FMatrix>& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = Op1;
}

void UVexKitFunctionLibrary::OP_EQUAL_0TDTD(FVexKit_Void& Result, TArray<FVexKit_Dict>& Op0, TArray<FVexKit_Dict>& Op1, FVexKit_VexContextInstance& VexContext)
{
	Op0 = Op1;
}

void UVexKitFunctionLibrary::Array_TII(TArray<int64>& Result, int64& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
}

void UVexKitFunctionLibrary::Array_TIII(TArray<int64>& Result, int64& Op0, int64& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
}

void UVexKitFunctionLibrary::Array_TIIII(TArray<int64>& Result, int64& Op0, int64& Op1, int64& Op2, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
}

void UVexKitFunctionLibrary::Array_TIIIII(TArray<int64>& Result, int64& Op0, int64& Op1, int64& Op2, int64& Op3, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
}

void UVexKitFunctionLibrary::Array_TIIIIII(TArray<int64>& Result, int64& Op0, int64& Op1, int64& Op2, int64& Op3, int64& Op4, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
}

void UVexKitFunctionLibrary::Array_TIIIIIII(TArray<int64>& Result, int64& Op0, int64& Op1, int64& Op2, int64& Op3, int64& Op4, int64& Op5, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
}

void UVexKitFunctionLibrary::Array_TIIIIIIII(TArray<int64>& Result, int64& Op0, int64& Op1, int64& Op2, int64& Op3, int64& Op4, int64& Op5, int64& Op6, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
}

void UVexKitFunctionLibrary::Array_TIIIIIIIII(TArray<int64>& Result, int64& Op0, int64& Op1, int64& Op2, int64& Op3, int64& Op4, int64& Op5, int64& Op6, int64& Op7, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
}

void UVexKitFunctionLibrary::Array_TIIIIIIIIII(TArray<int64>& Result, int64& Op0, int64& Op1, int64& Op2, int64& Op3, int64& Op4, int64& Op5, int64& Op6, int64& Op7, int64& Op8, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
}

void UVexKitFunctionLibrary::Array_TIIIIIIIIIII(TArray<int64>& Result, int64& Op0, int64& Op1, int64& Op2, int64& Op3, int64& Op4, int64& Op5, int64& Op6, int64& Op7, int64& Op8, int64& Op9, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
	Result.Add(Op9);
}

void UVexKitFunctionLibrary::Array_TFF(TArray<double>& Result, double& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
}

void UVexKitFunctionLibrary::Array_TFFF(TArray<double>& Result, double& Op0, double& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
}

void UVexKitFunctionLibrary::Array_TFFFF(TArray<double>& Result, double& Op0, double& Op1, double& Op2, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
}

void UVexKitFunctionLibrary::Array_TFFFFF(TArray<double>& Result, double& Op0, double& Op1, double& Op2, double& Op3, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
}

void UVexKitFunctionLibrary::Array_TFFFFFF(TArray<double>& Result, double& Op0, double& Op1, double& Op2, double& Op3, double& Op4, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
}

void UVexKitFunctionLibrary::Array_TFFFFFFF(TArray<double>& Result, double& Op0, double& Op1, double& Op2, double& Op3, double& Op4, double& Op5, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
}

void UVexKitFunctionLibrary::Array_TFFFFFFFF(TArray<double>& Result, double& Op0, double& Op1, double& Op2, double& Op3, double& Op4, double& Op5, double& Op6, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
}

void UVexKitFunctionLibrary::Array_TFFFFFFFFF(TArray<double>& Result, double& Op0, double& Op1, double& Op2, double& Op3, double& Op4, double& Op5, double& Op6, double& Op7, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
}

void UVexKitFunctionLibrary::Array_TFFFFFFFFFF(TArray<double>& Result, double& Op0, double& Op1, double& Op2, double& Op3, double& Op4, double& Op5, double& Op6, double& Op7, double& Op8, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
}

void UVexKitFunctionLibrary::Array_TFFFFFFFFFFF(TArray<double>& Result, double& Op0, double& Op1, double& Op2, double& Op3, double& Op4, double& Op5, double& Op6, double& Op7, double& Op8, double& Op9, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
	Result.Add(Op9);
}

void UVexKitFunctionLibrary::Array_TSS(TArray<FString>& Result, FString& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
}

void UVexKitFunctionLibrary::Array_TSSS(TArray<FString>& Result, FString& Op0, FString& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
}

void UVexKitFunctionLibrary::Array_TSSSS(TArray<FString>& Result, FString& Op0, FString& Op1, FString& Op2, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
}

void UVexKitFunctionLibrary::Array_TSSSSS(TArray<FString>& Result, FString& Op0, FString& Op1, FString& Op2, FString& Op3, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
}

void UVexKitFunctionLibrary::Array_TSSSSSS(TArray<FString>& Result, FString& Op0, FString& Op1, FString& Op2, FString& Op3, FString& Op4, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
}

void UVexKitFunctionLibrary::Array_TSSSSSSS(TArray<FString>& Result, FString& Op0, FString& Op1, FString& Op2, FString& Op3, FString& Op4, FString& Op5, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
}

void UVexKitFunctionLibrary::Array_TSSSSSSSS(TArray<FString>& Result, FString& Op0, FString& Op1, FString& Op2, FString& Op3, FString& Op4, FString& Op5, FString& Op6, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
}

void UVexKitFunctionLibrary::Array_TSSSSSSSSS(TArray<FString>& Result, FString& Op0, FString& Op1, FString& Op2, FString& Op3, FString& Op4, FString& Op5, FString& Op6, FString& Op7, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
}

void UVexKitFunctionLibrary::Array_TSSSSSSSSSS(TArray<FString>& Result, FString& Op0, FString& Op1, FString& Op2, FString& Op3, FString& Op4, FString& Op5, FString& Op6, FString& Op7, FString& Op8, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
}

void UVexKitFunctionLibrary::Array_TSSSSSSSSSSS(TArray<FString>& Result, FString& Op0, FString& Op1, FString& Op2, FString& Op3, FString& Op4, FString& Op5, FString& Op6, FString& Op7, FString& Op8, FString& Op9, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
	Result.Add(Op9);
}

void UVexKitFunctionLibrary::Array_TUU(TArray<FVector2D>& Result, FVector2D& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
}

void UVexKitFunctionLibrary::Array_TUUU(TArray<FVector2D>& Result, FVector2D& Op0, FVector2D& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
}

void UVexKitFunctionLibrary::Array_TUUUU(TArray<FVector2D>& Result, FVector2D& Op0, FVector2D& Op1, FVector2D& Op2, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
}

void UVexKitFunctionLibrary::Array_TUUUUU(TArray<FVector2D>& Result, FVector2D& Op0, FVector2D& Op1, FVector2D& Op2, FVector2D& Op3, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
}

void UVexKitFunctionLibrary::Array_TUUUUUU(TArray<FVector2D>& Result, FVector2D& Op0, FVector2D& Op1, FVector2D& Op2, FVector2D& Op3, FVector2D& Op4, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
}

void UVexKitFunctionLibrary::Array_TUUUUUUU(TArray<FVector2D>& Result, FVector2D& Op0, FVector2D& Op1, FVector2D& Op2, FVector2D& Op3, FVector2D& Op4, FVector2D& Op5, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
}

void UVexKitFunctionLibrary::Array_TUUUUUUUU(TArray<FVector2D>& Result, FVector2D& Op0, FVector2D& Op1, FVector2D& Op2, FVector2D& Op3, FVector2D& Op4, FVector2D& Op5, FVector2D& Op6, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
}

void UVexKitFunctionLibrary::Array_TUUUUUUUUU(TArray<FVector2D>& Result, FVector2D& Op0, FVector2D& Op1, FVector2D& Op2, FVector2D& Op3, FVector2D& Op4, FVector2D& Op5, FVector2D& Op6, FVector2D& Op7, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
}

void UVexKitFunctionLibrary::Array_TUUUUUUUUUU(TArray<FVector2D>& Result, FVector2D& Op0, FVector2D& Op1, FVector2D& Op2, FVector2D& Op3, FVector2D& Op4, FVector2D& Op5, FVector2D& Op6, FVector2D& Op7, FVector2D& Op8, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
}

void UVexKitFunctionLibrary::Array_TUUUUUUUUUUU(TArray<FVector2D>& Result, FVector2D& Op0, FVector2D& Op1, FVector2D& Op2, FVector2D& Op3, FVector2D& Op4, FVector2D& Op5, FVector2D& Op6, FVector2D& Op7, FVector2D& Op8, FVector2D& Op9, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
	Result.Add(Op9);
}

void UVexKitFunctionLibrary::Array_TVV(TArray<FVector>& Result, FVector& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
}

void UVexKitFunctionLibrary::Array_TVVV(TArray<FVector>& Result, FVector& Op0, FVector& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
}

void UVexKitFunctionLibrary::Array_TVVVV(TArray<FVector>& Result, FVector& Op0, FVector& Op1, FVector& Op2, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
}

void UVexKitFunctionLibrary::Array_TVVVVV(TArray<FVector>& Result, FVector& Op0, FVector& Op1, FVector& Op2, FVector& Op3, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
}

void UVexKitFunctionLibrary::Array_TVVVVVV(TArray<FVector>& Result, FVector& Op0, FVector& Op1, FVector& Op2, FVector& Op3, FVector& Op4, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
}

void UVexKitFunctionLibrary::Array_TVVVVVVV(TArray<FVector>& Result, FVector& Op0, FVector& Op1, FVector& Op2, FVector& Op3, FVector& Op4, FVector& Op5, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
}

void UVexKitFunctionLibrary::Array_TVVVVVVVV(TArray<FVector>& Result, FVector& Op0, FVector& Op1, FVector& Op2, FVector& Op3, FVector& Op4, FVector& Op5, FVector& Op6, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
}

void UVexKitFunctionLibrary::Array_TVVVVVVVVV(TArray<FVector>& Result, FVector& Op0, FVector& Op1, FVector& Op2, FVector& Op3, FVector& Op4, FVector& Op5, FVector& Op6, FVector& Op7, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
}

void UVexKitFunctionLibrary::Array_TVVVVVVVVVV(TArray<FVector>& Result, FVector& Op0, FVector& Op1, FVector& Op2, FVector& Op3, FVector& Op4, FVector& Op5, FVector& Op6, FVector& Op7, FVector& Op8, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
}

void UVexKitFunctionLibrary::Array_TVVVVVVVVVVV(TArray<FVector>& Result, FVector& Op0, FVector& Op1, FVector& Op2, FVector& Op3, FVector& Op4, FVector& Op5, FVector& Op6, FVector& Op7, FVector& Op8, FVector& Op9, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
	Result.Add(Op9);
}

void UVexKitFunctionLibrary::Array_TPP(TArray<FVector4>& Result, FVector4& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
}

void UVexKitFunctionLibrary::Array_TPPP(TArray<FVector4>& Result, FVector4& Op0, FVector4& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
}

void UVexKitFunctionLibrary::Array_TPPPP(TArray<FVector4>& Result, FVector4& Op0, FVector4& Op1, FVector4& Op2, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
}

void UVexKitFunctionLibrary::Array_TPPPPP(TArray<FVector4>& Result, FVector4& Op0, FVector4& Op1, FVector4& Op2, FVector4& Op3, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
}

void UVexKitFunctionLibrary::Array_TPPPPPP(TArray<FVector4>& Result, FVector4& Op0, FVector4& Op1, FVector4& Op2, FVector4& Op3, FVector4& Op4, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
}

void UVexKitFunctionLibrary::Array_TPPPPPPP(TArray<FVector4>& Result, FVector4& Op0, FVector4& Op1, FVector4& Op2, FVector4& Op3, FVector4& Op4, FVector4& Op5, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
}

void UVexKitFunctionLibrary::Array_TPPPPPPPP(TArray<FVector4>& Result, FVector4& Op0, FVector4& Op1, FVector4& Op2, FVector4& Op3, FVector4& Op4, FVector4& Op5, FVector4& Op6, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
}

void UVexKitFunctionLibrary::Array_TPPPPPPPPP(TArray<FVector4>& Result, FVector4& Op0, FVector4& Op1, FVector4& Op2, FVector4& Op3, FVector4& Op4, FVector4& Op5, FVector4& Op6, FVector4& Op7, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
}

void UVexKitFunctionLibrary::Array_TPPPPPPPPPP(TArray<FVector4>& Result, FVector4& Op0, FVector4& Op1, FVector4& Op2, FVector4& Op3, FVector4& Op4, FVector4& Op5, FVector4& Op6, FVector4& Op7, FVector4& Op8, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
}

void UVexKitFunctionLibrary::Array_TPPPPPPPPPPP(TArray<FVector4>& Result, FVector4& Op0, FVector4& Op1, FVector4& Op2, FVector4& Op3, FVector4& Op4, FVector4& Op5, FVector4& Op6, FVector4& Op7, FVector4& Op8, FVector4& Op9, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
	Result.Add(Op9);
}

void UVexKitFunctionLibrary::Array_T22(TArray<FVexKit_Mat2>& Result, FVexKit_Mat2& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
}

void UVexKitFunctionLibrary::Array_T222(TArray<FVexKit_Mat2>& Result, FVexKit_Mat2& Op0, FVexKit_Mat2& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
}

void UVexKitFunctionLibrary::Array_T2222(TArray<FVexKit_Mat2>& Result, FVexKit_Mat2& Op0, FVexKit_Mat2& Op1, FVexKit_Mat2& Op2, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
}

void UVexKitFunctionLibrary::Array_T22222(TArray<FVexKit_Mat2>& Result, FVexKit_Mat2& Op0, FVexKit_Mat2& Op1, FVexKit_Mat2& Op2, FVexKit_Mat2& Op3, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
}

void UVexKitFunctionLibrary::Array_T222222(TArray<FVexKit_Mat2>& Result, FVexKit_Mat2& Op0, FVexKit_Mat2& Op1, FVexKit_Mat2& Op2, FVexKit_Mat2& Op3, FVexKit_Mat2& Op4, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
}

void UVexKitFunctionLibrary::Array_T2222222(TArray<FVexKit_Mat2>& Result, FVexKit_Mat2& Op0, FVexKit_Mat2& Op1, FVexKit_Mat2& Op2, FVexKit_Mat2& Op3, FVexKit_Mat2& Op4, FVexKit_Mat2& Op5, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
}

void UVexKitFunctionLibrary::Array_T22222222(TArray<FVexKit_Mat2>& Result, FVexKit_Mat2& Op0, FVexKit_Mat2& Op1, FVexKit_Mat2& Op2, FVexKit_Mat2& Op3, FVexKit_Mat2& Op4, FVexKit_Mat2& Op5, FVexKit_Mat2& Op6, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
}

void UVexKitFunctionLibrary::Array_T222222222(TArray<FVexKit_Mat2>& Result, FVexKit_Mat2& Op0, FVexKit_Mat2& Op1, FVexKit_Mat2& Op2, FVexKit_Mat2& Op3, FVexKit_Mat2& Op4, FVexKit_Mat2& Op5, FVexKit_Mat2& Op6, FVexKit_Mat2& Op7, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
}

void UVexKitFunctionLibrary::Array_T2222222222(TArray<FVexKit_Mat2>& Result, FVexKit_Mat2& Op0, FVexKit_Mat2& Op1, FVexKit_Mat2& Op2, FVexKit_Mat2& Op3, FVexKit_Mat2& Op4, FVexKit_Mat2& Op5, FVexKit_Mat2& Op6, FVexKit_Mat2& Op7, FVexKit_Mat2& Op8, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
}

void UVexKitFunctionLibrary::Array_T22222222222(TArray<FVexKit_Mat2>& Result, FVexKit_Mat2& Op0, FVexKit_Mat2& Op1, FVexKit_Mat2& Op2, FVexKit_Mat2& Op3, FVexKit_Mat2& Op4, FVexKit_Mat2& Op5, FVexKit_Mat2& Op6, FVexKit_Mat2& Op7, FVexKit_Mat2& Op8, FVexKit_Mat2& Op9, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
	Result.Add(Op9);
}

void UVexKitFunctionLibrary::Array_T33(TArray<FVexKit_Mat3>& Result, FVexKit_Mat3& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
}

void UVexKitFunctionLibrary::Array_T333(TArray<FVexKit_Mat3>& Result, FVexKit_Mat3& Op0, FVexKit_Mat3& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
}

void UVexKitFunctionLibrary::Array_T3333(TArray<FVexKit_Mat3>& Result, FVexKit_Mat3& Op0, FVexKit_Mat3& Op1, FVexKit_Mat3& Op2, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
}

void UVexKitFunctionLibrary::Array_T33333(TArray<FVexKit_Mat3>& Result, FVexKit_Mat3& Op0, FVexKit_Mat3& Op1, FVexKit_Mat3& Op2, FVexKit_Mat3& Op3, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
}

void UVexKitFunctionLibrary::Array_T333333(TArray<FVexKit_Mat3>& Result, FVexKit_Mat3& Op0, FVexKit_Mat3& Op1, FVexKit_Mat3& Op2, FVexKit_Mat3& Op3, FVexKit_Mat3& Op4, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
}

void UVexKitFunctionLibrary::Array_T3333333(TArray<FVexKit_Mat3>& Result, FVexKit_Mat3& Op0, FVexKit_Mat3& Op1, FVexKit_Mat3& Op2, FVexKit_Mat3& Op3, FVexKit_Mat3& Op4, FVexKit_Mat3& Op5, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
}

void UVexKitFunctionLibrary::Array_T33333333(TArray<FVexKit_Mat3>& Result, FVexKit_Mat3& Op0, FVexKit_Mat3& Op1, FVexKit_Mat3& Op2, FVexKit_Mat3& Op3, FVexKit_Mat3& Op4, FVexKit_Mat3& Op5, FVexKit_Mat3& Op6, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
}

void UVexKitFunctionLibrary::Array_T333333333(TArray<FVexKit_Mat3>& Result, FVexKit_Mat3& Op0, FVexKit_Mat3& Op1, FVexKit_Mat3& Op2, FVexKit_Mat3& Op3, FVexKit_Mat3& Op4, FVexKit_Mat3& Op5, FVexKit_Mat3& Op6, FVexKit_Mat3& Op7, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
}

void UVexKitFunctionLibrary::Array_T3333333333(TArray<FVexKit_Mat3>& Result, FVexKit_Mat3& Op0, FVexKit_Mat3& Op1, FVexKit_Mat3& Op2, FVexKit_Mat3& Op3, FVexKit_Mat3& Op4, FVexKit_Mat3& Op5, FVexKit_Mat3& Op6, FVexKit_Mat3& Op7, FVexKit_Mat3& Op8, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
}

void UVexKitFunctionLibrary::Array_T33333333333(TArray<FVexKit_Mat3>& Result, FVexKit_Mat3& Op0, FVexKit_Mat3& Op1, FVexKit_Mat3& Op2, FVexKit_Mat3& Op3, FVexKit_Mat3& Op4, FVexKit_Mat3& Op5, FVexKit_Mat3& Op6, FVexKit_Mat3& Op7, FVexKit_Mat3& Op8, FVexKit_Mat3& Op9, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
	Result.Add(Op9);
}

void UVexKitFunctionLibrary::Array_T44(TArray<FMatrix>& Result, FMatrix& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
}

void UVexKitFunctionLibrary::Array_T444(TArray<FMatrix>& Result, FMatrix& Op0, FMatrix& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
}

void UVexKitFunctionLibrary::Array_T4444(TArray<FMatrix>& Result, FMatrix& Op0, FMatrix& Op1, FMatrix& Op2, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
}

void UVexKitFunctionLibrary::Array_T44444(TArray<FMatrix>& Result, FMatrix& Op0, FMatrix& Op1, FMatrix& Op2, FMatrix& Op3, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
}

void UVexKitFunctionLibrary::Array_T444444(TArray<FMatrix>& Result, FMatrix& Op0, FMatrix& Op1, FMatrix& Op2, FMatrix& Op3, FMatrix& Op4, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
}

void UVexKitFunctionLibrary::Array_T4444444(TArray<FMatrix>& Result, FMatrix& Op0, FMatrix& Op1, FMatrix& Op2, FMatrix& Op3, FMatrix& Op4, FMatrix& Op5, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
}

void UVexKitFunctionLibrary::Array_T44444444(TArray<FMatrix>& Result, FMatrix& Op0, FMatrix& Op1, FMatrix& Op2, FMatrix& Op3, FMatrix& Op4, FMatrix& Op5, FMatrix& Op6, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
}

void UVexKitFunctionLibrary::Array_T444444444(TArray<FMatrix>& Result, FMatrix& Op0, FMatrix& Op1, FMatrix& Op2, FMatrix& Op3, FMatrix& Op4, FMatrix& Op5, FMatrix& Op6, FMatrix& Op7, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
}

void UVexKitFunctionLibrary::Array_T4444444444(TArray<FMatrix>& Result, FMatrix& Op0, FMatrix& Op1, FMatrix& Op2, FMatrix& Op3, FMatrix& Op4, FMatrix& Op5, FMatrix& Op6, FMatrix& Op7, FMatrix& Op8, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
}

void UVexKitFunctionLibrary::Array_T44444444444(TArray<FMatrix>& Result, FMatrix& Op0, FMatrix& Op1, FMatrix& Op2, FMatrix& Op3, FMatrix& Op4, FMatrix& Op5, FMatrix& Op6, FMatrix& Op7, FMatrix& Op8, FMatrix& Op9, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
	Result.Add(Op9);
}

void UVexKitFunctionLibrary::Array_TDD(TArray<FVexKit_Dict>& Result, FVexKit_Dict& Op0, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
}

void UVexKitFunctionLibrary::Array_TDDD(TArray<FVexKit_Dict>& Result, FVexKit_Dict& Op0, FVexKit_Dict& Op1, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
}

void UVexKitFunctionLibrary::Array_TDDDD(TArray<FVexKit_Dict>& Result, FVexKit_Dict& Op0, FVexKit_Dict& Op1, FVexKit_Dict& Op2, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
}

void UVexKitFunctionLibrary::Array_TDDDDD(TArray<FVexKit_Dict>& Result, FVexKit_Dict& Op0, FVexKit_Dict& Op1, FVexKit_Dict& Op2, FVexKit_Dict& Op3, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
}

void UVexKitFunctionLibrary::Array_TDDDDDD(TArray<FVexKit_Dict>& Result, FVexKit_Dict& Op0, FVexKit_Dict& Op1, FVexKit_Dict& Op2, FVexKit_Dict& Op3, FVexKit_Dict& Op4, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
}

void UVexKitFunctionLibrary::Array_TDDDDDDD(TArray<FVexKit_Dict>& Result, FVexKit_Dict& Op0, FVexKit_Dict& Op1, FVexKit_Dict& Op2, FVexKit_Dict& Op3, FVexKit_Dict& Op4, FVexKit_Dict& Op5, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
}

void UVexKitFunctionLibrary::Array_TDDDDDDDD(TArray<FVexKit_Dict>& Result, FVexKit_Dict& Op0, FVexKit_Dict& Op1, FVexKit_Dict& Op2, FVexKit_Dict& Op3, FVexKit_Dict& Op4, FVexKit_Dict& Op5, FVexKit_Dict& Op6, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
}

void UVexKitFunctionLibrary::Array_TDDDDDDDDD(TArray<FVexKit_Dict>& Result, FVexKit_Dict& Op0, FVexKit_Dict& Op1, FVexKit_Dict& Op2, FVexKit_Dict& Op3, FVexKit_Dict& Op4, FVexKit_Dict& Op5, FVexKit_Dict& Op6, FVexKit_Dict& Op7, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
}

void UVexKitFunctionLibrary::Array_TDDDDDDDDDD(TArray<FVexKit_Dict>& Result, FVexKit_Dict& Op0, FVexKit_Dict& Op1, FVexKit_Dict& Op2, FVexKit_Dict& Op3, FVexKit_Dict& Op4, FVexKit_Dict& Op5, FVexKit_Dict& Op6, FVexKit_Dict& Op7, FVexKit_Dict& Op8, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
}

void UVexKitFunctionLibrary::Array_TDDDDDDDDDDD(TArray<FVexKit_Dict>& Result, FVexKit_Dict& Op0, FVexKit_Dict& Op1, FVexKit_Dict& Op2, FVexKit_Dict& Op3, FVexKit_Dict& Op4, FVexKit_Dict& Op5, FVexKit_Dict& Op6, FVexKit_Dict& Op7, FVexKit_Dict& Op8, FVexKit_Dict& Op9, FVexKit_VexContextInstance& VexContext)
{
	Result.Add(Op0);
	Result.Add(Op1);
	Result.Add(Op2);
	Result.Add(Op3);
	Result.Add(Op4);
	Result.Add(Op5);
	Result.Add(Op6);
	Result.Add(Op7);
	Result.Add(Op8);
	Result.Add(Op9);
}

void UVexKitFunctionLibrary::Append_0TFF(FVexKit_Void& Result, TArray<double>& Array, double& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Append_0TFTF(FVexKit_Void& Result, TArray<double>& Array, TArray<double>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::Insert_0TFIF(FVexKit_Void& Result, TArray<double>& Array, int64& Index, double& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Value, Index);
}

void UVexKitFunctionLibrary::Insert_0TFITF(FVexKit_Void& Result, TArray<double>& Array, int64& Index, TArray<double>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Values, Index);
}

void UVexKitFunctionLibrary::IsValidIndex_ITFI(int64& Result, TArray<double>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.IsValidIndex(Index);
}

void UVexKitFunctionLibrary::Len_ITF(int64& Result, TArray<double>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Num();
}

void UVexKitFunctionLibrary::Pop_FTF(double& Result, TArray<double>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Pop();
}

void UVexKitFunctionLibrary::Push_0TFF(FVexKit_Void& Result, TArray<double>& Array, double& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Push_0TFTF(FVexKit_Void& Result, TArray<double>& Array, TArray<double>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::RemoveIndex_FTFI(double& Result, TArray<double>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array[Index];
	Array.RemoveAt(Index);
}

void UVexKitFunctionLibrary::RemoveValue_ITFF(int64& Result, TArray<double>& Array, double& Value, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.RemoveSingle(Value);
}

void UVexKitFunctionLibrary::Resize_0TFI(FVexKit_Void& Result, TArray<double>& Array, int64& Size, FVexKit_VexContextInstance& VexContext)
{
	Array.SetNum(Size);
}

void UVexKitFunctionLibrary::Resize_0TFIF(FVexKit_Void& Result, TArray<double>& Array, int64& Size, double& Val, FVexKit_VexContextInstance& VexContext)
{
	int32 Num = Array.Num();
	Array.SetNum(Size);
	for (int32 I = Num, N = Size; I < N; I++) { Array[I] = Val; };
}

void UVexKitFunctionLibrary::Reverse_TFTF(TArray<double>& Result, TArray<double>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array;
	Algo::Reverse(Result);
}

void UVexKitFunctionLibrary::Slice_TFTFII(TArray<double>& Result, TArray<double>& Array, int64& Start, int64& End, FVexKit_VexContextInstance& VexContext)
{
	static int64 Step = 1;
	Slice_TFTFIII(Result, Array, Start, End, Step, VexContext);
}

void UVexKitFunctionLibrary::Slice_TFTFIII(TArray<double>& Result, TArray<double>& Array, int64& Start, int64& End, int64& Step, FVexKit_VexContextInstance& VexContext)
{
	if (Step == 0)
	{
		Result.Reset();
		return;
	};
	int64 Num = Array.Num();
	int64 MyStart = Start < 0 ? FMath::Max(Num - Start, 0) : FMath::Min(Start, Num);
	int64 MyEnd = End < 0 ? FMath::Max(Num - End, 0) : FMath::Min(End, Num);
	if (Step < 0) { ::Swap(MyStart, MyEnd); };
	for (int32 I = Start, N = End; I < N; I += Step)
	{
		Result.Add(Array[I]);
	}
}

void UVexKitFunctionLibrary::Append_0TSS(FVexKit_Void& Result, TArray<FString>& Array, FString& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Append_0TSTS(FVexKit_Void& Result, TArray<FString>& Array, TArray<FString>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::Insert_0TSIS(FVexKit_Void& Result, TArray<FString>& Array, int64& Index, FString& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Value, Index);
}

void UVexKitFunctionLibrary::Insert_0TSITS(FVexKit_Void& Result, TArray<FString>& Array, int64& Index, TArray<FString>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Values, Index);
}

void UVexKitFunctionLibrary::IsValidIndex_ITSI(int64& Result, TArray<FString>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.IsValidIndex(Index);
}

void UVexKitFunctionLibrary::Len_ITS(int64& Result, TArray<FString>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Num();
}

void UVexKitFunctionLibrary::Pop_STS(FString& Result, TArray<FString>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Pop();
}

void UVexKitFunctionLibrary::Push_0TSS(FVexKit_Void& Result, TArray<FString>& Array, FString& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Push_0TSTS(FVexKit_Void& Result, TArray<FString>& Array, TArray<FString>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::RemoveIndex_STSI(FString& Result, TArray<FString>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array[Index];
	Array.RemoveAt(Index);
}

void UVexKitFunctionLibrary::RemoveValue_ITSS(int64& Result, TArray<FString>& Array, FString& Value, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.RemoveSingle(Value);
}

void UVexKitFunctionLibrary::Resize_0TSI(FVexKit_Void& Result, TArray<FString>& Array, int64& Size, FVexKit_VexContextInstance& VexContext)
{
	Array.SetNum(Size);
}

void UVexKitFunctionLibrary::Resize_0TSIS(FVexKit_Void& Result, TArray<FString>& Array, int64& Size, FString& Val, FVexKit_VexContextInstance& VexContext)
{
	int32 Num = Array.Num();
	Array.SetNum(Size);
	for (int32 I = Num, N = Size; I < N; I++) { Array[I] = Val; };
}

void UVexKitFunctionLibrary::Reverse_TSTS(TArray<FString>& Result, TArray<FString>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array;
	Algo::Reverse(Result);
}

void UVexKitFunctionLibrary::Slice_TSTSII(TArray<FString>& Result, TArray<FString>& Array, int64& Start, int64& End, FVexKit_VexContextInstance& VexContext)
{
	static int64 Step = 1;
	Slice_TSTSIII(Result, Array, Start, End, Step, VexContext);
}

void UVexKitFunctionLibrary::Slice_TSTSIII(TArray<FString>& Result, TArray<FString>& Array, int64& Start, int64& End, int64& Step, FVexKit_VexContextInstance& VexContext)
{
	if (Step == 0)
	{
		Result.Reset();
		return;
	};
	int64 Num = Array.Num();
	int64 MyStart = Start < 0 ? FMath::Max(Num - Start, 0) : FMath::Min(Start, Num);
	int64 MyEnd = End < 0 ? FMath::Max(Num - End, 0) : FMath::Min(End, Num);
	if (Step < 0) { ::Swap(MyStart, MyEnd); };
	for (int32 I = Start, N = End; I < N; I += Step)
	{
		Result.Add(Array[I]);
	}
}

void UVexKitFunctionLibrary::Append_0TUU(FVexKit_Void& Result, TArray<FVector2D>& Array, FVector2D& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Append_0TUTU(FVexKit_Void& Result, TArray<FVector2D>& Array, TArray<FVector2D>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::Insert_0TUIU(FVexKit_Void& Result, TArray<FVector2D>& Array, int64& Index, FVector2D& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Value, Index);
}

void UVexKitFunctionLibrary::Insert_0TUITU(FVexKit_Void& Result, TArray<FVector2D>& Array, int64& Index, TArray<FVector2D>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Values, Index);
}

void UVexKitFunctionLibrary::IsValidIndex_ITUI(int64& Result, TArray<FVector2D>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.IsValidIndex(Index);
}

void UVexKitFunctionLibrary::Len_ITU(int64& Result, TArray<FVector2D>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Num();
}

void UVexKitFunctionLibrary::Pop_UTU(FVector2D& Result, TArray<FVector2D>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Pop();
}

void UVexKitFunctionLibrary::Push_0TUU(FVexKit_Void& Result, TArray<FVector2D>& Array, FVector2D& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Push_0TUTU(FVexKit_Void& Result, TArray<FVector2D>& Array, TArray<FVector2D>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::RemoveIndex_UTUI(FVector2D& Result, TArray<FVector2D>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array[Index];
	Array.RemoveAt(Index);
}

void UVexKitFunctionLibrary::RemoveValue_ITUU(int64& Result, TArray<FVector2D>& Array, FVector2D& Value, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.RemoveSingle(Value);
}

void UVexKitFunctionLibrary::Resize_0TUI(FVexKit_Void& Result, TArray<FVector2D>& Array, int64& Size, FVexKit_VexContextInstance& VexContext)
{
	Array.SetNum(Size);
}

void UVexKitFunctionLibrary::Resize_0TUIU(FVexKit_Void& Result, TArray<FVector2D>& Array, int64& Size, FVector2D& Val, FVexKit_VexContextInstance& VexContext)
{
	int32 Num = Array.Num();
	Array.SetNum(Size);
	for (int32 I = Num, N = Size; I < N; I++) { Array[I] = Val; };
}

void UVexKitFunctionLibrary::Reverse_TUTU(TArray<FVector2D>& Result, TArray<FVector2D>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array;
	Algo::Reverse(Result);
}

void UVexKitFunctionLibrary::Slice_TUTUII(TArray<FVector2D>& Result, TArray<FVector2D>& Array, int64& Start, int64& End, FVexKit_VexContextInstance& VexContext)
{
	static int64 Step = 1;
	Slice_TUTUIII(Result, Array, Start, End, Step, VexContext);
}

void UVexKitFunctionLibrary::Slice_TUTUIII(TArray<FVector2D>& Result, TArray<FVector2D>& Array, int64& Start, int64& End, int64& Step, FVexKit_VexContextInstance& VexContext)
{
	if (Step == 0)
	{
		Result.Reset();
		return;
	};
	int64 Num = Array.Num();
	int64 MyStart = Start < 0 ? FMath::Max(Num - Start, 0) : FMath::Min(Start, Num);
	int64 MyEnd = End < 0 ? FMath::Max(Num - End, 0) : FMath::Min(End, Num);
	if (Step < 0) { ::Swap(MyStart, MyEnd); };
	for (int32 I = Start, N = End; I < N; I += Step)
	{
		Result.Add(Array[I]);
	}
}

void UVexKitFunctionLibrary::Append_0TVV(FVexKit_Void& Result, TArray<FVector>& Array, FVector& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Append_0TVTV(FVexKit_Void& Result, TArray<FVector>& Array, TArray<FVector>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::Insert_0TVIV(FVexKit_Void& Result, TArray<FVector>& Array, int64& Index, FVector& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Value, Index);
}

void UVexKitFunctionLibrary::Insert_0TVITV(FVexKit_Void& Result, TArray<FVector>& Array, int64& Index, TArray<FVector>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Values, Index);
}

void UVexKitFunctionLibrary::IsValidIndex_ITVI(int64& Result, TArray<FVector>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.IsValidIndex(Index);
}

void UVexKitFunctionLibrary::Len_ITV(int64& Result, TArray<FVector>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Num();
}

void UVexKitFunctionLibrary::Pop_VTV(FVector& Result, TArray<FVector>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Pop();
}

void UVexKitFunctionLibrary::Push_0TVV(FVexKit_Void& Result, TArray<FVector>& Array, FVector& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Push_0TVTV(FVexKit_Void& Result, TArray<FVector>& Array, TArray<FVector>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::RemoveIndex_VTVI(FVector& Result, TArray<FVector>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array[Index];
	Array.RemoveAt(Index);
}

void UVexKitFunctionLibrary::RemoveValue_ITVV(int64& Result, TArray<FVector>& Array, FVector& Value, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.RemoveSingle(Value);
}

void UVexKitFunctionLibrary::Resize_0TVI(FVexKit_Void& Result, TArray<FVector>& Array, int64& Size, FVexKit_VexContextInstance& VexContext)
{
	Array.SetNum(Size);
}

void UVexKitFunctionLibrary::Resize_0TVIV(FVexKit_Void& Result, TArray<FVector>& Array, int64& Size, FVector& Val, FVexKit_VexContextInstance& VexContext)
{
	int32 Num = Array.Num();
	Array.SetNum(Size);
	for (int32 I = Num, N = Size; I < N; I++) { Array[I] = Val; };
}

void UVexKitFunctionLibrary::Reverse_TVTV(TArray<FVector>& Result, TArray<FVector>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array;
	Algo::Reverse(Result);
}

void UVexKitFunctionLibrary::Slice_TVTVII(TArray<FVector>& Result, TArray<FVector>& Array, int64& Start, int64& End, FVexKit_VexContextInstance& VexContext)
{
	static int64 Step = 1;
	Slice_TVTVIII(Result, Array, Start, End, Step, VexContext);
}

void UVexKitFunctionLibrary::Slice_TVTVIII(TArray<FVector>& Result, TArray<FVector>& Array, int64& Start, int64& End, int64& Step, FVexKit_VexContextInstance& VexContext)
{
	if (Step == 0)
	{
		Result.Reset();
		return;
	};
	int64 Num = Array.Num();
	int64 MyStart = Start < 0 ? FMath::Max(Num - Start, 0) : FMath::Min(Start, Num);
	int64 MyEnd = End < 0 ? FMath::Max(Num - End, 0) : FMath::Min(End, Num);
	if (Step < 0) { ::Swap(MyStart, MyEnd); };
	for (int32 I = Start, N = End; I < N; I += Step)
	{
		Result.Add(Array[I]);
	}
}

void UVexKitFunctionLibrary::Append_0TPP(FVexKit_Void& Result, TArray<FVector4>& Array, FVector4& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Append_0TPTP(FVexKit_Void& Result, TArray<FVector4>& Array, TArray<FVector4>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::Insert_0TPIP(FVexKit_Void& Result, TArray<FVector4>& Array, int64& Index, FVector4& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Value, Index);
}

void UVexKitFunctionLibrary::Insert_0TPITP(FVexKit_Void& Result, TArray<FVector4>& Array, int64& Index, TArray<FVector4>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Values, Index);
}

void UVexKitFunctionLibrary::IsValidIndex_ITPI(int64& Result, TArray<FVector4>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.IsValidIndex(Index);
}

void UVexKitFunctionLibrary::Len_ITP(int64& Result, TArray<FVector4>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Num();
}

void UVexKitFunctionLibrary::Pop_PTP(FVector4& Result, TArray<FVector4>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Pop();
}

void UVexKitFunctionLibrary::Push_0TPP(FVexKit_Void& Result, TArray<FVector4>& Array, FVector4& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Push_0TPTP(FVexKit_Void& Result, TArray<FVector4>& Array, TArray<FVector4>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::RemoveIndex_PTPI(FVector4& Result, TArray<FVector4>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array[Index];
	Array.RemoveAt(Index);
}

void UVexKitFunctionLibrary::RemoveValue_ITPP(int64& Result, TArray<FVector4>& Array, FVector4& Value, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.RemoveSingle(Value);
}

void UVexKitFunctionLibrary::Resize_0TPI(FVexKit_Void& Result, TArray<FVector4>& Array, int64& Size, FVexKit_VexContextInstance& VexContext)
{
	Array.SetNum(Size);
}

void UVexKitFunctionLibrary::Resize_0TPIP(FVexKit_Void& Result, TArray<FVector4>& Array, int64& Size, FVector4& Val, FVexKit_VexContextInstance& VexContext)
{
	int32 Num = Array.Num();
	Array.SetNum(Size);
	for (int32 I = Num, N = Size; I < N; I++) { Array[I] = Val; };
}

void UVexKitFunctionLibrary::Reverse_TPTP(TArray<FVector4>& Result, TArray<FVector4>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array;
	Algo::Reverse(Result);
}

void UVexKitFunctionLibrary::Slice_TPTPII(TArray<FVector4>& Result, TArray<FVector4>& Array, int64& Start, int64& End, FVexKit_VexContextInstance& VexContext)
{
	static int64 Step = 1;
	Slice_TPTPIII(Result, Array, Start, End, Step, VexContext);
}

void UVexKitFunctionLibrary::Slice_TPTPIII(TArray<FVector4>& Result, TArray<FVector4>& Array, int64& Start, int64& End, int64& Step, FVexKit_VexContextInstance& VexContext)
{
	if (Step == 0)
	{
		Result.Reset();
		return;
	};
	int64 Num = Array.Num();
	int64 MyStart = Start < 0 ? FMath::Max(Num - Start, 0) : FMath::Min(Start, Num);
	int64 MyEnd = End < 0 ? FMath::Max(Num - End, 0) : FMath::Min(End, Num);
	if (Step < 0) { ::Swap(MyStart, MyEnd); };
	for (int32 I = Start, N = End; I < N; I += Step)
	{
		Result.Add(Array[I]);
	}
}

void UVexKitFunctionLibrary::Append_0T22(FVexKit_Void& Result, TArray<FVexKit_Mat2>& Array, FVexKit_Mat2& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Append_0T2T2(FVexKit_Void& Result, TArray<FVexKit_Mat2>& Array, TArray<FVexKit_Mat2>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::Insert_0T2I2(FVexKit_Void& Result, TArray<FVexKit_Mat2>& Array, int64& Index, FVexKit_Mat2& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Value, Index);
}

void UVexKitFunctionLibrary::Insert_0T2IT2(FVexKit_Void& Result, TArray<FVexKit_Mat2>& Array, int64& Index, TArray<FVexKit_Mat2>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Values, Index);
}

void UVexKitFunctionLibrary::IsValidIndex_IT2I(int64& Result, TArray<FVexKit_Mat2>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.IsValidIndex(Index);
}

void UVexKitFunctionLibrary::Len_IT2(int64& Result, TArray<FVexKit_Mat2>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Num();
}

void UVexKitFunctionLibrary::Pop_2T2(FVexKit_Mat2& Result, TArray<FVexKit_Mat2>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Pop();
}

void UVexKitFunctionLibrary::Push_0T22(FVexKit_Void& Result, TArray<FVexKit_Mat2>& Array, FVexKit_Mat2& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Push_0T2T2(FVexKit_Void& Result, TArray<FVexKit_Mat2>& Array, TArray<FVexKit_Mat2>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::RemoveIndex_2T2I(FVexKit_Mat2& Result, TArray<FVexKit_Mat2>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array[Index];
	Array.RemoveAt(Index);
}

void UVexKitFunctionLibrary::RemoveValue_IT22(int64& Result, TArray<FVexKit_Mat2>& Array, FVexKit_Mat2& Value, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.RemoveSingle(Value);
}

void UVexKitFunctionLibrary::Resize_0T2I(FVexKit_Void& Result, TArray<FVexKit_Mat2>& Array, int64& Size, FVexKit_VexContextInstance& VexContext)
{
	Array.SetNum(Size);
}

void UVexKitFunctionLibrary::Resize_0T2I2(FVexKit_Void& Result, TArray<FVexKit_Mat2>& Array, int64& Size, FVexKit_Mat2& Val, FVexKit_VexContextInstance& VexContext)
{
	int32 Num = Array.Num();
	Array.SetNum(Size);
	for (int32 I = Num, N = Size; I < N; I++) { Array[I] = Val; };
}

void UVexKitFunctionLibrary::Reverse_T2T2(TArray<FVexKit_Mat2>& Result, TArray<FVexKit_Mat2>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array;
	Algo::Reverse(Result);
}

void UVexKitFunctionLibrary::Slice_T2T2II(TArray<FVexKit_Mat2>& Result, TArray<FVexKit_Mat2>& Array, int64& Start, int64& End, FVexKit_VexContextInstance& VexContext)
{
	static int64 Step = 1;
	Slice_T2T2III(Result, Array, Start, End, Step, VexContext);
}

void UVexKitFunctionLibrary::Slice_T2T2III(TArray<FVexKit_Mat2>& Result, TArray<FVexKit_Mat2>& Array, int64& Start, int64& End, int64& Step, FVexKit_VexContextInstance& VexContext)
{
	if (Step == 0)
	{
		Result.Reset();
		return;
	};
	int64 Num = Array.Num();
	int64 MyStart = Start < 0 ? FMath::Max(Num - Start, 0) : FMath::Min(Start, Num);
	int64 MyEnd = End < 0 ? FMath::Max(Num - End, 0) : FMath::Min(End, Num);
	if (Step < 0) { ::Swap(MyStart, MyEnd); };
	for (int32 I = Start, N = End; I < N; I += Step)
	{
		Result.Add(Array[I]);
	}
}

void UVexKitFunctionLibrary::Append_0T33(FVexKit_Void& Result, TArray<FVexKit_Mat3>& Array, FVexKit_Mat3& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Append_0T3T3(FVexKit_Void& Result, TArray<FVexKit_Mat3>& Array, TArray<FVexKit_Mat3>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::Insert_0T3I3(FVexKit_Void& Result, TArray<FVexKit_Mat3>& Array, int64& Index, FVexKit_Mat3& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Value, Index);
}

void UVexKitFunctionLibrary::Insert_0T3IT3(FVexKit_Void& Result, TArray<FVexKit_Mat3>& Array, int64& Index, TArray<FVexKit_Mat3>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Values, Index);
}

void UVexKitFunctionLibrary::IsValidIndex_IT3I(int64& Result, TArray<FVexKit_Mat3>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.IsValidIndex(Index);
}

void UVexKitFunctionLibrary::Len_IT3(int64& Result, TArray<FVexKit_Mat3>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Num();
}

void UVexKitFunctionLibrary::Pop_3T3(FVexKit_Mat3& Result, TArray<FVexKit_Mat3>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Pop();
}

void UVexKitFunctionLibrary::Push_0T33(FVexKit_Void& Result, TArray<FVexKit_Mat3>& Array, FVexKit_Mat3& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Push_0T3T3(FVexKit_Void& Result, TArray<FVexKit_Mat3>& Array, TArray<FVexKit_Mat3>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::RemoveIndex_3T3I(FVexKit_Mat3& Result, TArray<FVexKit_Mat3>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array[Index];
	Array.RemoveAt(Index);
}

void UVexKitFunctionLibrary::RemoveValue_IT33(int64& Result, TArray<FVexKit_Mat3>& Array, FVexKit_Mat3& Value, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.RemoveSingle(Value);
}

void UVexKitFunctionLibrary::Resize_0T3I(FVexKit_Void& Result, TArray<FVexKit_Mat3>& Array, int64& Size, FVexKit_VexContextInstance& VexContext)
{
	Array.SetNum(Size);
}

void UVexKitFunctionLibrary::Resize_0T3I3(FVexKit_Void& Result, TArray<FVexKit_Mat3>& Array, int64& Size, FVexKit_Mat3& Val, FVexKit_VexContextInstance& VexContext)
{
	int32 Num = Array.Num();
	Array.SetNum(Size);
	for (int32 I = Num, N = Size; I < N; I++) { Array[I] = Val; };
}

void UVexKitFunctionLibrary::Reverse_T3T3(TArray<FVexKit_Mat3>& Result, TArray<FVexKit_Mat3>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array;
	Algo::Reverse(Result);
}

void UVexKitFunctionLibrary::Slice_T3T3II(TArray<FVexKit_Mat3>& Result, TArray<FVexKit_Mat3>& Array, int64& Start, int64& End, FVexKit_VexContextInstance& VexContext)
{
	static int64 Step = 1;
	Slice_T3T3III(Result, Array, Start, End, Step, VexContext);
}

void UVexKitFunctionLibrary::Slice_T3T3III(TArray<FVexKit_Mat3>& Result, TArray<FVexKit_Mat3>& Array, int64& Start, int64& End, int64& Step, FVexKit_VexContextInstance& VexContext)
{
	if (Step == 0)
	{
		Result.Reset();
		return;
	};
	int64 Num = Array.Num();
	int64 MyStart = Start < 0 ? FMath::Max(Num - Start, 0) : FMath::Min(Start, Num);
	int64 MyEnd = End < 0 ? FMath::Max(Num - End, 0) : FMath::Min(End, Num);
	if (Step < 0) { ::Swap(MyStart, MyEnd); };
	for (int32 I = Start, N = End; I < N; I += Step)
	{
		Result.Add(Array[I]);
	}
}

void UVexKitFunctionLibrary::Append_0T44(FVexKit_Void& Result, TArray<FMatrix>& Array, FMatrix& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Append_0T4T4(FVexKit_Void& Result, TArray<FMatrix>& Array, TArray<FMatrix>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::Insert_0T4I4(FVexKit_Void& Result, TArray<FMatrix>& Array, int64& Index, FMatrix& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Value, Index);
}

void UVexKitFunctionLibrary::Insert_0T4IT4(FVexKit_Void& Result, TArray<FMatrix>& Array, int64& Index, TArray<FMatrix>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Values, Index);
}

void UVexKitFunctionLibrary::IsValidIndex_IT4I(int64& Result, TArray<FMatrix>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.IsValidIndex(Index);
}

void UVexKitFunctionLibrary::Len_IT4(int64& Result, TArray<FMatrix>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Num();
}

void UVexKitFunctionLibrary::Pop_4T4(FMatrix& Result, TArray<FMatrix>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Pop();
}

void UVexKitFunctionLibrary::Push_0T44(FVexKit_Void& Result, TArray<FMatrix>& Array, FMatrix& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Push_0T4T4(FVexKit_Void& Result, TArray<FMatrix>& Array, TArray<FMatrix>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::RemoveIndex_4T4I(FMatrix& Result, TArray<FMatrix>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array[Index];
	Array.RemoveAt(Index);
}

void UVexKitFunctionLibrary::RemoveValue_IT44(int64& Result, TArray<FMatrix>& Array, FMatrix& Value, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.RemoveSingle(Value);
}

void UVexKitFunctionLibrary::Resize_0T4I(FVexKit_Void& Result, TArray<FMatrix>& Array, int64& Size, FVexKit_VexContextInstance& VexContext)
{
	Array.SetNum(Size);
}

void UVexKitFunctionLibrary::Resize_0T4I4(FVexKit_Void& Result, TArray<FMatrix>& Array, int64& Size, FMatrix& Val, FVexKit_VexContextInstance& VexContext)
{
	int32 Num = Array.Num();
	Array.SetNum(Size);
	for (int32 I = Num, N = Size; I < N; I++) { Array[I] = Val; };
}

void UVexKitFunctionLibrary::Reverse_T4T4(TArray<FMatrix>& Result, TArray<FMatrix>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array;
	Algo::Reverse(Result);
}

void UVexKitFunctionLibrary::Slice_T4T4II(TArray<FMatrix>& Result, TArray<FMatrix>& Array, int64& Start, int64& End, FVexKit_VexContextInstance& VexContext)
{
	static int64 Step = 1;
	Slice_T4T4III(Result, Array, Start, End, Step, VexContext);
}

void UVexKitFunctionLibrary::Slice_T4T4III(TArray<FMatrix>& Result, TArray<FMatrix>& Array, int64& Start, int64& End, int64& Step, FVexKit_VexContextInstance& VexContext)
{
	if (Step == 0)
	{
		Result.Reset();
		return;
	};
	int64 Num = Array.Num();
	int64 MyStart = Start < 0 ? FMath::Max(Num - Start, 0) : FMath::Min(Start, Num);
	int64 MyEnd = End < 0 ? FMath::Max(Num - End, 0) : FMath::Min(End, Num);
	if (Step < 0) { ::Swap(MyStart, MyEnd); };
	for (int32 I = Start, N = End; I < N; I += Step)
	{
		Result.Add(Array[I]);
	}
}

void UVexKitFunctionLibrary::Append_0TDD(FVexKit_Void& Result, TArray<FVexKit_Dict>& Array, FVexKit_Dict& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Append_0TDTD(FVexKit_Void& Result, TArray<FVexKit_Dict>& Array, TArray<FVexKit_Dict>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::Insert_0TDID(FVexKit_Void& Result, TArray<FVexKit_Dict>& Array, int64& Index, FVexKit_Dict& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Value, Index);
}

void UVexKitFunctionLibrary::Insert_0TDITD(FVexKit_Void& Result, TArray<FVexKit_Dict>& Array, int64& Index, TArray<FVexKit_Dict>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Insert(Values, Index);
}

void UVexKitFunctionLibrary::IsValidIndex_ITDI(int64& Result, TArray<FVexKit_Dict>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.IsValidIndex(Index);
}

void UVexKitFunctionLibrary::Len_ITD(int64& Result, TArray<FVexKit_Dict>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Num();
}

void UVexKitFunctionLibrary::Pop_DTD(FVexKit_Dict& Result, TArray<FVexKit_Dict>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.Pop();
}

void UVexKitFunctionLibrary::Push_0TDD(FVexKit_Void& Result, TArray<FVexKit_Dict>& Array, FVexKit_Dict& Value, FVexKit_VexContextInstance& VexContext)
{
	Array.Add(Value);
}

void UVexKitFunctionLibrary::Push_0TDTD(FVexKit_Void& Result, TArray<FVexKit_Dict>& Array, TArray<FVexKit_Dict>& Values, FVexKit_VexContextInstance& VexContext)
{
	Array.Append(Values);
}

void UVexKitFunctionLibrary::RemoveIndex_DTDI(FVexKit_Dict& Result, TArray<FVexKit_Dict>& Array, int64& Index, FVexKit_VexContextInstance& VexContext)
{
	Result = Array[Index];
	Array.RemoveAt(Index);
}

void UVexKitFunctionLibrary::RemoveValue_ITDD(int64& Result, TArray<FVexKit_Dict>& Array, FVexKit_Dict& Value, FVexKit_VexContextInstance& VexContext)
{
	Result = Array.RemoveSingle(Value);
}

void UVexKitFunctionLibrary::Resize_0TDI(FVexKit_Void& Result, TArray<FVexKit_Dict>& Array, int64& Size, FVexKit_VexContextInstance& VexContext)
{
	Array.SetNum(Size);
}

void UVexKitFunctionLibrary::Resize_0TDID(FVexKit_Void& Result, TArray<FVexKit_Dict>& Array, int64& Size, FVexKit_Dict& Val, FVexKit_VexContextInstance& VexContext)
{
	int32 Num = Array.Num();
	Array.SetNum(Size);
	for (int32 I = Num, N = Size; I < N; I++) { Array[I] = Val; };
}

void UVexKitFunctionLibrary::Reverse_TDTD(TArray<FVexKit_Dict>& Result, TArray<FVexKit_Dict>& Array, FVexKit_VexContextInstance& VexContext)
{
	Result = Array;
	Algo::Reverse(Result);
}

void UVexKitFunctionLibrary::Slice_TDTDII(TArray<FVexKit_Dict>& Result, TArray<FVexKit_Dict>& Array, int64& Start, int64& End, FVexKit_VexContextInstance& VexContext)
{
	static int64 Step = 1;
	Slice_TDTDIII(Result, Array, Start, End, Step, VexContext);
}

void UVexKitFunctionLibrary::Slice_TDTDIII(TArray<FVexKit_Dict>& Result, TArray<FVexKit_Dict>& Array, int64& Start, int64& End, int64& Step, FVexKit_VexContextInstance& VexContext)
{
	if (Step == 0)
	{
		Result.Reset();
		return;
	};
	int64 Num = Array.Num();
	int64 MyStart = Start < 0 ? FMath::Max(Num - Start, 0) : FMath::Min(Start, Num);
	int64 MyEnd = End < 0 ? FMath::Max(Num - End, 0) : FMath::Min(End, Num);
	if (Step < 0) { ::Swap(MyStart, MyEnd); };
	for (int32 I = Start, N = End; I < N; I += Step)
	{
		Result.Add(Array[I]);
	}
}

void UVexKitFunctionLibrary::NPoints_II(int64& Result, int64& Geometry, FVexKit_VexContextInstance& VexContext)
{
	Result = 0;
	FVexKit_GeoInput& GeoInput = VexContext.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return;
	
	Result = GeoInput.Inputs[Geometry].GetNumPoint();
	
}

void UVexKitFunctionLibrary::NPrimitives_II(int64& Result, int64& Geometry, FVexKit_VexContextInstance& VexContext)
{
	Result = 0;
    FVexKit_GeoInput& GeoInput = VexContext.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return;
    
    Result = GeoInput.Inputs[Geometry].GetNumPrim();
    
}

void UVexKitFunctionLibrary::NVertices_II(int64& Result, int64& Geometry, FVexKit_VexContextInstance& VexContext)
{
	Result = 0;
	FVexKit_GeoInput& GeoInput = VexContext.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return;
	
	Result = GeoInput.Inputs[Geometry].GetNumVertex();
	
}

void UVexKitFunctionLibrary::PointPrims_TIII(TArray<int64>& Result, int64& Geometry, int64& PtNum, FVexKit_VexContextInstance& VexContext)
{
	Result.Reset();
	FVexKit_GeoInput& GeoInput = VexContext.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& PointIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::POINT).IndexToOffset;
	auto& PrimOffsetToIndex = TargetGeo.Indices.Get(EVexKit_AttribOwner::PRIMITIVE).OffsetToIndex;
	if(PtNum >= PointIndexToOffset.Num()) return;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 PointOffset = PointIndexToOffset[PtNum];
	const int64 PointToVertexOffset = Topology.PointToVertex[PointOffset];
	if(PointToVertexOffset == VexKit_INDEX_NONE_64) return;
	
	int64 VertexOffsetCurrent = PointToVertexOffset;
	do
	{
		const int64 VertexToPrimOffset = Topology.VertexToPrimitive[VertexOffsetCurrent];
		if(VertexToPrimOffset != VexKit_INDEX_NONE_64)
		{
			int64 PrimIndex = PrimOffsetToIndex[VertexToPrimOffset];
			Result.AddUnique(PrimIndex);
		};
		VertexOffsetCurrent = Topology.VertexToVertexNext[VertexOffsetCurrent];
	}
	while(VertexOffsetCurrent != PointToVertexOffset);
}

void UVexKitFunctionLibrary::PointVertex_III(int64& Result, int64& Geometry, int64& PtNum, FVexKit_VexContextInstance& VexContext)
{
	Result = VexKit_INDEX_NONE_64;
	FVexKit_GeoInput& GeoInput = VexContext.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& PointIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::POINT).IndexToOffset;
	auto& VertexOffsetToIndex = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).OffsetToIndex;
	if(PtNum >= PointIndexToOffset.Num()) return;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 PointOffset = PointIndexToOffset[PtNum];
	const int64 PointToVertexOffset = Topology.PointToVertex[PointOffset];
	if(PointToVertexOffset == VexKit_INDEX_NONE_64) return;
	
	const int64 VertexIndex = VertexOffsetToIndex[PointToVertexOffset];
	Result = VertexIndex;
}

void UVexKitFunctionLibrary::PointVertices_TIII(TArray<int64>& Result, int64& Geometry, int64& PtNum, FVexKit_VexContextInstance& VexContext)
{
	Result.Reset();
	FVexKit_GeoInput& GeoInput = VexContext.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& PointIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::POINT).IndexToOffset;
	auto& VertexOffsetToIndex = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).OffsetToIndex;
	if(PtNum >= PointIndexToOffset.Num()) return;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 PointOffset = PointIndexToOffset[PtNum];
	const int64 PointToVertexOffset = Topology.PointToVertex[PointOffset];
	if(PointToVertexOffset == VexKit_INDEX_NONE_64) return;
	
	int64 VertexOffsetCurrent = PointToVertexOffset;
	do
	{
		const int64 VertexIndex = VertexOffsetToIndex[VertexOffsetCurrent];
		Result.Push(VertexIndex);
		VertexOffsetCurrent = Topology.VertexToVertexNext[VertexOffsetCurrent];
	}
	while(VertexOffsetCurrent != PointToVertexOffset);
}

void UVexKitFunctionLibrary::PrimPoint_IIII(int64& Result, int64& Geometry, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	Result = VexKit_INDEX_NONE_64;
	FVexKit_GeoInput& GeoInput = VexContext.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& PrimIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::PRIMITIVE).IndexToOffset;
	auto& PointOffsetToIndex = TargetGeo.Indices.Get(EVexKit_AttribOwner::POINT).OffsetToIndex;
	if(PrimNum >= PrimIndexToOffset.Num()) return;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 PrimOffset = PrimIndexToOffset[PrimNum];
	const int64 PrimToVertexOffset = Topology.PrimitiveToVertex[PrimOffset];
	if(PrimToVertexOffset == VexKit_INDEX_NONE_64) return;

	int64 VertexOffsetCurrent = PrimToVertexOffset;
	for(int64 I = 0; I < VertexNum; I++)
	{
		VertexOffsetCurrent = Topology.VertexToHedgeNext[VertexOffsetCurrent];
	}

	const int64 PointOffset = Topology.VertexToPoint[VertexOffsetCurrent];
	const int64 PointIndex = PointOffsetToIndex[PointOffset];
	Result = PointIndex;
}

void UVexKitFunctionLibrary::PrimPoints_TIII(TArray<int64>& Result, int64& Geometry, int64& PrimNum, FVexKit_VexContextInstance& VexContext)
{
	Result.Reset();
	FVexKit_GeoInput& GeoInput = VexContext.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& PrimIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::PRIMITIVE).IndexToOffset;
	auto& PointOffsetToIndex = TargetGeo.Indices.Get(EVexKit_AttribOwner::POINT).OffsetToIndex;
	if(PrimNum >= PrimIndexToOffset.Num()) return;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 PrimOffset = PrimIndexToOffset[PrimNum];
	const int64 PrimToVertexOffset = Topology.PrimitiveToVertex[PrimOffset];
	if(PrimToVertexOffset == VexKit_INDEX_NONE_64) return;

	int64 VertexOffsetCurrent = PrimToVertexOffset;
	do
	{
		const int64 PointOffset = Topology.VertexToPoint[VertexOffsetCurrent];
		const int64 PointIndex = PointOffsetToIndex[PointOffset];
		Result.Push(PointIndex);	
		VertexOffsetCurrent = Topology.VertexToHedgeNext[VertexOffsetCurrent];
	}while(VertexOffsetCurrent != PrimToVertexOffset);
}

void UVexKitFunctionLibrary::PrimVertex_IIII(int64& Result, int64& Geometry, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	Result = VexKit_INDEX_NONE_64;
	FVexKit_GeoInput& GeoInput = VexContext.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& PrimIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::PRIMITIVE).IndexToOffset;
	auto& VertexOffsetToIndex = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).OffsetToIndex;
	if(PrimNum >= PrimIndexToOffset.Num()) return;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 PrimOffset = PrimIndexToOffset[PrimNum];
	const int64 PrimToVertexOffset = Topology.PrimitiveToVertex[PrimOffset];
	if(PrimToVertexOffset == VexKit_INDEX_NONE_64) return;

	int64 VertexOffsetCurrent = PrimToVertexOffset;
	for(int64 I = 0; I < VertexNum; I++)
	{
		VertexOffsetCurrent = Topology.VertexToHedgeNext[VertexOffsetCurrent];
	}
	
	const int64 VertexIndex = VertexOffsetToIndex[VertexOffsetCurrent];
	Result = VertexIndex;
}

void UVexKitFunctionLibrary::PrimVertexCount_III(int64& Result, int64& Geometry, int64& PrimNum, FVexKit_VexContextInstance& VexContext)
{
	Result = 0;
	FVexKit_GeoInput& GeoInput = VexContext.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& PrimIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::PRIMITIVE).IndexToOffset;
	if(PrimNum >= PrimIndexToOffset.Num()) return;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 PrimOffset = PrimIndexToOffset[PrimNum];
	const int64 PrimToVertexOffset = Topology.PrimitiveToVertex[PrimOffset];
	if(PrimToVertexOffset == VexKit_INDEX_NONE_64) return;

	int64 VertexOffsetCurrent = PrimToVertexOffset;
	do
	{
		Result++;
		VertexOffsetCurrent = Topology.VertexToHedgeNext[VertexOffsetCurrent];
	}while(VertexOffsetCurrent != PrimToVertexOffset);
}

void UVexKitFunctionLibrary::PrimVertices_TIII(TArray<int64>& Result, int64& Geometry, int64& PrimNum, FVexKit_VexContextInstance& VexContext)
{
	Result.Reset();
	FVexKit_GeoInput& GeoInput = VexContext.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& PrimIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::PRIMITIVE).IndexToOffset;
	auto& VertexOffsetToIndex = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).OffsetToIndex;
	if(PrimNum >= PrimIndexToOffset.Num()) return;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 PrimOffset = PrimIndexToOffset[PrimNum];
	const int64 PrimToVertexOffset = Topology.PrimitiveToVertex[PrimOffset];
	if(PrimToVertexOffset == VexKit_INDEX_NONE_64) return;

	int64 VertexOffsetCurrent = PrimToVertexOffset;
	do
	{
		const int64 VertexIndex = VertexOffsetToIndex[VertexOffsetCurrent];
		Result.Push(VertexIndex);	
		VertexOffsetCurrent = Topology.VertexToHedgeNext[VertexOffsetCurrent];
	}while(VertexOffsetCurrent != PrimToVertexOffset);
}

void UVexKitFunctionLibrary::VertexIndex_IIII(int64& Result, int64& Geometry, int64& PrimNum, int64& VertexNum, FVexKit_VexContextInstance& VexContext)
{
	PrimVertex_IIII(Result, Geometry, PrimNum, VertexNum, VexContext);
}

void UVexKitFunctionLibrary::VertexPoint_III(int64& Result, int64& Geometry, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	Result = VexKit_INDEX_NONE_64;
	FVexKit_GeoInput& GeoInput = VexContext.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& VertexIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).IndexToOffset;
	auto& PointOffsetToIndex = TargetGeo.Indices.Get(EVexKit_AttribOwner::POINT).OffsetToIndex;
	if(LinearVertexIndex >= VertexIndexToOffset.Num()) return;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 VertexOffset = VertexIndexToOffset[LinearVertexIndex];
	const int64 PointOffset = Topology.VertexToPoint[VertexOffset];
	if(PointOffset == VexKit_INDEX_NONE_64) return;
	
	const int64 PointIndex = PointOffsetToIndex[PointOffset];
	Result = PointIndex;
}

void UVexKitFunctionLibrary::VertexPrim_III(int64& Result, int64& Geometry, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	Result = VexKit_INDEX_NONE_64;
	FVexKit_GeoInput& GeoInput = VexContext.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& VertexIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).IndexToOffset;
	auto& PrimOffsetToIndex = TargetGeo.Indices.Get(EVexKit_AttribOwner::PRIMITIVE).OffsetToIndex;
	if(LinearVertexIndex >= VertexIndexToOffset.Num()) return;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 VertexOffset = VertexIndexToOffset[LinearVertexIndex];
	const int64 PrimOffset = Topology.VertexToPrimitive[VertexOffset];
	if(PrimOffset == VexKit_INDEX_NONE_64) return;
	
	const int64 PrimIndex = PrimOffsetToIndex[PrimOffset];
	Result = PrimIndex;
}

void UVexKitFunctionLibrary::VertexPrimIndex_III(int64& Result, int64& Geometry, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	Result = VexKit_INDEX_NONE_64;
	FVexKit_GeoInput& GeoInput = VexContext.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& VertexIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).IndexToOffset;
	if(LinearVertexIndex >= VertexIndexToOffset.Num()) return;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 VertexOffset = VertexIndexToOffset[LinearVertexIndex];
	const int64 PrimOffset = Topology.VertexToPrimitive[VertexOffset];
	if(PrimOffset == VexKit_INDEX_NONE_64) return;
	
	Result = 0;
	const int64 PrimToVertexOffset = Topology.PrimitiveToVertex[PrimOffset];
	int64 VertexOffsetCurrent = PrimToVertexOffset;
	do
	{
		if(VertexOffsetCurrent == VertexOffset) { break; };
		Result++;
		VertexOffsetCurrent = Topology.VertexToHedgeNext[VertexOffsetCurrent];
	}while(VertexOffsetCurrent != PrimToVertexOffset);
}

void UVexKitFunctionLibrary::VertexNext_III(int64& Result, int64& Geometry, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	Result = VexKit_INDEX_NONE_64;
	FVexKit_GeoInput& GeoInput = VexContext.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& VertexIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).IndexToOffset;
	FVexKit_ATITopology& VertexOffsetToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).OffsetToIndex;
	if(LinearVertexIndex >= VertexIndexToOffset.Num()) return;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 VertexOffset = VertexIndexToOffset[LinearVertexIndex];
	const int64 VertexNextOffset = Topology.VertexToVertexNext[VertexOffset];
	const int64 VertexNextIndex = VertexOffsetToOffset[VertexNextOffset];
	Result = VertexNextIndex;
}

void UVexKitFunctionLibrary::VertexPrev_III(int64& Result, int64& Geometry, int64& LinearVertexIndex, FVexKit_VexContextInstance& VexContext)
{
	Result = VexKit_INDEX_NONE_64;
	FVexKit_GeoInput& GeoInput = VexContext.Owner->GeoInput;
	if(GeoInput.Inputs.Num() <= Geometry) return;
	
	auto& TargetGeo = GeoInput.Inputs[Geometry];
	FVexKit_ATITopology& VertexIndexToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).IndexToOffset;
	FVexKit_ATITopology& VertexOffsetToOffset = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).OffsetToIndex;
	if(LinearVertexIndex >= VertexIndexToOffset.Num()) return;
	
	FVexKit_Topology& Topology = TargetGeo.Topology;
	const int64 VertexOffset = VertexIndexToOffset[LinearVertexIndex];
	const int64 VertexPrevOffset = Topology.VertexToVertexPrev[VertexOffset];
	const int64 VertexPrevIndex = VertexOffsetToOffset[VertexPrevOffset];
	Result = VertexPrevIndex;
}

void UVexKitFunctionLibrary::CH_SS(FString& Result, FString& Channel, FVexKit_VexContextInstance& VexContext)
{
	CH<>(Result, Channel, VexContext);
}

void UVexKitFunctionLibrary::CHI_IS(int64& Result, FString& Channel, FVexKit_VexContextInstance& VexContext)
{
	CH<>(Result, Channel, VexContext);
}

void UVexKitFunctionLibrary::CHF_FS(double& Result, FString& Channel, FVexKit_VexContextInstance& VexContext)
{
	CH<>(Result, Channel, VexContext);
}

void UVexKitFunctionLibrary::CHS_SS(FString& Result, FString& Channel, FVexKit_VexContextInstance& VexContext)
{
	CH<>(Result, Channel, VexContext);
}

void UVexKitFunctionLibrary::CHU_US(FVector2D& Result, FString& Channel, FVexKit_VexContextInstance& VexContext)
{
	CH<>(Result, Channel, VexContext);
}

void UVexKitFunctionLibrary::CHV_VS(FVector& Result, FString& Channel, FVexKit_VexContextInstance& VexContext)
{
	CH<>(Result, Channel, VexContext);
}

void UVexKitFunctionLibrary::CHP_PS(FVector4& Result, FString& Channel, FVexKit_VexContextInstance& VexContext)
{
	CH<>(Result, Channel, VexContext);
}

void UVexKitFunctionLibrary::CH2_2S(FVexKit_Mat2& Result, FString& Channel, FVexKit_VexContextInstance& VexContext)
{
	CH<>(Result, Channel, VexContext);
}

void UVexKitFunctionLibrary::CH3_3S(FVexKit_Mat3& Result, FString& Channel, FVexKit_VexContextInstance& VexContext)
{
	CH<>(Result, Channel, VexContext);
}

void UVexKitFunctionLibrary::CH4_4S(FMatrix& Result, FString& Channel, FVexKit_VexContextInstance& VexContext)
{
	CH<>(Result, Channel, VexContext);
}

template <typename T>
void UVexKitFunctionLibrary::CH(T& Result, FString& Channel, FVexKit_VexContextInstance& VexContext)
{
	const FVexKit_TypeTermBase& TypeTermBase = VexKit_Static::TypeTermBase::Get<T>();
	FVexKit_TypeTerm TypeTerm(Channel, TypeTermBase.Type, TypeTermBase.bArray);
	for (FVexKit_Variable& ChannelVariable : VexContext.Owner->ChannelVariables.Variables)
	{
		if(ChannelVariable.TypeTerm == TypeTerm)
		{
			Result = *reinterpret_cast<T*>(ChannelVariable.Mem());
		}
	}
}


void UVexKitFunctionLibrary::Set_UFF(FVector2D& Result, double& V1, double& V2, FVexKit_VexContextInstance& VexContext)
{
	Result = FVector2D(V1,V2);
}

void UVexKitFunctionLibrary::Set_VFFF(FVector& Result, double& V1, double& V2, double& V3, FVexKit_VexContextInstance& VexContext)
{
	Result = FVector(V1,V2, V3);
}

void UVexKitFunctionLibrary::Set_PFFFF(FVector4& Result, double& V1, double& V2, double& V3, double& V4, FVexKit_VexContextInstance& VexContext)
{
	Result = FVector4(V1,V2, V3, V4);
}

void UVexKitFunctionLibrary::RemoveAttrib(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, FVexKit_VexContextInstance& VexContext)
{
	const EVexKit_AttribOwner* AttribOwner = VexKit_Static::AttribClassToAttribOwnerMap.Find(AttribClass);
	if(AttribOwner == nullptr) { Result = VexKit_INDEX_NONE_64; return; };
	const FName AttribName = FName(Name);
	VexContext.GeoCommandQueue.AttribRemoval[static_cast<uint8>(*AttribOwner)].Names.AddUnique(AttribName);
}

template <typename T>
void UVexKitFunctionLibrary::AddAttrib(int64& Result, int64& GeoHandle, FString& AttribClass, FString& Name, T& DefValue, FVexKit_VexContextInstance& VexContext)
{
	const EVexKit_AttribOwner* AttribOwner = VexKit_Static::AttribClassToAttribOwnerMap.Find(AttribClass);
	if(AttribOwner == nullptr) { Result = VexKit_INDEX_NONE_64; return; };
	const FVexKit_TypeTermBase& TypeTermBase = VexKit_Static::TypeTermBase::Get<T>();
	
	const FVexKit_AttribEditId AttribEditId{.AttribOwner = *AttribOwner, .Name = FName(Name) };
	int32 AttribEditIndex;
	if(!VexContext.GeoCommandQueue.AttribEditIndexMap.Contains(AttribEditId))
	{
		AttribEditIndex = VexContext.GeoCommandQueue.AttribEdit.AddDefaulted();
		VexContext.GeoCommandQueue.AttribEditIndexMap.Add(AttribEditId, AttribEditIndex);
	}
	else
	{
		AttribEditIndex = VexContext.GeoCommandQueue.AttribEditIndexMap[AttribEditId];
	}
	
	FVexKit_GeoAttribEdit& NewGeoAttribEdit = VexContext.GeoCommandQueue.AttribEdit[AttribEditIndex];
	NewGeoAttribEdit.TypeTermBase = TypeTermBase;
	NewGeoAttribEdit.AttribEditId = AttribEditId;
	NewGeoAttribEdit.bDoCreate = true;
	const UScriptStruct* ScriptStruct = VexKit_Static::GetTypeTermBaseToScriptStructMap()[TypeTermBase].ScriptStruct;
	FInstancedStruct InstancedStruct;
	InitInstancedStructFromValue_Library(ScriptStruct, DefValue, InstancedStruct);
	NewGeoAttribEdit.DefaultValue = MoveTemp(InstancedStruct);
	NewGeoAttribEdit.CmdList = {};

	Result = GeoHandle;
}

template <typename T>
void UVexKitFunctionLibrary::SetAttrib(int64& Result, int64& GeoHandle, FString& AttribClass, FString& AttributeName, int64& ElementNum, int64& VertexNum, T& Value, FString& Mode, FVexKit_VexContextInstance& VexContext)
{
	const EVexKit_AttribOwner* AttribOwner = VexKit_Static::AttribClassToAttribOwnerMap.Find(AttribClass);
	if(AttribOwner == nullptr) { Result = VexKit_INDEX_NONE_64; return; };
	const EVexKit_GeoMode* GeoMode = VexKit_Static::MoveToGeoModeMap.Find(Mode);
	if(GeoMode == nullptr) { Result = VexKit_INDEX_NONE_64; return; };
	const FVexKit_AttribEditId AttribEditId{.AttribOwner = *AttribOwner, .Name = FName(AttributeName) };
	int32 AttribEditIndex;
	const FVexKit_TypeTermBase& TypeTermBase = VexKit_Static::TypeTermBase::Get<T>();

	const UScriptStruct* ScriptStruct = VexKit_Static::GetTypeTermBaseToScriptStructMap()[TypeTermBase].ScriptStruct;
	if(!VexContext.GeoCommandQueue.AttribEditIndexMap.Contains(AttribEditId))
	{
		FVexKit_GeoAttribEdit NewGeoAttribEdit;
		NewGeoAttribEdit.TypeTermBase = TypeTermBase;
		NewGeoAttribEdit.AttribEditId = AttribEditId;
		NewGeoAttribEdit.bDoCreate = true;
		FInstancedStruct InstancedStruct;
		InstancedStruct.InitializeAs(ScriptStruct, nullptr);
		NewGeoAttribEdit.DefaultValue = MoveTemp(InstancedStruct);
		NewGeoAttribEdit.CmdList = {};
		AttribEditIndex = VexContext.GeoCommandQueue.AttribEdit.Add(MoveTemp(NewGeoAttribEdit));
		VexContext.GeoCommandQueue.AttribEditIndexMap.Add(AttribEditId, AttribEditIndex);
	}
	else
	{
		AttribEditIndex = VexContext.GeoCommandQueue.AttribEditIndexMap[AttribEditId];	
	}
	
	FVexKit_GeoAttribEdit& GeoAttribEdit = VexContext.GeoCommandQueue.AttribEdit[AttribEditIndex];
	
	if(GeoAttribEdit.TypeTermBase != TypeTermBase) { Result = VexKit_INDEX_NONE_64; return; };
	
	FVexKit_DataCommandAttribEdit DataCommandAttribEdit;
	DataCommandAttribEdit.ObjId = ElementNum;
	DataCommandAttribEdit.SecId = VertexNum;
	DataCommandAttribEdit.Mode = *GeoMode;
	FInstancedStruct InstancedStruct;
	InitInstancedStructFromValue_Library(ScriptStruct, Value, InstancedStruct);
	DataCommandAttribEdit.Data = MoveTemp(InstancedStruct);
	GeoAttribEdit.CmdList.Add(MoveTemp(DataCommandAttribEdit));

	Result = GeoHandle;
}

template <typename T>
void UVexKitFunctionLibrary::GetAttrib(T& Result, int64& Geometry, FString& AttribClass, FString& Name, int64& ElementNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	const EVexKit_AttribOwner* AttribOwner = VexKit_Static::AttribClassToAttribOwnerMap.Find(AttribClass);
	if(AttribOwner == nullptr) { Success = false; return; };
	const FVexKit_TypeTermBase& TypeTermBase = VexKit_Static::TypeTermBase::Get<T>();

	TArray<FVexKit_Geo>& InputGeos = VexContext.Owner->GeoInput.Inputs;
	if(InputGeos.Num() <= Geometry) { Success = false; return; };
	FVexKit_Geo& TargetGeo = InputGeos[Geometry];

	auto& [IndexToOffset, OffsetToIndex] = TargetGeo.Indices.Get(*AttribOwner);
	if(IndexToOffset.Num() <= ElementNum) { Success = false; return; };

	const FName AttribName = FName(Name);
	FVexKit_Attribute* Attribute = TargetGeo.GetAttrib(*AttribOwner, AttribName);
	if(Attribute == nullptr) { Success = false; return; };
	if(Attribute->TypeTermBase != TypeTermBase) { Success = false; return; };

	const int64& Offset = IndexToOffset[ElementNum];
	Result = (*Attribute)[Offset].GetMutableRef<T>();
	Success = true;
}

template <typename T>
void UVexKitFunctionLibrary::GetVertexAttrib(T& Result, int64& Geometry, FString& Name, int64& PrimNum, int64& VertexNum, int64& Success, FVexKit_VexContextInstance& VexContext)
{
	TArray<FVexKit_Geo>& InputGeos = VexContext.Owner->GeoInput.Inputs;
	if(InputGeos.Num() <= Geometry) { Success = false; return; };
	FVexKit_Geo& TargetGeo = InputGeos[Geometry];
	int64 OutVertexOffset = VexKit_INDEX_NONE_64;
	FVexKit_VexContext::PickVertexOffset(TargetGeo, VertexNum, PrimNum, VexContext, OutVertexOffset);
	int64 LinearVertexIndex = TargetGeo.Indices.Get(EVexKit_AttribOwner::VERTEX).OffsetToIndex[OutVertexOffset];
	static FString AttribClass = TEXT("vertex");
	GetAttrib(Result, Geometry, AttribClass, Name, LinearVertexIndex, Success, VexContext);
}

UE_ENABLE_OPTIMIZATION
