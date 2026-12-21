// Copyright VexKit. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "VexKitType.h"
#include "VexKitFunctionInternal.h"

// ============================================================================
// Type Traits - 类型萃取，将 C++ 类型映射到 VEX 类型系统
// ============================================================================

template<typename T> struct TVexType;

// 标量类型
template<> struct TVexType<int64> {
	static constexpr EVexKit_VarType VarType = EVexKit_VarType::INT;
	static constexpr bool bArray = false;
	static constexpr TCHAR Suffix = TEXT('I');
	static FString GetName() { return TEXT("int"); }
};

template<> struct TVexType<double> {
	static constexpr EVexKit_VarType VarType = EVexKit_VarType::FLOAT;
	static constexpr bool bArray = false;
	static constexpr TCHAR Suffix = TEXT('F');
	static FString GetName() { return TEXT("float"); }
};

template<> struct TVexType<FString> {
	static constexpr EVexKit_VarType VarType = EVexKit_VarType::STRING;
	static constexpr bool bArray = false;
	static constexpr TCHAR Suffix = TEXT('S');
	static FString GetName() { return TEXT("string"); }
};

template<> struct TVexType<FVector2D> {
	static constexpr EVexKit_VarType VarType = EVexKit_VarType::VEC2;
	static constexpr bool bArray = false;
	static constexpr TCHAR Suffix = TEXT('U');
	static FString GetName() { return TEXT("vector2"); }
};

template<> struct TVexType<FVector> {
	static constexpr EVexKit_VarType VarType = EVexKit_VarType::VEC3;
	static constexpr bool bArray = false;
	static constexpr TCHAR Suffix = TEXT('V');
	static FString GetName() { return TEXT("vector"); }
};

template<> struct TVexType<FVector4> {
	static constexpr EVexKit_VarType VarType = EVexKit_VarType::VEC4;
	static constexpr bool bArray = false;
	static constexpr TCHAR Suffix = TEXT('P');
	static FString GetName() { return TEXT("vector4"); }
};

template<> struct TVexType<FVexKit_Mat2> {
	static constexpr EVexKit_VarType VarType = EVexKit_VarType::MAT2;
	static constexpr bool bArray = false;
	static constexpr TCHAR Suffix = TEXT('2');
	static FString GetName() { return TEXT("matrix2"); }
};

template<> struct TVexType<FVexKit_Mat3> {
	static constexpr EVexKit_VarType VarType = EVexKit_VarType::MAT3;
	static constexpr bool bArray = false;
	static constexpr TCHAR Suffix = TEXT('3');
	static FString GetName() { return TEXT("matrix3"); }
};

template<> struct TVexType<FMatrix> {
	static constexpr EVexKit_VarType VarType = EVexKit_VarType::MAT4;
	static constexpr bool bArray = false;
	static constexpr TCHAR Suffix = TEXT('M');
	static FString GetName() { return TEXT("fmatrix"); }
};

template<> struct TVexType<FVexKit_Mat4> {
	static constexpr EVexKit_VarType VarType = EVexKit_VarType::MAT4;
	static constexpr bool bArray = false;
	static constexpr TCHAR Suffix = TEXT('4');
	static FString GetName() { return TEXT("matrix"); }
};

template<> struct TVexType<FVexKit_Dict> {
	static constexpr EVexKit_VarType VarType = EVexKit_VarType::DICT;
	static constexpr bool bArray = false;
	static constexpr TCHAR Suffix = TEXT('D');
	static FString GetName() { return TEXT("dict"); }
};

template<> struct TVexType<FVexKit_Void> {
	static constexpr EVexKit_VarType VarType = EVexKit_VarType::VOID;
	static constexpr bool bArray = false;
	static constexpr TCHAR Suffix = TEXT('0');
	static FString GetName() { return TEXT("void"); }
};

template<> struct TVexType<FVexKit_VexContextInstance> {
	static constexpr EVexKit_VarType VarType = EVexKit_VarType::VOID;
	static constexpr bool bArray = false;
	static constexpr TCHAR Suffix = TEXT('C');
	static FString GetName() { return TEXT("vci"); }
};

// 数组类型萃取
template<typename T> struct TVexType<TArray<T>> {
	static constexpr EVexKit_VarType VarType = TVexType<T>::VarType;
	static constexpr bool bArray = true;
	static constexpr TCHAR Suffix = TVexType<T>::Suffix + (TEXT('a') - TEXT('A')); // 小写表示数组
	static FString GetName() { return TVexType<T>::GetName() + TEXT("[]"); }
};

// ============================================================================
// Name Mangling - 编译期生成函数签名后缀
// ============================================================================

template<typename... Ts>
struct TMangle {
	static FString Get() {
		FString Result;
		Result.Reserve(sizeof...(Ts));
		((Result += TVexType<Ts>::Suffix), ...);
		return Result;
	}
};

// ============================================================================
// FunctionTypeTerm 生成 - 编译期生成反射信息
// ============================================================================

// 生成单个参数的 TypeTerm
template<typename T>
FVexKit_TypeTerm MakeParamTerm(const FString& ParamName) {
	return FVexKit_TypeTerm(ParamName, TVexType<T>::VarType, TVexType<T>::bArray);
}

// 辅助：生成参数名 (Op0, Op1, Op2...)
template<size_t I>
FString GetParamName() {
	if constexpr (I == 0) return TEXT("Result");
	else return FString::Printf(TEXT("Op%d"), static_cast<int>(I - 1));
}

// 递归生成所有参数的 TypeTerm
template<typename... Ts, size_t... Is>
TArray<FVexKit_TypeTerm> MakeParamTermsImpl(std::index_sequence<Is...>) {
	return { MakeParamTerm<Ts>(GetParamName<Is>())... };
}

template<typename... Ts>
TArray<FVexKit_TypeTerm> MakeParamTerms() {
	return MakeParamTermsImpl<Ts...>(std::make_index_sequence<sizeof...(Ts)>{});
}

// 生成完整的函数 FunctionTypeTerm
template<typename... Ts>
FVexKit_FunctionTypeTerm MakeFuncTerm(const FString& BaseName, EVexKit_NativeFunctionFlags Flags) {
	FVexKit_FunctionTypeTerm Term;
	// Term.FunctionIdentifier = BaseName + TEXT("_") + TMangle<Ts...>::Get();
	Term.FunctionIdentifier = BaseName;
	Term.NativeFunctionFlags = Flags;
	Term.ArgTypeTerms = MakeParamTerms<Ts...>();
	return Term;
}

// ============================================================================
// 排除最后一个参数（VCI）的辅助函数
// ============================================================================

// 排除最后一个类型的 Mangle
template<typename... Ts>
struct TMangleExcludeLast;

template<typename T>
struct TMangleExcludeLast<T> {
	static FString Get() { return FString(); }  // 只有一个参数时返回空
};

template<typename T, typename... Rest>
struct TMangleExcludeLast<T, Rest...> {
	static FString Get() {
		FString Result;
		Result += TVexType<T>::Suffix;
		Result += TMangleExcludeLast<Rest...>::Get();
		return Result;
	}
};

// 排除最后一个类型的 ParamTerms
template<typename... Ts, size_t... Is>
TArray<FVexKit_TypeTerm> MakeParamTermsExcludeLastImpl(std::index_sequence<Is...>) {
	return { MakeParamTerm<std::tuple_element_t<Is, std::tuple<Ts...>>>(GetParamName<Is>())... };
}

template<typename... Ts>
TArray<FVexKit_TypeTerm> MakeParamTermsExcludeLast() {
	return MakeParamTermsExcludeLastImpl<Ts...>(std::make_index_sequence<sizeof...(Ts) - 1>{});
}

// 排除最后一个类型的 FuncTerm
template<typename... Ts>
FVexKit_FunctionTypeTerm MakeFuncTermExcludeLast(const FString& BaseName, EVexKit_NativeFunctionFlags Flags) {
	FVexKit_FunctionTypeTerm Term;
	// Term.FunctionIdentifier = BaseName + TEXT("_") + TMangleExcludeLast<Ts...>::Get();
	Term.FunctionIdentifier = BaseName;
	Term.NativeFunctionFlags = Flags;
	Term.ArgTypeTerms = MakeParamTermsExcludeLast<Ts...>();
	return Term;
}

// 排除最后一个类型的 ParamSizes
template<typename... Ts, size_t... Is>
TArray<int32> MakeParamSizesExcludeLastImpl(std::index_sequence<Is...>) {
	return { static_cast<int32>(sizeof(std::tuple_element_t<Is, std::tuple<Ts...>>))... };
}

template<typename... Ts>
TArray<int32> MakeParamSizesExcludeLast() {
	return MakeParamSizesExcludeLastImpl<Ts...>(std::make_index_sequence<sizeof...(Ts) - 1>{});
}
