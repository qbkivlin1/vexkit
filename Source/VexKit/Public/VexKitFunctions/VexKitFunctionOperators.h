// Copyright VexKit. All Rights Reserved.
#pragma once

#include "VexKitFunctionTypes.h"

// ============================================================================
// 纯模板运算符实现 - 使用 if constexpr 处理不同类型
// ============================================================================

// 二元运算符模板
template<typename TRet, typename TLhs, typename TRhs>
struct TVexOp {
	// 算术运算
	static void Add(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& Lhs = *static_cast<TLhs*>(Args[1]);
		const auto& Rhs = *static_cast<TRhs*>(Args[2]);
		
		if constexpr (std::is_same_v<TLhs, FString> || std::is_same_v<TRhs, FString>) {
			Ret = Lhs + Rhs;
		} else if constexpr (std::is_same_v<TLhs, FVector> && std::is_arithmetic_v<std::decay_t<TRhs>>) {
			Ret = Lhs + FVector(static_cast<double>(Rhs));
		} else if constexpr (std::is_arithmetic_v<std::decay_t<TLhs>> && std::is_same_v<TRhs, FVector>) {
			Ret = FVector(static_cast<double>(Lhs)) + Rhs;
		} else {
			Ret = Lhs + Rhs;
		}
	}
	
	static void Sub(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& Lhs = *static_cast<TLhs*>(Args[1]);
		const auto& Rhs = *static_cast<TRhs*>(Args[2]);
		Ret = Lhs - Rhs;
	}
	
	static void Mul(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& Lhs = *static_cast<TLhs*>(Args[1]);
		const auto& Rhs = *static_cast<TRhs*>(Args[2]);
		
		if constexpr (std::is_same_v<TLhs, FVector> && std::is_arithmetic_v<std::decay_t<TRhs>>) {
			Ret = Lhs * static_cast<double>(Rhs);
		} else if constexpr (std::is_arithmetic_v<std::decay_t<TLhs>> && std::is_same_v<TRhs, FVector>) {
			Ret = Rhs * static_cast<double>(Lhs);
		} else if constexpr (std::is_same_v<TLhs, FVector2D> && std::is_arithmetic_v<std::decay_t<TRhs>>) {
			Ret = Lhs * static_cast<double>(Rhs);
		} else if constexpr (std::is_arithmetic_v<std::decay_t<TLhs>> && std::is_same_v<TRhs, FVector2D>) {
			Ret = Rhs * static_cast<double>(Lhs);
		} else if constexpr (std::is_same_v<TLhs, FVector4> && std::is_arithmetic_v<std::decay_t<TRhs>>) {
			Ret = Lhs * static_cast<double>(Rhs);
		} else if constexpr (std::is_arithmetic_v<std::decay_t<TLhs>> && std::is_same_v<TRhs, FVector4>) {
			Ret = Rhs * static_cast<double>(Lhs);
		} else if constexpr ((std::is_same_v<TLhs, FVexKit_Mat2> || std::is_same_v<TLhs, FVexKit_Mat3> || std::is_same_v<TLhs, FVexKit_Mat4>) && std::is_arithmetic_v<std::decay_t<TRhs>>) {
			Ret = Lhs * static_cast<double>(Rhs);
		} else if constexpr (std::is_arithmetic_v<std::decay_t<TLhs>> && (std::is_same_v<TRhs, FVexKit_Mat2> || std::is_same_v<TRhs, FVexKit_Mat3> || std::is_same_v<TRhs, FVexKit_Mat4>)) {
			Ret = Rhs * static_cast<double>(Lhs);
		} else {
			Ret = Lhs * Rhs;
		}
	}
	
	static void Div(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& Lhs = *static_cast<TLhs*>(Args[1]);
		const auto& Rhs = *static_cast<TRhs*>(Args[2]);
		
		if constexpr ((std::is_same_v<TLhs, FVexKit_Mat2> || std::is_same_v<TLhs, FVexKit_Mat3> || std::is_same_v<TLhs, FVexKit_Mat4>) && std::is_arithmetic_v<std::decay_t<TRhs>>) {
			Ret = (Rhs != 0) ? Lhs / static_cast<double>(Rhs) : Lhs;
		} else if constexpr (std::is_same_v<TLhs, FVector> && std::is_arithmetic_v<std::decay_t<TRhs>>) {
			Ret = (Rhs != 0) ? Lhs / static_cast<double>(Rhs) : FVector::ZeroVector;
		} else if constexpr (std::is_integral_v<TRhs>) {
			Ret = (Rhs != 0) ? Lhs / Rhs : TRet{};
		} else if constexpr (std::is_floating_point_v<TRhs>) {
			Ret = (Rhs != 0.0) ? Lhs / Rhs : TRet{};
		} else {
			Ret = Lhs / Rhs;
		}
	}
	
	static void Mod(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& Lhs = *static_cast<TLhs*>(Args[1]);
		const auto& Rhs = *static_cast<TRhs*>(Args[2]);
		
		if constexpr (std::is_integral_v<TLhs> && std::is_integral_v<TRhs>) {
			Ret = (Rhs != 0) ? Lhs % Rhs : TRet{};
		} else if constexpr (std::is_floating_point_v<TLhs> || std::is_floating_point_v<TRhs>) {
			Ret = FMath::Fmod(static_cast<double>(Lhs), static_cast<double>(Rhs));
		}
	}
	
	// 比较运算
	static void Equal(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& Lhs = *static_cast<TLhs*>(Args[1]);
		const auto& Rhs = *static_cast<TRhs*>(Args[2]);
		Ret = (Lhs == Rhs) ? 1 : 0;
	}
	
	static void NotEqual(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& Lhs = *static_cast<TLhs*>(Args[1]);
		const auto& Rhs = *static_cast<TRhs*>(Args[2]);
		Ret = (Lhs != Rhs) ? 1 : 0;
	}
	
	static void Greater(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& Lhs = *static_cast<TLhs*>(Args[1]);
		const auto& Rhs = *static_cast<TRhs*>(Args[2]);
		Ret = (Lhs > Rhs) ? 1 : 0;
	}
	
	static void GreaterEqual(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& Lhs = *static_cast<TLhs*>(Args[1]);
		const auto& Rhs = *static_cast<TRhs*>(Args[2]);
		Ret = (Lhs >= Rhs) ? 1 : 0;
	}
	
	static void Less(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& Lhs = *static_cast<TLhs*>(Args[1]);
		const auto& Rhs = *static_cast<TRhs*>(Args[2]);
		Ret = (Lhs < Rhs) ? 1 : 0;
	}
	
	static void LessEqual(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& Lhs = *static_cast<TLhs*>(Args[1]);
		const auto& Rhs = *static_cast<TRhs*>(Args[2]);
		Ret = (Lhs <= Rhs) ? 1 : 0;
	}
	
	// 位运算 (仅整数)
	static void BitAnd(TArray<void*>& Args) {
		if constexpr (std::is_integral_v<TLhs> && std::is_integral_v<TRhs>) {
			auto& Ret = *static_cast<TRet*>(Args[0]);
			const auto& Lhs = *static_cast<TLhs*>(Args[1]);
			const auto& Rhs = *static_cast<TRhs*>(Args[2]);
			Ret = Lhs & Rhs;
		}
	}
	
	static void BitOr(TArray<void*>& Args) {
		if constexpr (std::is_integral_v<TLhs> && std::is_integral_v<TRhs>) {
			auto& Ret = *static_cast<TRet*>(Args[0]);
			const auto& Lhs = *static_cast<TLhs*>(Args[1]);
			const auto& Rhs = *static_cast<TRhs*>(Args[2]);
			Ret = Lhs | Rhs;
		}
	}
	
	static void BitXor(TArray<void*>& Args) {
		if constexpr (std::is_integral_v<TLhs> && std::is_integral_v<TRhs>) {
			auto& Ret = *static_cast<TRet*>(Args[0]);
			const auto& Lhs = *static_cast<TLhs*>(Args[1]);
			const auto& Rhs = *static_cast<TRhs*>(Args[2]);
			Ret = Lhs ^ Rhs;
		}
	}
	
	// // 逻辑运算
	// static void LogicAnd(TArray<void*>& Args) {
	// 	auto& Ret = *static_cast<TRet*>(Args[0]);
	// 	const auto& Lhs = *static_cast<TLhs*>(Args[1]);
	// 	const auto& Rhs = *static_cast<TRhs*>(Args[2]);
	// 	Ret = (Lhs && Rhs) ? 1 : 0;
	// }
	//
	// static void LogicOr(TArray<void*>& Args) {
	// 	auto& Ret = *static_cast<TRet*>(Args[0]);
	// 	const auto& Lhs = *static_cast<TLhs*>(Args[1]);
	// 	const auto& Rhs = *static_cast<TRhs*>(Args[2]);
	// 	Ret = (Lhs || Rhs) ? 1 : 0;
	// }
};

// 一元运算符模板
template<typename TRet, typename TOperand>
struct TVexUnaryOp {
	static void Negate(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& Op = *static_cast<TOperand*>(Args[1]);
		Ret = -Op;
	}
	
	static void LogicNot(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& Op = *static_cast<TOperand*>(Args[1]);
		
		if constexpr (std::is_arithmetic_v<TOperand>) {
			Ret = (Op == TOperand{}) ? 1 : 0;
		} else {
			Ret = !Op ? 1 : 0;
		}
	}
	
	static void BitNot(TArray<void*>& Args) {
		if constexpr (std::is_integral_v<TOperand>) {
			auto& Ret = *static_cast<TRet*>(Args[0]);
			const auto& Op = *static_cast<TOperand*>(Args[1]);
			Ret = ~Op;
		}
	}
	
	static void PreInc(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		auto& Op = *static_cast<TOperand*>(Args[1]);
		++Op;
		Ret = Op;
	}
	
	static void PreDec(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		auto& Op = *static_cast<TOperand*>(Args[1]);
		--Op;
		Ret = Op;
	}
	
	static void PostInc(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		auto& Op = *static_cast<TOperand*>(Args[1]);
		Ret = Op;
		++Op;
	}
	
	static void PostDec(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		auto& Op = *static_cast<TOperand*>(Args[1]);
		Ret = Op;
		--Op;
	}
};

// 赋值运算符模板
template<typename TRet, typename TLhs, typename TRhs>
struct TVexAssignOp {
	static void Assign(TArray<void*>& Args) {
		auto& Lhs = *static_cast<TLhs*>(Args[1]);
		const auto& Rhs = *static_cast<TRhs*>(Args[2]);
		
		if constexpr (std::is_same_v<TLhs, TRhs>) {
			Lhs = Rhs;
		} else {
			Lhs = static_cast<TLhs>(Rhs);
		}
		if constexpr (!std::is_same_v<TRet, FVexKit_Void>) {
			*static_cast<TRet*>(Args[0]) = Lhs;
		}
	}
	
	static void AddAssign(TArray<void*>& Args) {
		auto& Lhs = *static_cast<TLhs*>(Args[1]);
		const auto& Rhs = *static_cast<TRhs*>(Args[2]);
		if constexpr (std::is_same_v<TLhs, FMatrix>) {
			Lhs = Lhs + Rhs;
		} else {
			Lhs += Rhs;
		}
		if constexpr (!std::is_same_v<TRet, FVexKit_Void>) {
			*static_cast<TRet*>(Args[0]) = Lhs;
		}
	}
	
	static void SubAssign(TArray<void*>& Args) {
		auto& Lhs = *static_cast<TLhs*>(Args[1]);
		const auto& Rhs = *static_cast<TRhs*>(Args[2]);
		if constexpr (std::is_same_v<TLhs, FMatrix>) {
			Lhs = Lhs - Rhs;
		} else {
			Lhs -= Rhs;
		}
		if constexpr (!std::is_same_v<TRet, FVexKit_Void>) {
			*static_cast<TRet*>(Args[0]) = Lhs;
		}
	}
	
	static void MulAssign(TArray<void*>& Args) {
		auto& Lhs = *static_cast<TLhs*>(Args[1]);
		const auto& Rhs = *static_cast<TRhs*>(Args[2]);
		if constexpr (std::is_same_v<TLhs, FMatrix>) {
			Lhs = Lhs * Rhs;
		} else {
			Lhs *= Rhs;
		}
		if constexpr (!std::is_same_v<TRet, FVexKit_Void>) {
			*static_cast<TRet*>(Args[0]) = Lhs;
		}
	}
	
	static void DivAssign(TArray<void*>& Args) {
		auto& Lhs = *static_cast<TLhs*>(Args[1]);
		const auto& Rhs = *static_cast<TRhs*>(Args[2]);
		
		if constexpr (std::is_integral_v<TRhs>) {
			if (Rhs != 0) Lhs /= Rhs;
		} else {
			if (Rhs != 0.0) Lhs /= Rhs;
		}
		if constexpr (!std::is_same_v<TRet, FVexKit_Void>) {
			*static_cast<TRet*>(Args[0]) = Lhs;
		}
	}
	
	static void ModAssign(TArray<void*>& Args) {
		if constexpr (std::is_integral_v<TLhs> && std::is_integral_v<TRhs>) {
			auto& Lhs = *static_cast<TLhs*>(Args[1]);
			const auto& Rhs = *static_cast<TRhs*>(Args[2]);
			if (Rhs != 0) Lhs %= Rhs;
			if constexpr (!std::is_same_v<TRet, FVexKit_Void>) {
				*static_cast<TRet*>(Args[0]) = Lhs;
			}
		}
	}
	
	static void BitAndAssign(TArray<void*>& Args) {
		if constexpr (std::is_integral_v<TLhs> && std::is_integral_v<TRhs>) {
			auto& Lhs = *static_cast<TLhs*>(Args[1]);
			const auto& Rhs = *static_cast<TRhs*>(Args[2]);
			Lhs &= Rhs;
			if constexpr (!std::is_same_v<TRet, FVexKit_Void>) {
				*static_cast<TRet*>(Args[0]) = Lhs;
			}
		}
	}
	
	static void BitOrAssign(TArray<void*>& Args) {
		if constexpr (std::is_integral_v<TLhs> && std::is_integral_v<TRhs>) {
			auto& Lhs = *static_cast<TLhs*>(Args[1]);
			const auto& Rhs = *static_cast<TRhs*>(Args[2]);
			Lhs |= Rhs;
			if constexpr (!std::is_same_v<TRet, FVexKit_Void>) {
				*static_cast<TRet*>(Args[0]) = Lhs;
			}
		}
	}
	
	static void BitXorAssign(TArray<void*>& Args) {
		if constexpr (std::is_integral_v<TLhs> && std::is_integral_v<TRhs>) {
			auto& Lhs = *static_cast<TLhs*>(Args[1]);
			const auto& Rhs = *static_cast<TRhs*>(Args[2]);
			Lhs ^= Rhs;
			if constexpr (!std::is_same_v<TRet, FVexKit_Void>) {
				*static_cast<TRet*>(Args[0]) = Lhs;
			}
		}
	}
};

// 数组清空赋值模板（用于 int[] arr = {} 这种语法）
template<typename TArr>
struct TVexArrayClear {
	static void Clear(TArray<void*>& Args) {
		auto& Arr = *static_cast<TArr*>(Args[1]);
		Arr.Empty();
	}
};

// 默认构造赋值模板（用于 vector v = {} 这种语法）
template<typename T>
struct TVexDefaultConstruct {
	static void Assign(TArray<void*>& Args) {
		auto& Lhs = *static_cast<T*>(Args[1]);
		Lhs = T();
	}
};

// 矩阵与向量乘法模板
template<typename TRet, typename TMat, typename TVec>
struct TVexMatVec {
	static void Mul(TArray<void*>& Args) {
		auto& Ret = *static_cast<TRet*>(Args[0]);
		const auto& Mat = *static_cast<TMat*>(Args[1]);
		const auto& Vec = *static_cast<TVec*>(Args[2]);
		
		if constexpr (std::is_same_v<TMat, FVexKit_Mat2> && std::is_same_v<TVec, FVector2D>) {
			Ret.X = Mat.XPlane.X * Vec.X + Mat.XPlane.Y * Vec.Y;
			Ret.Y = Mat.YPlane.X * Vec.X + Mat.YPlane.Y * Vec.Y;
		} else if constexpr (std::is_same_v<TMat, FVexKit_Mat3> && std::is_same_v<TVec, FVector>) {
			Ret.X = Mat.XPlane.X * Vec.X + Mat.XPlane.Y * Vec.Y + Mat.XPlane.Z * Vec.Z;
			Ret.Y = Mat.YPlane.X * Vec.X + Mat.YPlane.Y * Vec.Y + Mat.YPlane.Z * Vec.Z;
			Ret.Z = Mat.ZPlane.X * Vec.X + Mat.ZPlane.Y * Vec.Y + Mat.ZPlane.Z * Vec.Z;
		} else if constexpr (std::is_same_v<TMat, FVexKit_Mat4> && std::is_same_v<TVec, FVector4>) {
			Ret.X = Mat.XPlane.X * Vec.X + Mat.XPlane.Y * Vec.Y + Mat.XPlane.Z * Vec.Z + Mat.XPlane.W * Vec.W;
			Ret.Y = Mat.YPlane.X * Vec.X + Mat.YPlane.Y * Vec.Y + Mat.YPlane.Z * Vec.Z + Mat.YPlane.W * Vec.W;
			Ret.Z = Mat.ZPlane.X * Vec.X + Mat.ZPlane.Y * Vec.Y + Mat.ZPlane.Z * Vec.Z + Mat.ZPlane.W * Vec.W;
			Ret.W = Mat.WPlane.X * Vec.X + Mat.WPlane.Y * Vec.Y + Mat.WPlane.Z * Vec.Z + Mat.WPlane.W * Vec.W;
		}
	}
};

// 类型转换模板
template<typename TTo, typename TFrom>
struct TVexConv {
	static void Convert(TArray<void*>& Args) {
		auto& Ret = *static_cast<TTo*>(Args[0]);
		const auto& From = *static_cast<TFrom*>(Args[1]);
		
		if constexpr (std::is_same_v<TTo, TFrom>) {
			Ret = From;
		} else if constexpr (std::is_arithmetic_v<TTo> && std::is_arithmetic_v<TFrom>) {
			Ret = static_cast<TTo>(From);
		} else if constexpr (std::is_same_v<TTo, FString>) {
			if constexpr (std::is_same_v<TFrom, int64>) {
				Ret = FString::Printf(TEXT("%lld"), From);
			} else if constexpr (std::is_same_v<TFrom, double>) {
				Ret = FString::Printf(TEXT("%f"), From);
			} else if constexpr (std::is_same_v<TFrom, FVector>) {
				Ret = From.ToString();
			} else if constexpr (std::is_same_v<TFrom, FVector2D>) {
				Ret = From.ToString();
			} else if constexpr (std::is_same_v<TFrom, FVector4>) {
				Ret = From.ToString();
			} else if constexpr (std::is_same_v<TFrom, FVexKit_Mat2>) {
				Ret = FString::Printf(TEXT("[[%f,%f],[%f,%f]]"), From.XPlane.X, From.XPlane.Y, From.YPlane.X, From.YPlane.Y);
			} else if constexpr (std::is_same_v<TFrom, FVexKit_Mat3>) {
				Ret = FString::Printf(TEXT("[[%f,%f,%f],[%f,%f,%f],[%f,%f,%f]]"), 
					From.XPlane.X, From.XPlane.Y, From.XPlane.Z,
					From.YPlane.X, From.YPlane.Y, From.YPlane.Z,
					From.ZPlane.X, From.ZPlane.Y, From.ZPlane.Z);
			} else if constexpr (std::is_same_v<TFrom, FVexKit_Mat4>) {
				Ret = FString::Printf(TEXT("[[%f,%f,%f,%f],[%f,%f,%f,%f],[%f,%f,%f,%f],[%f,%f,%f,%f]]"),
					From.XPlane.X, From.XPlane.Y, From.XPlane.Z, From.XPlane.W,
					From.YPlane.X, From.YPlane.Y, From.YPlane.Z, From.YPlane.W,
					From.ZPlane.X, From.ZPlane.Y, From.ZPlane.Z, From.ZPlane.W,
					From.WPlane.X, From.WPlane.Y, From.WPlane.Z, From.WPlane.W);
			}
		} else if constexpr (std::is_same_v<TTo, FVector> && std::is_arithmetic_v<TFrom>) {
			Ret = FVector(static_cast<double>(From));
		} else if constexpr (std::is_same_v<TTo, FVector2D> && std::is_arithmetic_v<TFrom>) {
			Ret = FVector2D(static_cast<double>(From));
		} else if constexpr (std::is_same_v<TTo, FVector4> && std::is_arithmetic_v<TFrom>) {
			Ret = FVector4(static_cast<double>(From), static_cast<double>(From), static_cast<double>(From), static_cast<double>(From));
		} else if constexpr (std::is_same_v<TTo, FVector> && std::is_same_v<TFrom, FVector4>) {
			Ret = FVector(From.X, From.Y, From.Z);
		} else if constexpr (std::is_same_v<TTo, FVector4> && std::is_same_v<TFrom, FVector>) {
			Ret = FVector4(From.X, From.Y, From.Z, 0.0);
		} else if constexpr (std::is_same_v<TTo, FVector> && std::is_same_v<TFrom, FVector2D>) {
			Ret = FVector(From.X, From.Y, 0.0);
		} else if constexpr (std::is_same_v<TTo, FVector2D> && std::is_same_v<TFrom, FVector>) {
			Ret = FVector2D(From.X, From.Y);
		} else if constexpr (std::is_same_v<TTo, FVector4> && std::is_same_v<TFrom, FVector2D>) {
			Ret = FVector4(From.X, From.Y, 0.0, 0.0);
		} else if constexpr (std::is_same_v<TTo, FVector2D> && std::is_same_v<TFrom, FVector4>) {
			Ret = FVector2D(From.X, From.Y);
		} else if constexpr (std::is_same_v<TFrom, FString>) {
			if constexpr (std::is_same_v<TTo, int64>) {
				Ret = FCString::Atoi64(*From);
			} else if constexpr (std::is_same_v<TTo, double>) {
				Ret = FCString::Atod(*From);
			} else if constexpr (std::is_same_v<TTo, FVector>) {
				FVector V; V.InitFromString(From); Ret = V;
			} else if constexpr (std::is_same_v<TTo, FVector2D>) {
				FVector2D V; V.InitFromString(From); Ret = V;
			} else if constexpr (std::is_same_v<TTo, FVector4>) {
				FVector4 V; V.InitFromString(From); Ret = V;
			} else {
				Ret = TTo{};
			}
		} else if constexpr (std::is_same_v<TTo, FVexKit_Mat3> && std::is_same_v<TFrom, FVexKit_Mat2>) {
			Ret.XPlane = FVector(From.XPlane.X, From.XPlane.Y, 0.0);
			Ret.YPlane = FVector(From.YPlane.X, From.YPlane.Y, 0.0);
			Ret.ZPlane = FVector(0.0, 0.0, 1.0);
		} else if constexpr (std::is_same_v<TTo, FVexKit_Mat4> && std::is_same_v<TFrom, FVexKit_Mat2>) {
			Ret.XPlane = FVector4(From.XPlane.X, From.XPlane.Y, 0.0, 0.0);
			Ret.YPlane = FVector4(From.YPlane.X, From.YPlane.Y, 0.0, 0.0);
			Ret.ZPlane = FVector4(0.0, 0.0, 1.0, 0.0);
			Ret.WPlane = FVector4(0.0, 0.0, 0.0, 1.0);
		} else if constexpr (std::is_same_v<TTo, FVexKit_Mat2> && std::is_same_v<TFrom, FVexKit_Mat3>) {
			Ret.XPlane = FVector2D(From.XPlane.X, From.XPlane.Y);
			Ret.YPlane = FVector2D(From.YPlane.X, From.YPlane.Y);
		} else if constexpr (std::is_same_v<TTo, FVexKit_Mat4> && std::is_same_v<TFrom, FVexKit_Mat3>) {
			Ret.XPlane = FVector4(From.XPlane.X, From.XPlane.Y, From.XPlane.Z, 0.0);
			Ret.YPlane = FVector4(From.YPlane.X, From.YPlane.Y, From.YPlane.Z, 0.0);
			Ret.ZPlane = FVector4(From.ZPlane.X, From.ZPlane.Y, From.ZPlane.Z, 0.0);
			Ret.WPlane = FVector4(0.0, 0.0, 0.0, 1.0);
		} else if constexpr (std::is_same_v<TTo, FVexKit_Mat2> && std::is_same_v<TFrom, FVexKit_Mat4>) {
			Ret.XPlane = FVector2D(From.XPlane.X, From.XPlane.Y);
			Ret.YPlane = FVector2D(From.YPlane.X, From.YPlane.Y);
		} else if constexpr (std::is_same_v<TTo, FVexKit_Mat3> && std::is_same_v<TFrom, FVexKit_Mat4>) {
			Ret.XPlane = FVector(From.XPlane.X, From.XPlane.Y, From.XPlane.Z);
			Ret.YPlane = FVector(From.YPlane.X, From.YPlane.Y, From.YPlane.Z);
			Ret.ZPlane = FVector(From.ZPlane.X, From.ZPlane.Y, From.ZPlane.Z);
		} else {
			Ret = TTo{};
		}
	}
};
