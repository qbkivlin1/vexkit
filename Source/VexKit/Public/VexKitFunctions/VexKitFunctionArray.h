// Copyright VexKit. All Rights Reserved.
#pragma once

#include "VexKitFunctionTypes.h"
#include <type_traits>

// ============================================================================
// 数组函数模板
// ============================================================================

template<typename TArr, typename TElem>
struct TVexArray {
	static void Len(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Arr = *static_cast<TArr*>(Args[1]);
		Ret = static_cast<int64>(Arr.Num());
	}

	static void Append(TArray<void*>& Args) {
		auto& Arr = *static_cast<TArr*>(Args[0]);
		const auto& Val = *static_cast<TElem*>(Args[1]);
		Arr.Add(Val);
	}

	static void Push(TArray<void*>& Args) {
		auto& Arr = *static_cast<TArr*>(Args[0]);
		const auto& Val = *static_cast<TElem*>(Args[1]);
		Arr.Add(Val);
	}

	static void Pop(TArray<void*>& Args) {
		auto& Ret = *static_cast<TElem*>(Args[0]);
		auto& Arr = *static_cast<TArr*>(Args[1]);
		if (Arr.Num() > 0) {
			Ret = Arr.Pop();
		} else {
			Ret = TElem{};
		}
	}

	static void Resize(TArray<void*>& Args) {
		auto& Arr = *static_cast<TArr*>(Args[0]);
		const auto& NewSize = *static_cast<int64*>(Args[1]);
		Arr.SetNum(static_cast<int32>(NewSize));
	}

	static void Find(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Arr = *static_cast<TArr*>(Args[1]);
		const auto& Val = *static_cast<TElem*>(Args[2]);
		Ret = static_cast<int64>(Arr.Find(Val));
	}

	static void RemoveIndex(TArray<void*>& Args) {
		auto& Arr = *static_cast<TArr*>(Args[0]);
		const auto& Index = *static_cast<int64*>(Args[1]);
		if (Index >= 0 && Index < Arr.Num()) {
			Arr.RemoveAt(static_cast<int32>(Index));
		}
	}

	static void RemoveValue(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		auto& Arr = *static_cast<TArr*>(Args[1]);
		const auto& Val = *static_cast<TElem*>(Args[2]);
		Ret = static_cast<int64>(Arr.Remove(Val));
	}

	static void Insert(TArray<void*>& Args) {
		auto& Arr = *static_cast<TArr*>(Args[0]);
		const auto& Index = *static_cast<int64*>(Args[1]);
		const auto& Val = *static_cast<TElem*>(Args[2]);
		if (Index >= 0 && Index <= Arr.Num()) {
			Arr.Insert(Val, static_cast<int32>(Index));
		}
	}

	static void Reverse(TArray<void*>& Args) {
		auto& Arr = *static_cast<TArr*>(Args[0]);
		Algo::Reverse(Arr);
	}

	static void Sort(TArray<void*>& Args) {
		auto& Arr = *static_cast<TArr*>(Args[0]);
		Arr.Sort();
	}
};

// 数组索引访问 - 返回元素指针（int64），支持左值操作
template<typename TArr, typename TElem>
struct TVexArrayIndex {
	static void Get(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);  // 返回指针
		auto& Arr = *static_cast<TArr*>(Args[1]);
		const auto& Index = *static_cast<int64*>(Args[2]);
		if (Index >= 0 && Index < Arr.Num()) {
			Ret = reinterpret_cast<int64>(&Arr[static_cast<int32>(Index)]);
		} else {
			Ret = 0;
		}
	}

	static void Set(TArray<void*>& Args) {
		auto& Arr = *static_cast<TArr*>(Args[0]);
		const auto& Index = *static_cast<int64*>(Args[1]);
		const auto& Val = *static_cast<TElem*>(Args[2]);
		if (Index >= 0 && Index < Arr.Num()) {
			Arr[static_cast<int32>(Index)] = Val;
		}
	}
};

// 向量分量索引访问 (用于 @P.x, @P.y, @P.z 等)
// 返回指针（int64），支持左值操作如 @P.z += ...
template<typename TVec>
struct TVexVectorIndex {
	static void Get(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);  // 返回指针
		auto& Vec = *static_cast<TVec*>(Args[1]);
		const auto& Index = *static_cast<int64*>(Args[2]);
		if constexpr (std::is_same_v<TVec, FVector2D>) {
			if (Index >= 0 && Index < 2) {
				Ret = reinterpret_cast<int64>(&Vec[static_cast<int32>(Index)]);
			} else {
				Ret = 0;
			}
		} else if constexpr (std::is_same_v<TVec, FVector>) {
			if (Index >= 0 && Index < 3) {
				Ret = reinterpret_cast<int64>(&Vec[static_cast<int32>(Index)]);
			} else {
				Ret = 0;
			}
		} else if constexpr (std::is_same_v<TVec, FVector4>) {
			if (Index >= 0 && Index < 4) {
				Ret = reinterpret_cast<int64>(&Vec[static_cast<int32>(Index)]);
			} else {
				Ret = 0;
			}
		}
	}
};

// 数组辅助函数

// 数组扩展函数
struct TVexArrayExt {
	// array() - 从多个值创建数组
	template<typename TElem>
	static void Array2(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<TElem>*>(Args[0]);
		const auto& V0 = *static_cast<TElem*>(Args[1]);
		const auto& V1 = *static_cast<TElem*>(Args[2]);
		Ret.Empty();
		Ret.Add(V0);
		Ret.Add(V1);
	}

	template<typename TElem>
	static void Array3(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<TElem>*>(Args[0]);
		const auto& V0 = *static_cast<TElem*>(Args[1]);
		const auto& V1 = *static_cast<TElem*>(Args[2]);
		const auto& V2 = *static_cast<TElem*>(Args[3]);
		Ret.Empty();
		Ret.Add(V0);
		Ret.Add(V1);
		Ret.Add(V2);
	}

	template<typename TElem>
	static void Array4(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<TElem>*>(Args[0]);
		const auto& V0 = *static_cast<TElem*>(Args[1]);
		const auto& V1 = *static_cast<TElem*>(Args[2]);
		const auto& V2 = *static_cast<TElem*>(Args[3]);
		const auto& V3 = *static_cast<TElem*>(Args[4]);
		Ret.Empty();
		Ret.Add(V0);
		Ret.Add(V1);
		Ret.Add(V2);
		Ret.Add(V3);
	}

	// contains(array, value) - 检查数组是否包含值
	template<typename TArr, typename TElem>
	static void Contains(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Arr = *static_cast<TArr*>(Args[1]);
		const auto& Val = *static_cast<TElem*>(Args[2]);
		Ret = Arr.Contains(Val) ? 1 : 0;
	}

	// concat(arr1, arr2) - 连接两个数组
	template<typename TArr>
	static void Concat(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArr*>(Args[0]);
		const auto& Arr1 = *static_cast<TArr*>(Args[1]);
		const auto& Arr2 = *static_cast<TArr*>(Args[2]);
		Ret = Arr1;
		Ret.Append(Arr2);
	}

	// product(array) - 数组元素乘积
	template<typename TArr, typename TElem>
	static void Product(TArray<void*>& Args) {
		auto& Ret = *static_cast<TElem*>(Args[0]);
		const auto& Arr = *static_cast<TArr*>(Args[1]);
		if (Arr.Num() == 0) { Ret = TElem{}; return; }
		Ret = Arr[0];
		for (int32 I = 1; I < Arr.Num(); ++I) Ret *= Arr[I];
	}

	// median(array) - 数组中位数
	template<typename TArr, typename TElem>
	static void Median(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Arr = *static_cast<TArr*>(Args[1]);
		if (Arr.Num() == 0) { Ret = 0.0; return; }
		TArr Sorted = Arr;
		Sorted.Sort();
		int32 Mid = Sorted.Num() / 2;
		if (Sorted.Num() % 2 == 0) {
			Ret = (static_cast<double>(Sorted[Mid - 1]) + static_cast<double>(Sorted[Mid])) * 0.5;
		} else {
			Ret = static_cast<double>(Sorted[Mid]);
		}
	}
};
