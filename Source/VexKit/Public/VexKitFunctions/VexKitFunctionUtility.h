// Copyright Epic Games, Inc. All Rights Reserved.
// VexKit - 实用函数

#pragma once

#include "CoreMinimal.h"
#include "VexKitFunctionTypes.h"



// ============================================================================
// 实用函数扩展 - select
// ============================================================================

struct TVexSelect {
	// select(condition, val_false, val_true) - 条件选择
	static void SelectI(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Cond = *static_cast<int64*>(Args[1]);
		const auto& ValFalse = *static_cast<int64*>(Args[2]);
		const auto& ValTrue = *static_cast<int64*>(Args[3]);
		Ret = (Cond != 0) ? ValTrue : ValFalse;
	}

	static void SelectF(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Cond = *static_cast<int64*>(Args[1]);
		const auto& ValFalse = *static_cast<double*>(Args[2]);
		const auto& ValTrue = *static_cast<double*>(Args[3]);
		Ret = (Cond != 0) ? ValTrue : ValFalse;
	}

	static void SelectV(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Cond = *static_cast<int64*>(Args[1]);
		const auto& ValFalse = *static_cast<FVector*>(Args[2]);
		const auto& ValTrue = *static_cast<FVector*>(Args[3]);
		Ret = (Cond != 0) ? ValTrue : ValFalse;
	}

	static void SelectS(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Cond = *static_cast<int64*>(Args[1]);
		const auto& ValFalse = *static_cast<FString*>(Args[2]);
		const auto& ValTrue = *static_cast<FString*>(Args[3]);
		Ret = (Cond != 0) ? ValTrue : ValFalse;
	}
};

// ============================================================================
// 实用函数 - assert, warning, error
// ============================================================================

struct TVexUtility {
	// assert(condition, message) - 断言
	static void Assert(TArray<void*>& Args) {
		const auto& Condition = *static_cast<int64*>(Args[0]);
		const auto& Message = *static_cast<FString*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		if (Condition == 0) {
			UE_LOG(LogTemp, Error, TEXT("[VEX Assert] %s"), *Message);
		}
	}

	// warning(message) - 输出警告
	static void Warning(TArray<void*>& Args) {
		const auto& Message = *static_cast<FString*>(Args[0]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[1]);
		UE_LOG(LogTemp, Warning, TEXT("[VEX Warning] %s"), *Message);
	}

	// error(message) - 输出错误
	static void Error(TArray<void*>& Args) {
		const auto& Message = *static_cast<FString*>(Args[0]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[1]);
		UE_LOG(LogTemp, Error, TEXT("[VEX Error] %s"), *Message);
	}

	// getenv(name) - 获取环境变量
	static void GetEnv(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		Ret = FPlatformMisc::GetEnvironmentVariable(*Name);
	}

	// hasenv(name) - 检查环境变量是否存在
	static void HasEnv(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		FString Value = FPlatformMisc::GetEnvironmentVariable(*Name);
		Ret = Value.Len() > 0 ? 1 : 0;
	}
};

// ============================================================================
// Group 函数
// ============================================================================

struct TVexGroup {
	static void SetPoint(TArray<void*>& Args) {
		const auto& Name = *static_cast<FString*>(Args[0]);
		const auto& PtNum = *static_cast<int64*>(Args[1]);
		const auto& Val = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		VexKit_Func::Attribute::SetPointGroup(VCI, Name, PtNum, Val);
	}

	static void GetPoint(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& PtNum = *static_cast<int64*>(Args[2]);
		const auto& Geo = *static_cast<int64*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		Ret = VexKit_Func::Attribute::GetPointGroup(VCI, Name, PtNum, Geo);
	}

	static void SetPrim(TArray<void*>& Args) {
		const auto& Name = *static_cast<FString*>(Args[0]);
		const auto& PrimNum = *static_cast<int64*>(Args[1]);
		const auto& Val = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		VexKit_Func::Attribute::SetPrimGroup(VCI, Name, PrimNum, Val);
	}

	static void GetPrim(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& PrimNum = *static_cast<int64*>(Args[2]);
		const auto& Geo = *static_cast<int64*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		Ret = VexKit_Func::Attribute::GetPrimGroup(VCI, Name, PrimNum, Geo);
	}

	static void SetVertex(TArray<void*>& Args) {
		const auto& Name = *static_cast<FString*>(Args[0]);
		const auto& VtxNum = *static_cast<int64*>(Args[1]);
		const auto& Val = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		VexKit_Func::Attribute::SetVertexGroup(VCI, Name, VtxNum, Val);
	}

	static void GetVertex(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& VtxNum = *static_cast<int64*>(Args[2]);
		const auto& Geo = *static_cast<int64*>(Args[3]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[4]);
		Ret = VexKit_Func::Attribute::GetVertexGroup(VCI, Name, VtxNum, Geo);
	}

	static void ExpandPointGroup(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<int64>*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret.Empty();
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			if (VexKit_Func::Attribute::GetPointGroup(VCI, Name, I, Geo)) Ret.Add(I);
		}
	}

	static void ExpandPrimGroup(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<int64>*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret.Empty();
		int64 NumPrim = VexKit_Func::Topology::GetNumPrim(VCI, Geo);
		for (int64 I = 0; I < NumPrim; ++I) {
			if (VexKit_Func::Attribute::GetPrimGroup(VCI, Name, I, Geo)) Ret.Add(I);
		}
	}

	static void ExpandVertexGroup(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<int64>*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret.Empty();
		int64 NumVtx = VexKit_Func::Topology::GetNumVertex(VCI, Geo);
		for (int64 I = 0; I < NumVtx; ++I) {
			if (VexKit_Func::Attribute::GetVertexGroup(VCI, Name, I, Geo)) Ret.Add(I);
		}
	}

	static void NPointsGroup(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = 0;
		int64 NumPt = VexKit_Func::Topology::GetNumPoint(VCI, Geo);
		for (int64 I = 0; I < NumPt; ++I) {
			if (VexKit_Func::Attribute::GetPointGroup(VCI, Name, I, Geo)) ++Ret;
		}
	}

	static void NPrimsGroup(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = 0;
		int64 NumPrim = VexKit_Func::Topology::GetNumPrim(VCI, Geo);
		for (int64 I = 0; I < NumPrim; ++I) {
			if (VexKit_Func::Attribute::GetPrimGroup(VCI, Name, I, Geo)) ++Ret;
		}
	}

	static void NVerticesGroup(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Name = *static_cast<FString*>(Args[1]);
		const auto& Geo = *static_cast<int64*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		Ret = 0;
		int64 NumVtx = VexKit_Func::Topology::GetNumVertex(VCI, Geo);
		for (int64 I = 0; I < NumVtx; ++I) {
			if (VexKit_Func::Attribute::GetVertexGroup(VCI, Name, I, Geo)) ++Ret;
		}
	}
};

// ============================================================================
// 时间/帧函数
// ============================================================================

struct TVexTime {
	// @Time - 当前时间 (秒) - 使用UE时间
	static void Time(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		Ret = FPlatformTime::Seconds();
	}

	// @Frame - 当前帧号 - 使用UE帧计数
	static void Frame(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		Ret = static_cast<int64>(GFrameCounter);
	}

	// @TimeInc - 时间增量 (deltatime) - 使用固定值
	static void TimeInc(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		Ret = 1.0 / 24.0; // 默认24fps
	}

	// @Fps - 帧率
	static void Fps(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		Ret = 24.0; // 默认24fps
	}
};

// ============================================================================
// 高级随机函数
// ============================================================================

struct TVexRandomAdvanced {
	// nrandom() - 正态分布随机数 (Box-Muller)
	static void NRandom(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		double U1 = FMath::FRand();
		double U2 = FMath::FRand();
		Ret = FMath::Sqrt(-2.0 * FMath::Loge(FMath::Max(U1, 0.0001))) * FMath::Cos(2.0 * PI * U2);
	}

	// nrandom(mean, stddev) - 正态分布随机数
	static void NRandomMS(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Mean = *static_cast<double*>(Args[1]);
		const auto& StdDev = *static_cast<double*>(Args[2]);
		double U1 = FMath::FRand();
		double U2 = FMath::FRand();
		double Z = FMath::Sqrt(-2.0 * FMath::Loge(FMath::Max(U1, 0.0001))) * FMath::Cos(2.0 * PI * U2);
		Ret = Mean + Z * StdDev;
	}

	// random_sobol(n, dim) - Sobol序列
	static void RandomSobol(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& N = *static_cast<int64*>(Args[1]);
		const auto& Dim = *static_cast<int64*>(Args[2]);
		// 简化实现: 使用Van der Corput序列
		uint64 Bits = static_cast<uint64>(N);
		Bits = ((Bits & 0xAAAAAAAAAAAAAAAA) >> 1) | ((Bits & 0x5555555555555555) << 1);
		Bits = ((Bits & 0xCCCCCCCCCCCCCCCC) >> 2) | ((Bits & 0x3333333333333333) << 2);
		Bits = ((Bits & 0xF0F0F0F0F0F0F0F0) >> 4) | ((Bits & 0x0F0F0F0F0F0F0F0F) << 4);
		Bits = ((Bits & 0xFF00FF00FF00FF00) >> 8) | ((Bits & 0x00FF00FF00FF00FF) << 8);
		Bits = ((Bits & 0xFFFF0000FFFF0000) >> 16) | ((Bits & 0x0000FFFF0000FFFF) << 16);
		Bits = (Bits >> 32) | (Bits << 32);
		Ret = static_cast<double>(Bits) / static_cast<double>(0xFFFFFFFFFFFFFFFF);
	}

	// random_poisson(lambda) - 泊松分布随机数
	static void RandomPoisson(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Lambda = *static_cast<double*>(Args[1]);
		double L = FMath::Exp(-Lambda);
		int64 K = 0;
		double P = 1.0;
		do {
			++K;
			P *= FMath::FRand();
		} while (P > L);
		Ret = K - 1;
	}
};

// ============================================================================
// 类型转换函数
// ============================================================================

struct TVexConvert {
	// int(float) - 转换为整数
	static void FloatToInt(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Val = *static_cast<double*>(Args[1]);
		Ret = static_cast<int64>(Val);
	}

	// float(int) - 转换为浮点
	static void IntToFloat(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Val = *static_cast<int64*>(Args[1]);
		Ret = static_cast<double>(Val);
	}

	// vector(float) - 从单值创建向量
	static void FloatToVec(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Val = *static_cast<double*>(Args[1]);
		Ret = FVector(Val, Val, Val);
	}

	// vector2(float) - 从单值创建2D向量
	static void FloatToVec2(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector2D*>(Args[0]);
		const auto& Val = *static_cast<double*>(Args[1]);
		Ret = FVector2D(Val, Val);
	}

	// vector4(float) - 从单值创建4D向量
	static void FloatToVec4(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector4*>(Args[0]);
		const auto& Val = *static_cast<double*>(Args[1]);
		Ret = FVector4(Val, Val, Val, Val);
	}

	// vector(vector4) - 从4D向量提取3D向量
	static void Vec4ToVec(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Val = *static_cast<FVector4*>(Args[1]);
		Ret = FVector(Val.X, Val.Y, Val.Z);
	}

	// vector4(vector, w) - 从3D向量创建4D向量
	static void VecToVec4(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector4*>(Args[0]);
		const auto& V = *static_cast<FVector*>(Args[1]);
		const auto& W = *static_cast<double*>(Args[2]);
		Ret = FVector4(V.X, V.Y, V.Z, W);
	}

	// vector2(vector) - 从3D向量提取2D向量
	static void VecToVec2(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector2D*>(Args[0]);
		const auto& V = *static_cast<FVector*>(Args[1]);
		Ret = FVector2D(V.X, V.Y);
	}
};

// ============================================================================
// Channel 函数
// ============================================================================

struct TVexChannel {
	// 通用 channel 读取模板 - 不带默认值
	template<typename T>
	static void Ch(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& Channel = *static_cast<FString*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		const FVexKit_TypeTermBase& TTB = VexKit_Static::TypeTermBase::Get<T>();
		FVexKit_TypeTerm TT(Channel, TTB.Type, TTB.bArray);
		for (FVexKit_Variable& CV : VCI.Owner->ChannelVariables.Variables) {
			if (CV.TypeTerm == TT) { Ret = *reinterpret_cast<T*>(CV.Mem()); return; }
		}
	}

	// 通用 channel 读取模板 - 带默认值
	template<typename T>
	static void ChWithDefault(TArray<void*>& Args) {
		auto& Ret = *static_cast<T*>(Args[0]);
		const auto& Channel = *static_cast<FString*>(Args[1]);
		const auto& Default = *static_cast<T*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		const FVexKit_TypeTermBase& TTB = VexKit_Static::TypeTermBase::Get<T>();
		FVexKit_TypeTerm TT(Channel, TTB.Type, TTB.bArray);
		for (FVexKit_Variable& CV : VCI.Owner->ChannelVariables.Variables) {
			if (CV.TypeTerm == TT) { Ret = *reinterpret_cast<T*>(CV.Mem()); return; }
		}
		Ret = Default;
	}

	// 1参数版本
	static void ChF1(TArray<void*>& Args) { Ch<double>(Args); }
	static void ChI1(TArray<void*>& Args) { Ch<int64>(Args); }
	static void ChS1(TArray<void*>& Args) { Ch<FString>(Args); }
	static void ChU1(TArray<void*>& Args) { Ch<FVector2D>(Args); }
	static void ChV1(TArray<void*>& Args) { Ch<FVector>(Args); }
	static void ChP1(TArray<void*>& Args) { Ch<FVector4>(Args); }
	static void Ch21(TArray<void*>& Args) { Ch<FVexKit_Mat2>(Args); }
	static void Ch31(TArray<void*>& Args) { Ch<FVexKit_Mat3>(Args); }
	static void Ch41(TArray<void*>& Args) { Ch<FMatrix>(Args); }

	// 2参数版本（带默认值）
	static void ChF2(TArray<void*>& Args) { ChWithDefault<double>(Args); }
	static void ChI2(TArray<void*>& Args) { ChWithDefault<int64>(Args); }
	static void ChS2(TArray<void*>& Args) { ChWithDefault<FString>(Args); }
	static void ChU2(TArray<void*>& Args) { ChWithDefault<FVector2D>(Args); }
	static void ChV2(TArray<void*>& Args) { ChWithDefault<FVector>(Args); }
	static void ChP2(TArray<void*>& Args) { ChWithDefault<FVector4>(Args); }
	static void Ch22(TArray<void*>& Args) { ChWithDefault<FVexKit_Mat2>(Args); }
	static void Ch32(TArray<void*>& Args) { ChWithDefault<FVexKit_Mat3>(Args); }
	static void Ch42(TArray<void*>& Args) { ChWithDefault<FMatrix>(Args); }
};
