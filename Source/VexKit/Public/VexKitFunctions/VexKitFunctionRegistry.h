// Copyright Epic Games, Inc. All Rights Reserved.
// VexKit - 函数注册表主入口

#pragma once

#include "CoreMinimal.h"

// 包含所有子模块
#include "VexKitFunctionTypes.h"
#include "VexKitFunctionOperators.h"
#include "VexKitFunctionMath.h"
#include "VexKitFunctionArray.h"
#include "VexKitFunctionString.h"
#include "VexKitFunctionMatrix.h"
#include "VexKitFunctionTopology.h"
#include "VexKitFunctionNoise.h"
#include "VexKitFunctionAttribute.h"
#include "VexKitFunctionGeoQuery.h"
#include "VexKitFunctionCurve.h"
#include "VexKitFunctionUtility.h"

// ============================================================================
// 函数元数据
// ============================================================================

using FVexFunc = TFunction<void(TArray<void*>&)>;

struct FVexFuncMeta {
	FVexKit_FunctionTypeTerm FuncTerm;
	FVexFunc Func;
	TArray<int32> ParamSizes;  // 不包含 VCI
	bool bNeedVCI = false;
};

// ============================================================================
// 函数注册表
// ============================================================================

class VEXKIT_API FVexFuncRegistry {
public:
	static FVexFuncRegistry& Get() {
		static FVexFuncRegistry Instance;
		return Instance;
	}
	
	// 检测最后一个类型是否是 VCI
	template<typename T> static constexpr bool IsVCI() { return std::is_same_v<T, FVexKit_VexContextInstance>; }
	
	// 内部注册实现
	template<typename... Ts>
	void RegisterImpl(const FString& BaseName, EVexKit_NativeFunctionFlags Flags, void(*Func)(TArray<void*>&)) {
		FVexFuncMeta Meta;
		Meta.Func = Func;
		
		// 检测最后一个参数是否是 VCI
		constexpr bool bLastIsVCI = IsVCI<std::tuple_element_t<sizeof...(Ts) - 1, std::tuple<Ts...>>>();
		Meta.bNeedVCI = bLastIsVCI;
		
		if constexpr (bLastIsVCI) {
			// 去掉最后的 VCI 生成 FuncTerm 和 ParamSizes
			Meta.FuncTerm = MakeFuncTermExcludeLast<Ts...>(BaseName, Flags);
			Meta.ParamSizes = MakeParamSizesExcludeLast<Ts...>();
		} else {
			Meta.FuncTerm = MakeFuncTerm<Ts...>(BaseName, Flags);
			Meta.ParamSizes = { static_cast<int32>(sizeof(Ts))... };
		}
		
		const FString& FuncIdentifier = Meta.FuncTerm.FunctionIdentifier;
		NameToIndex.FindOrAdd(FuncIdentifier).Add(Functions.Num());
		Functions.Add(MoveTemp(Meta));
	}
	
	// 按类型分开的注册方法，避免宏冲突
	template<typename... Ts>
	void Op(const FString& BaseName, void(*Func)(TArray<void*>&)) {
		RegisterImpl<Ts...>(BaseName, EVexKit_NativeFunctionFlags::OPERATOR, Func);
	}
	
	template<typename... Ts>
	void OpRef(const FString& BaseName, void(*Func)(TArray<void*>&)) {
		RegisterImpl<Ts...>(BaseName, EVexKit_NativeFunctionFlags::OPERATOR_REF, Func);
	}
	
	template<typename... Ts>
	void Index(const FString& BaseName, void(*Func)(TArray<void*>&)) {
		RegisterImpl<Ts...>(BaseName, EVexKit_NativeFunctionFlags::INDEX, Func);
	}
	
	template<typename... Ts>
	void Conv(const FString& BaseName, void(*Func)(TArray<void*>&)) {
		RegisterImpl<Ts...>(BaseName, EVexKit_NativeFunctionFlags::CONV, Func);
	}
	
	template<typename... Ts>
	void Fn(const FString& BaseName, void(*Func)(TArray<void*>&)) {
		RegisterImpl<Ts...>(BaseName, EVexKit_NativeFunctionFlags::NORMAL, Func);
	}
	
	const TArray<FVexFuncMeta>& GetAll() const { return Functions; }
	const TMap<FString, TArray<int32>>& GetNameToIndex() const { return NameToIndex; }
	
	// 添加静态注册器
	using FRegisterFunc = void(*)(FVexFuncRegistry&);
	void AddStaticRegistrar(FRegisterFunc Func) { StaticRegistrars.Add(Func); }
	
	void Initialize();
	void Reset() { Functions.Empty(); NameToIndex.Empty(); bInitialized = false; }
	bool IsInitialized() const { return bInitialized; }

private:
	FVexFuncRegistry() = default;
	TArray<FVexFuncMeta> Functions;
	TMap<FString, TArray<int32>> NameToIndex;
	TArray<FRegisterFunc> StaticRegistrars;
	bool bInitialized = false;
};

// ============================================================================
// 静态自动注册器
// ============================================================================

struct VEXKIT_API FVexFuncAutoRegister {
	FVexFuncAutoRegister(FVexFuncRegistry::FRegisterFunc Func) {
		FVexFuncRegistry::Get().AddStaticRegistrar(Func);
	}
};

// ============================================================================
// 静态注册宏
// ============================================================================

// 用于在每个模块头文件中声明静态注册
// 使用方法:
// VEXKIT_REGISTER_FUNCTIONS(ModuleName)
// {
//     auto& R = Registry;
//     R.Fn<I,I>(TEXT("abs"), &TVexMath<I>::Abs);
//     ...
// }
#define VEXKIT_REGISTER_FUNCTIONS(ModuleName) \
	static void VexFuncRegister_##ModuleName(FVexFuncRegistry& Registry); \
	static FVexFuncAutoRegister GVexFuncAutoRegister_##ModuleName(&VexFuncRegister_##ModuleName); \
	static void VexFuncRegister_##ModuleName(FVexFuncRegistry& Registry)
