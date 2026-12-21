// Copyright Epic Games, Inc. All Rights Reserved.
// VexKit - 属性辅助函数

#pragma once

#include "CoreMinimal.h"
#include "VexKitFunctionTypes.h"
#include "VexKitType.h"

// ============================================================================
// 属性辅助函数
// ============================================================================

struct TVexAttribHelper {
	// hasattrib(class, name, geo) - 检查属性是否存在
	static void HasPointAttrib(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		const auto& Type = VexKit_Func::Attribute::GetPointAttribType(VCI, Name, Geo);
		Ret = (Type.Type != EVexKit_VarType::VOID) ? 1 : 0;
	}
	
	static void HasPrimAttrib(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		const auto& Type = VexKit_Func::Attribute::GetPrimAttribType(VCI, Name, Geo);
		Ret = (Type.Type != EVexKit_VarType::VOID) ? 1 : 0;
	}
	
	static void HasVertexAttrib(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		const auto& Type = VexKit_Func::Attribute::GetVertexAttribType(VCI, Name, Geo);
		Ret = (Type.Type != EVexKit_VarType::VOID) ? 1 : 0;
	}
	
	static void HasDetailAttrib(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		const auto& Type = VexKit_Func::Attribute::GetGlobalAttribType(VCI, Name, Geo);
		Ret = (Type.Type != EVexKit_VarType::VOID) ? 1 : 0;
	}
	
	// attribsize(class, name, geo) - 获取属性大小 (元素数量)
	static void PointAttribSize(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		const auto& Type = VexKit_Func::Attribute::GetPointAttribType(VCI, Name, Geo);
		Ret = GetAttribSizeFromType(Type);
	}
	
	static void PrimAttribSize(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		const auto& Type = VexKit_Func::Attribute::GetPrimAttribType(VCI, Name, Geo);
		Ret = GetAttribSizeFromType(Type);
	}
	
	static void VertexAttribSize(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		const auto& Type = VexKit_Func::Attribute::GetVertexAttribType(VCI, Name, Geo);
		Ret = GetAttribSizeFromType(Type);
	}
	
	static void DetailAttribSize(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		const auto& Type = VexKit_Func::Attribute::GetGlobalAttribType(VCI, Name, Geo);
		Ret = GetAttribSizeFromType(Type);
	}
	
	// attribtype(class, name, geo) - 获取属性类型 (返回类型字符串)
	static void PointAttribType(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		const auto& Type = VexKit_Func::Attribute::GetPointAttribType(VCI, Name, Geo);
		Ret = GetAttribTypeString(Type);
	}
	
	static void PrimAttribType(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		const auto& Type = VexKit_Func::Attribute::GetPrimAttribType(VCI, Name, Geo);
		Ret = GetAttribTypeString(Type);
	}
	
	static void VertexAttribType(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		const auto& Type = VexKit_Func::Attribute::GetVertexAttribType(VCI, Name, Geo);
		Ret = GetAttribTypeString(Type);
	}
	
	static void DetailAttribType(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		const auto& Type = VexKit_Func::Attribute::GetGlobalAttribType(VCI, Name, Geo);
		Ret = GetAttribTypeString(Type);
	}
	
	// addattrib(class, name, defval) - 添加属性
	template<typename T>
	static void AddPointAttrib(TArray<void*>& Args) {
		const auto& Name = *static_cast<FString*>(Args[0]);
		const auto& DefVal = *static_cast<T*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		VexKit_Func::Attribute::AddAttrib(VCI, EVexKit_AttribOwner::POINT, Name, DefVal);
	}
	
	template<typename T>
	static void AddPrimAttrib(TArray<void*>& Args) {
		const auto& Name = *static_cast<FString*>(Args[0]);
		const auto& DefVal = *static_cast<T*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		VexKit_Func::Attribute::AddAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, Name, DefVal);
	}
	
	template<typename T>
	static void AddVertexAttrib(TArray<void*>& Args) {
		const auto& Name = *static_cast<FString*>(Args[0]);
		const auto& DefVal = *static_cast<T*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		VexKit_Func::Attribute::AddAttrib(VCI, EVexKit_AttribOwner::VERTEX, Name, DefVal);
	}
	
	template<typename T>
	static void AddDetailAttrib(TArray<void*>& Args) {
		const auto& Name = *static_cast<FString*>(Args[0]);
		const auto& DefVal = *static_cast<T*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		VexKit_Func::Attribute::AddAttrib(VCI, EVexKit_AttribOwner::GLOBAL, Name, DefVal);
	}
	
private:
	static int64 GetAttribSizeFromType(const FVexKit_TypeTermBase& Type) {
		switch (Type.Type) {
			case EVexKit_VarType::INT: return 1;
			case EVexKit_VarType::FLOAT: return 1;
			case EVexKit_VarType::STRING: return 1;
			case EVexKit_VarType::VEC2: return 2;
			case EVexKit_VarType::VEC3: return 3;
			case EVexKit_VarType::VEC4: return 4;
			case EVexKit_VarType::MAT2: return 4;
			case EVexKit_VarType::MAT3: return 9;
			case EVexKit_VarType::MAT4: return 16;
			default: return 0;
		}
	}
	
	static FString GetAttribTypeString(const FVexKit_TypeTermBase& Type) {
		if (const FString* Found = VexKit_Static::VarTypeInverseMap.Find(Type.Type)) {
			return Type.bArray ? *Found + TEXT("[]") : *Found;
		}
		return TEXT("unknown");
	}
	
public:
	// removeattrib(class, name) - 删除属性
	static void RemovePointAttrib(TArray<void*>& Args) {
		const auto& Name = *static_cast<FString*>(Args[0]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[1]);
		VexKit_Func::Attribute::RemoveAttrib(VCI, EVexKit_AttribOwner::POINT, Name);
	}
	
	static void RemovePrimAttrib(TArray<void*>& Args) {
		const auto& Name = *static_cast<FString*>(Args[0]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[1]);
		VexKit_Func::Attribute::RemoveAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, Name);
	}
	
	static void RemoveVertexAttrib(TArray<void*>& Args) {
		const auto& Name = *static_cast<FString*>(Args[0]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[1]);
		VexKit_Func::Attribute::RemoveAttrib(VCI, EVexKit_AttribOwner::VERTEX, Name);
	}
	
	static void RemoveDetailAttrib(TArray<void*>& Args) {
		const auto& Name = *static_cast<FString*>(Args[0]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[1]);
		VexKit_Func::Attribute::RemoveAttrib(VCI, EVexKit_AttribOwner::GLOBAL, Name);
	}
	
	// attribclass(class, name, geo) - 获取属性类别 (point/prim/vertex/detail)
	static void AttribClass(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		if (VexKit_Func::Attribute::GetPointAttribType(VCI, Name, Geo).Type != EVexKit_VarType::VOID) { Ret = TEXT("point"); return; }
		if (VexKit_Func::Attribute::GetPrimAttribType(VCI, Name, Geo).Type != EVexKit_VarType::VOID) { Ret = TEXT("prim"); return; }
		if (VexKit_Func::Attribute::GetVertexAttribType(VCI, Name, Geo).Type != EVexKit_VarType::VOID) { Ret = TEXT("vertex"); return; }
		if (VexKit_Func::Attribute::GetGlobalAttribType(VCI, Name, Geo).Type != EVexKit_VarType::VOID) { Ret = TEXT("detail"); return; }
		Ret = TEXT("");
	}
	
	// uniqueval(geo, class, attribname, index) - 获取属性的唯一值
	template<typename T>
	static void UniqueValPoint(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Name = *static_cast<FString*>(Args[2]);
		const auto& Index = *static_cast<int64*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		TSet<T> Unique;
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			Unique.Add(VexKit_Func::Attribute::GetPointAttrib<T>(VCI, Name, I, Geo));
		}
		TArray<T> Arr = Unique.Array();
		Ret = (Index >= 0 && Index < Arr.Num()) ? Arr[static_cast<int32>(Index)] : T{};
	}
	
	// uniquevals(geo, class, attribname) - 获取属性的所有唯一值
	template<typename T>
	static void UniqueValsPoint(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<T>*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Name = *static_cast<FString*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		TSet<T> Unique;
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			Unique.Add(VexKit_Func::Attribute::GetPointAttrib<T>(VCI, Name, I, Geo));
		}
		Ret = Unique.Array();
	}
	
	// nuniqueval(geo, class, attribname) - 获取属性唯一值的数量
	template<typename T>
	static void NUniqueValPoint(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Name = *static_cast<FString*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		TSet<T> Unique;
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			Unique.Add(VexKit_Func::Attribute::GetPointAttrib<T>(VCI, Name, I, Geo));
		}
		Ret = static_cast<int64>(Unique.Num());
	}
};

// ============================================================================
// 数组辅助函数
// ============================================================================

struct TVexArrayHelper {
	// sum(array) - 数组求和
	template<typename TArr, typename TElem>
	static void Sum(TArray<void*>& Args) {
		auto& Ret = *static_cast<TElem*>(Args[0]);
		const auto& Arr = *static_cast<TArr*>(Args[1]);
		Ret = TElem{};
		for (const auto& E : Arr) Ret += E;
	}
	
	// avg(array) - 数组平均值
	template<typename TArr, typename TElem>
	static void Avg(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Arr = *static_cast<TArr*>(Args[1]);
		if (Arr.Num() == 0) { Ret = 0.0; return; }
		double Sum = 0.0;
		for (const auto& E : Arr) Sum += static_cast<double>(E);
		Ret = Sum / static_cast<double>(Arr.Num());
	}
	
	// argsort(array) - 返回排序后的索引
	template<typename TArr, typename TElem>
	static void ArgSort(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<int64>*>(Args[0]);
		const auto& Arr = *static_cast<TArr*>(Args[1]);
		Ret.SetNum(Arr.Num());
		for (int32 I = 0; I < Arr.Num(); ++I) Ret[I] = I;
		Ret.Sort([&Arr](int64 A, int64 B) { return Arr[A] < Arr[B]; });
	}
	
	// slice(array, start, end) - 数组切片
	template<typename TArr>
	static void Slice(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArr*>(Args[0]);
		const auto& Arr = *static_cast<TArr*>(Args[1]);
		const auto& Start = *static_cast<int64*>(Args[2]);
		const auto& End = *static_cast<int64*>(Args[3]);
		Ret.Empty();
		int32 S = FMath::Clamp(static_cast<int32>(Start), 0, Arr.Num());
		int32 E = FMath::Clamp(static_cast<int32>(End), S, Arr.Num());
		for (int32 I = S; I < E; ++I) Ret.Add(Arr[I]);
	}
	
	// unique(array) - 去重
	template<typename TArr, typename TElem>
	static void Unique(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArr*>(Args[0]);
		const auto& Arr = *static_cast<TArr*>(Args[1]);
		TSet<TElem> Seen;
		Ret.Empty();
		for (const auto& E : Arr) {
			if (!Seen.Contains(E)) { Seen.Add(E); Ret.Add(E); }
		}
	}
	
	// min(array) - 数组最小值
	template<typename TArr, typename TElem>
	static void Min(TArray<void*>& Args) {
		auto& Ret = *static_cast<TElem*>(Args[0]);
		const auto& Arr = *static_cast<TArr*>(Args[1]);
		if (Arr.Num() == 0) { Ret = TElem{}; return; }
		Ret = Arr[0];
		for (int32 I = 1; I < Arr.Num(); ++I) { if (Arr[I] < Ret) Ret = Arr[I]; }
	}
	
	// max(array) - 数组最大值
	template<typename TArr, typename TElem>
	static void Max(TArray<void*>& Args) {
		auto& Ret = *static_cast<TElem*>(Args[0]);
		const auto& Arr = *static_cast<TArr*>(Args[1]);
		if (Arr.Num() == 0) { Ret = TElem{}; return; }
		Ret = Arr[0];
		for (int32 I = 1; I < Arr.Num(); ++I) { if (Arr[I] > Ret) Ret = Arr[I]; }
	}
	
	// reorder(array, indices) - 按索引重排数组
	template<typename TArr, typename TElem>
	static void Reorder(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArr*>(Args[0]);
		const auto& Arr = *static_cast<TArr*>(Args[1]);
		const auto& Indices = *static_cast<TArray<int64>*>(Args[2]);
		Ret.Empty();
		for (int64 I : Indices) {
			if (I >= 0 && I < Arr.Num()) Ret.Add(Arr[static_cast<int32>(I)]);
		}
	}
};

// ============================================================================
// 位置属性操作
// ============================================================================

struct TVexPosition {
	static void Set(TArray<void*>& Args) {
		const auto& PtNum = *static_cast<int64*>(Args[0]);
		const auto& Pos = *static_cast<FVector*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		VexKit_Func::Attribute::SetP(VCI, PtNum, Pos);
	}
	
	static void Get(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& PtNum = *static_cast<int64*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Attribute::GetP(VCI, PtNum, Geo);
	}
};

// ============================================================================
// 属性访问操作 (setattrib/getattrib)
// ============================================================================

template<typename T>
struct TVexAttrib {
	static void SetPoint(TArray<void*>& Args) {
		const auto& Name = *static_cast<FString*>(Args[0]);
		const auto& PtNum = *static_cast<int64*>(Args[1]);
		const auto& Val = *static_cast<T*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		VexKit_Func::Attribute::SetPointAttrib<T>(VCI, Name, PtNum, Val);
	}
	
	static void GetPoint(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& PtNum = *static_cast<int64*>(Args[2]);
		const auto& Geo = *static_cast<int64*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		Ret = VexKit_Func::Attribute::GetPointAttrib<T>(VCI, Name, PtNum, Geo);
	}
	
	static void SetPrim(TArray<void*>& Args) {
		const auto& Name = *static_cast<FString*>(Args[0]);
		const auto& PrimNum = *static_cast<int64*>(Args[1]);
		const auto& Val = *static_cast<T*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		VexKit_Func::Attribute::SetPrimAttrib<T>(VCI, Name, PrimNum, Val);
	}
	
	static void GetPrim(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		const auto& Geo = *static_cast<int64*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		Ret = VexKit_Func::Attribute::GetPrimAttrib<T>(VCI, Name, PrimNum, Geo);
	}
	
	static void SetVertex(TArray<void*>& Args) {
		const auto& Name = *static_cast<FString*>(Args[0]);
		const auto& VtxNum = *static_cast<int64*>(Args[1]);
		const auto& Val = *static_cast<T*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		VexKit_Func::Attribute::SetVertexAttrib<T>(VCI, Name, VtxNum, Val);
	}
	
	static void GetVertex(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& VtxNum = *static_cast<int64*>(Args[2]);
		const auto& Geo = *static_cast<int64*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		Ret = VexKit_Func::Attribute::GetVertexAttrib<T>(VCI, Name, VtxNum, Geo);
	}
	
	static void SetDetail(TArray<void*>& Args) {
		const auto& Name = *static_cast<FString*>(Args[0]);
		const auto& Val = *static_cast<T*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		VexKit_Func::Attribute::SetGlobalAttrib<T>(VCI, Name, 0, Val);
	}
	
	static void GetDetail(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = VexKit_Func::Attribute::GetGlobalAttrib<T>(VCI, Name, 0, Geo);
	}
};

// ============================================================================
// 属性名称/复制/提升函数
// ============================================================================

struct TVexAttribNames {
	// pointattribnames(geo) - 获取所有点属性名称 (暂不支持)
	static void PointAttribNames(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<FString>*>(Args[0]);
		Ret.Empty(); // TODO: 需要底层支持
	}
	
	// primattribnames(geo) - 获取所有prim属性名称 (暂不支持)
	static void PrimAttribNames(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<FString>*>(Args[0]);
		Ret.Empty(); // TODO: 需要底层支持
	}
	
	// vertexattribnames(geo) - 获取所有顶点属性名称 (暂不支持)
	static void VertexAttribNames(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<FString>*>(Args[0]);
		Ret.Empty(); // TODO: 需要底层支持
	}
	
	// detailattribnames(geo) - 获取所有detail属性名称 (暂不支持)
	static void DetailAttribNames(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<FString>*>(Args[0]);
		Ret.Empty(); // TODO: 需要底层支持
	}
	
	// groupnames(geo, class) - 获取指定类别的所有组名称 (暂不支持)
	static void PointGroupNames(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<FString>*>(Args[0]);
		Ret.Empty(); // TODO: 需要底层支持
	}
	
	static void PrimGroupNames(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<FString>*>(Args[0]);
		Ret.Empty(); // TODO: 需要底层支持
	}
	
	static void VertexGroupNames(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<FString>*>(Args[0]);
		Ret.Empty(); // TODO: 需要底层支持
	}
	
	// hasgroup(geo, class, name) - 检查组是否存在 (暂不支持)
	static void HasPointGroup(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		Ret = 0; // TODO: 需要底层支持
	}
	
	static void HasPrimGroup(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		Ret = 0; // TODO: 需要底层支持
	}
	
	static void HasVertexGroup(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		Ret = 0; // TODO: 需要底层支持
	}
};

// ============================================================================
// 属性插值函数
// ============================================================================

struct TVexAttribInterp {
	// attribinterp(geo, attrib, pt0, pt1, bias) - 在两点间插值属性
	static void AttribInterpF(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Attrib = *static_cast<FString*>(Args[2]);
		const auto& Pt0 = *static_cast<int64*>(Args[3]);
		const auto& Pt1 = *static_cast<int64*>(Args[4]);
		const auto& Bias = *static_cast<double*>(Args[5]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[6]);
		
		double V0 = VexKit_Func::Attribute::GetPointAttrib<double>(VCI, Attrib, Pt0, Geo);
		double V1 = VexKit_Func::Attribute::GetPointAttrib<double>(VCI, Attrib, Pt1, Geo);
		Ret = FMath::Lerp(V0, V1, Bias);
	}
	
	static void AttribInterpV(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Geo = *static_cast<int64*>(Args[1]);
		const auto& Attrib = *static_cast<FString*>(Args[2]);
		const auto& Pt0 = *static_cast<int64*>(Args[3]);
		const auto& Pt1 = *static_cast<int64*>(Args[4]);
		const auto& Bias = *static_cast<double*>(Args[5]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[6]);
		
		FVector V0 = VexKit_Func::Attribute::GetPointAttrib<FVector>(VCI, Attrib, Pt0, Geo);
		FVector V1 = VexKit_Func::Attribute::GetPointAttrib<FVector>(VCI, Attrib, Pt1, Geo);
		Ret = FMath::Lerp(V0, V1, Bias);
	}
	
	// minmax(geo, attrib) - 获取属性的最小最大值
	static void MinMaxF(TArray<void*>& Args) {
		auto& RetMin = *static_cast<double*>(Args[0]);
		auto& RetMax = *static_cast<double*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		const auto& Attrib = *static_cast<FString*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		RetMin = TNumericLimits<double>::Max();
		RetMax = TNumericLimits<double>::Lowest();
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			double V = VexKit_Func::Attribute::GetPointAttrib<double>(VCI, Attrib, I, Geo);
			RetMin = FMath::Min(RetMin, V);
			RetMax = FMath::Max(RetMax, V);
		}
		if (NumPt == 0) { RetMin = RetMax = 0.0; }
	}
	
	static void MinMaxV(TArray<void*>& Args) {
		auto& RetMin = *static_cast<FVector*>(Args[0]);
		auto& RetMax = *static_cast<FVector*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		const auto& Attrib = *static_cast<FString*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		
		RetMin = FVector(TNumericLimits<double>::Max());
		RetMax = FVector(TNumericLimits<double>::Lowest());
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			FVector V = VexKit_Func::Attribute::GetPointAttrib<FVector>(VCI, Attrib, I, Geo);
			RetMin = RetMin.ComponentMin(V);
			RetMax = RetMax.ComponentMax(V);
		}
		if (NumPt == 0) { RetMin = RetMax = FVector::ZeroVector; }
	}
};

// ============================================================================
// Primitive 内在属性
// ============================================================================

struct TVexPrimIntrinsic {
	// primtype(geo, primnum) - 获取 primitive 类型字符串
	static void PrimType(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& PrimNum = *static_cast<int64*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		EVexKit_PrimitiveType PrimType = VexKit_Func::Attribute::GetPrimType(VCI, PrimNum, Geo);
		switch (PrimType) {
			case EVexKit_PrimitiveType::POLYGON: Ret = TEXT("poly"); break;
			case EVexKit_PrimitiveType::BEZIER: Ret = TEXT("bezier"); break;
			case EVexKit_PrimitiveType::POLYLINE: Ret = TEXT("polyline"); break;
			case EVexKit_PrimitiveType::VOLUME: Ret = TEXT("volume"); break;
			case EVexKit_PrimitiveType::PACKED: Ret = TEXT("packed"); break;
			default: Ret = TEXT("unknown"); break;
		}
	}
	
	// primtypeid(geo, primnum) - 获取 primitive 类型 ID
	static void PrimTypeId(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& PrimNum = *static_cast<int64*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		EVexKit_PrimitiveType PrimType = VexKit_Func::Attribute::GetPrimType(VCI, PrimNum, Geo);
		Ret = static_cast<int64>(PrimType);
	}
	
	// setprimtype(geo, primnum, typename) - 设置 primitive 类型
	static void SetPrimType(TArray<void*>& Args) {
		const auto& PrimNum = *static_cast<int64*>(Args[0]);
		const auto& TypeName = *static_cast<FString*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		
		EVexKit_PrimitiveType NewType = EVexKit_PrimitiveType::POLYGON;
		if (TypeName == TEXT("bezier")) NewType = EVexKit_PrimitiveType::BEZIER;
		else if (TypeName == TEXT("polyline")) NewType = EVexKit_PrimitiveType::POLYLINE;
		else if (TypeName == TEXT("volume")) NewType = EVexKit_PrimitiveType::VOLUME;
		else if (TypeName == TEXT("packed")) NewType = EVexKit_PrimitiveType::PACKED;
		
		VexKit_Func::Attribute::SetPrimType(VCI, PrimNum, NewType);
	}
	
	// primintrinsic_closed(geo, primnum) - 获取 primitive 是否闭合
	// Note: Closed status is determined by topology - first and last vertex sharing same point
	static void GetClosed(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& PrimNum = *static_cast<int64*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		
		// Check if primitive is closed by comparing first and last point
		TArray<int64> PrimPoints = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, Geo);
		if (PrimPoints.Num() >= 2) {
			Ret = (PrimPoints[0] == PrimPoints.Last()) ? 1 : 0;
		} else {
			Ret = 0;
		}
	}
	
	// setprimintrinsic_closed(geo, primnum, value) - 设置 primitive 是否闭合
	// Note: This modifies topology by adding/removing the closing vertex
	static void SetClosed(TArray<void*>& Args) {
		const auto& PrimNum = *static_cast<int64*>(Args[0]);
		const auto& Value = *static_cast<int64*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		
		TArray<int64> PrimPoints = VexKit_Func::Topology::GetPrimPoints(VCI, PrimNum, 0);
		if (PrimPoints.Num() < 2) return;
		
		bool bCurrentlyClosed = (PrimPoints[0] == PrimPoints.Last());
		bool bWantClosed = (Value != 0);
		
		if (bWantClosed && !bCurrentlyClosed) {
			// Add closing vertex
			VexKit_Func::Topology::AddVertex(VCI, PrimNum, PrimPoints[0]);
		} else if (!bWantClosed && bCurrentlyClosed && PrimPoints.Num() > 2) {
			// Remove closing vertex
			int64 LastVtx = VexKit_Func::Topology::GetPrimVertex(VCI, PrimNum, PrimPoints.Num() - 1, 0);
			VexKit_Func::Topology::RemoveVertex(VCI, LastVtx);
		}
	}
};
