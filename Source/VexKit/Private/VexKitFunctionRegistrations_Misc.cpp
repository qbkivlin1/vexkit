// Copyright VexKit. All Rights Reserved.
// VexKit - 数组/字符串/噪声/曲线/实用函数静态注册

#include "VexKitFunctionRegistry.h"

using I = int64;
using F = double;
using S = FString;
using U = FVector2D;
using V = FVector;
using P = FVector4;
using M2 = FVexKit_Mat2;
using M3 = FVexKit_Mat3;
using M4 = FVexKit_Mat4;
using Void = FVexKit_Void;
using VCI = FVexKit_VexContextInstance;
using AI = TArray<int64>;
using AF = TArray<double>;
using AS = TArray<FString>;
using AV = TArray<FVector>;
using AU = TArray<FVector2D>;
using AP = TArray<FVector4>;

// ============================================================================
// 数组函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(ArrayFunctions)
{
	auto& R = Registry;
	// len
	R.Fn<I,AI>(TEXT("len"), &TVexArray<AI,I>::Len);
	R.Fn<I,AF>(TEXT("len"), &TVexArray<AF,F>::Len);
	R.Fn<I,AS>(TEXT("len"), &TVexArray<AS,S>::Len);
	R.Fn<I,AV>(TEXT("len"), &TVexArray<AV,V>::Len);
	R.Fn<I,AU>(TEXT("len"), &TVexArray<AU,U>::Len);
	R.Fn<I,AP>(TEXT("len"), &TVexArray<AP,P>::Len);
	// push/append
	R.OpRef<AI,I>(TEXT("push"), &TVexArray<AI,I>::Push);
	R.OpRef<AF,F>(TEXT("push"), &TVexArray<AF,F>::Push);
	R.OpRef<AS,S>(TEXT("push"), &TVexArray<AS,S>::Push);
	R.OpRef<AV,V>(TEXT("push"), &TVexArray<AV,V>::Push);
	R.OpRef<AU,U>(TEXT("push"), &TVexArray<AU,U>::Push);
	R.OpRef<AP,P>(TEXT("push"), &TVexArray<AP,P>::Push);
	R.OpRef<AI,I>(TEXT("append"), &TVexArray<AI,I>::Append);
	R.OpRef<AF,F>(TEXT("append"), &TVexArray<AF,F>::Append);
	R.OpRef<AS,S>(TEXT("append"), &TVexArray<AS,S>::Append);
	R.OpRef<AV,V>(TEXT("append"), &TVexArray<AV,V>::Append);
	// pop
	R.Fn<I,AI>(TEXT("pop"), &TVexArray<AI,I>::Pop);
	R.Fn<F,AF>(TEXT("pop"), &TVexArray<AF,F>::Pop);
	R.Fn<S,AS>(TEXT("pop"), &TVexArray<AS,S>::Pop);
	R.Fn<V,AV>(TEXT("pop"), &TVexArray<AV,V>::Pop);
	// resize
	R.OpRef<AI,I>(TEXT("resize"), &TVexArray<AI,I>::Resize);
	R.OpRef<AF,I>(TEXT("resize"), &TVexArray<AF,F>::Resize);
	R.OpRef<AS,I>(TEXT("resize"), &TVexArray<AS,S>::Resize);
	R.OpRef<AV,I>(TEXT("resize"), &TVexArray<AV,V>::Resize);
	// find
	R.Fn<I,AI,I>(TEXT("find"), &TVexArray<AI,I>::Find);
	R.Fn<I,AF,F>(TEXT("find"), &TVexArray<AF,F>::Find);
	R.Fn<I,AS,S>(TEXT("find"), &TVexArray<AS,S>::Find);
	R.Fn<I,AV,V>(TEXT("find"), &TVexArray<AV,V>::Find);
	// removeindex
	R.OpRef<AI,I>(TEXT("removeindex"), &TVexArray<AI,I>::RemoveIndex);
	R.OpRef<AF,I>(TEXT("removeindex"), &TVexArray<AF,F>::RemoveIndex);
	R.OpRef<AS,I>(TEXT("removeindex"), &TVexArray<AS,S>::RemoveIndex);
	R.OpRef<AV,I>(TEXT("removeindex"), &TVexArray<AV,V>::RemoveIndex);
	// removevalue
	R.Fn<I,AI,I>(TEXT("removevalue"), &TVexArray<AI,I>::RemoveValue);
	R.Fn<I,AF,F>(TEXT("removevalue"), &TVexArray<AF,F>::RemoveValue);
	R.Fn<I,AS,S>(TEXT("removevalue"), &TVexArray<AS,S>::RemoveValue);
	// insert
	R.OpRef<AI,I,I>(TEXT("insert"), &TVexArray<AI,I>::Insert);
	R.OpRef<AF,I,F>(TEXT("insert"), &TVexArray<AF,F>::Insert);
	R.OpRef<AS,I,S>(TEXT("insert"), &TVexArray<AS,S>::Insert);
	R.OpRef<AV,I,V>(TEXT("insert"), &TVexArray<AV,V>::Insert);
	// reverse
	R.OpRef<AI>(TEXT("reverse"), &TVexArray<AI,I>::Reverse);
	R.OpRef<AF>(TEXT("reverse"), &TVexArray<AF,F>::Reverse);
	R.OpRef<AS>(TEXT("reverse"), &TVexArray<AS,S>::Reverse);
	R.OpRef<AV>(TEXT("reverse"), &TVexArray<AV,V>::Reverse);
	// sort
	R.OpRef<AI>(TEXT("sort"), &TVexArray<AI,I>::Sort);
	R.OpRef<AF>(TEXT("sort"), &TVexArray<AF,F>::Sort);
}

// ============================================================================
// 数组辅助函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(ArrayHelperFunctions)
{
	auto& R = Registry;
	// sum
	R.Fn<I,AI>(TEXT("sum"), &TVexArrayHelper::Sum<AI,I>);
	R.Fn<F,AF>(TEXT("sum"), &TVexArrayHelper::Sum<AF,F>);
	// avg
	R.Fn<F,AI>(TEXT("avg"), &TVexArrayHelper::Avg<AI,I>);
	R.Fn<F,AF>(TEXT("avg"), &TVexArrayHelper::Avg<AF,F>);
	// argsort
	R.Fn<AI,AI>(TEXT("argsort"), &TVexArrayHelper::ArgSort<AI,I>);
	R.Fn<AI,AF>(TEXT("argsort"), &TVexArrayHelper::ArgSort<AF,F>);
	// slice
	R.Fn<AI,AI,I,I>(TEXT("slice"), &TVexArrayHelper::Slice<AI>);
	R.Fn<AF,AF,I,I>(TEXT("slice"), &TVexArrayHelper::Slice<AF>);
	R.Fn<AS,AS,I,I>(TEXT("slice"), &TVexArrayHelper::Slice<AS>);
	R.Fn<AV,AV,I,I>(TEXT("slice"), &TVexArrayHelper::Slice<AV>);
	// unique
	R.Fn<AI,AI>(TEXT("unique"), &TVexArrayHelper::Unique<AI,I>);
	R.Fn<AF,AF>(TEXT("unique"), &TVexArrayHelper::Unique<AF,F>);
	R.Fn<AS,AS>(TEXT("unique"), &TVexArrayHelper::Unique<AS,S>);
	// min/max (数组版)
	R.Fn<I,AI>(TEXT("min"), &TVexArrayHelper::Min<AI,I>);
	R.Fn<F,AF>(TEXT("min"), &TVexArrayHelper::Min<AF,F>);
	R.Fn<I,AI>(TEXT("max"), &TVexArrayHelper::Max<AI,I>);
	R.Fn<F,AF>(TEXT("max"), &TVexArrayHelper::Max<AF,F>);
	// reorder
	R.Fn<AI,AI,AI>(TEXT("reorder"), &TVexArrayHelper::Reorder<AI,I>);
	R.Fn<AF,AF,AI>(TEXT("reorder"), &TVexArrayHelper::Reorder<AF,F>);
	R.Fn<AS,AS,AI>(TEXT("reorder"), &TVexArrayHelper::Reorder<AS,S>);
	R.Fn<AV,AV,AI>(TEXT("reorder"), &TVexArrayHelper::Reorder<AV,V>);
	// contains
	R.Fn<I,AI,I>(TEXT("contains"), &TVexArrayExt::Contains<AI,I>);
	R.Fn<I,AF,F>(TEXT("contains"), &TVexArrayExt::Contains<AF,F>);
	R.Fn<I,AS,S>(TEXT("contains"), &TVexArrayExt::Contains<AS,S>);
	R.Fn<I,AV,V>(TEXT("contains"), &TVexArrayExt::Contains<AV,V>);
	// concat (数组版)
	R.Fn<AI,AI,AI>(TEXT("concat"), &TVexArrayExt::Concat<AI>);
	R.Fn<AF,AF,AF>(TEXT("concat"), &TVexArrayExt::Concat<AF>);
	R.Fn<AS,AS,AS>(TEXT("concat"), &TVexArrayExt::Concat<AS>);
	R.Fn<AV,AV,AV>(TEXT("concat"), &TVexArrayExt::Concat<AV>);
	// product
	R.Fn<I,AI>(TEXT("product"), &TVexArrayExt::Product<AI,I>);
	R.Fn<F,AF>(TEXT("product"), &TVexArrayExt::Product<AF,F>);
	// median
	R.Fn<F,AI>(TEXT("median"), &TVexArrayExt::Median<AI,I>);
	R.Fn<F,AF>(TEXT("median"), &TVexArrayExt::Median<AF,F>);
	// array()
	R.Fn<AI,I,I>(TEXT("array"), &TVexArrayExt::Array2<I>);
	R.Fn<AI,I,I,I>(TEXT("array"), &TVexArrayExt::Array3<I>);
	R.Fn<AI,I,I,I,I>(TEXT("array"), &TVexArrayExt::Array4<I>);
	R.Fn<AF,F,F>(TEXT("array"), &TVexArrayExt::Array2<F>);
	R.Fn<AF,F,F,F>(TEXT("array"), &TVexArrayExt::Array3<F>);
	R.Fn<AF,F,F,F,F>(TEXT("array"), &TVexArrayExt::Array4<F>);
	R.Fn<AV,V,V>(TEXT("array"), &TVexArrayExt::Array2<V>);
	R.Fn<AV,V,V,V>(TEXT("array"), &TVexArrayExt::Array3<V>);
	R.Fn<AV,V,V,V,V>(TEXT("array"), &TVexArrayExt::Array4<V>);
}

// ============================================================================
// 字符串函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(StringFunctions)
{
	auto& R = Registry;
	R.Fn<I,S>(TEXT("strlen"), &TVexString::Len);
	R.Fn<S,S,S>(TEXT("concat"), &TVexString::Concat);
	R.Fn<I,S,S>(TEXT("find"), &TVexString::Find);
	R.Fn<S,S,S,S>(TEXT("replace"), &TVexString::Replace);
	R.Fn<S,S>(TEXT("toupper"), &TVexString::ToUpper);
	R.Fn<S,S>(TEXT("tolower"), &TVexString::ToLower);
	R.Fn<I,S,S>(TEXT("startswith"), &TVexString::StartsWith);
	R.Fn<I,S,S>(TEXT("endswith"), &TVexString::EndsWith);
	R.Fn<S,S,I,I>(TEXT("substr"), &TVexString::Substr);
	R.Fn<S,I>(TEXT("itoa"), &TVexString::Itoa);
	R.Fn<S,F>(TEXT("ftoa"), &TVexString::Ftoa);
	R.Fn<I,S>(TEXT("atoi"), &TVexString::Atoi);
	R.Fn<F,S>(TEXT("atof"), &TVexString::Atof);
	R.Fn<AS,S,S>(TEXT("split"), &TVexString::Split);
	R.Fn<S,AS,S>(TEXT("join"), &TVexString::Join);
	R.Fn<S,S>(TEXT("strip"), &TVexString::Strip);
	R.Fn<S,S>(TEXT("lstrip"), &TVexString::LStrip);
	R.Fn<S,S>(TEXT("rstrip"), &TVexString::RStrip);
	R.Fn<S,I>(TEXT("chr"), &TVexString::Chr);
	R.Fn<I,S>(TEXT("ord"), &TVexString::Ord);
	R.Fn<I,S,S>(TEXT("match"), &TVexString::Match);
	R.Fn<I,S>(TEXT("isalpha"), &TVexString::IsAlpha);
	R.Fn<I,S>(TEXT("isdigit"), &TVexString::IsDigit);
	// 正则
	R.Fn<I,S,S>(TEXT("re_find"), &TVexString::ReFind);
	R.Fn<AS,S,S>(TEXT("re_findall"), &TVexString::ReFindAll);
	R.Fn<I,S,S>(TEXT("re_match"), &TVexString::ReMatch);
	R.Fn<S,S,S,S>(TEXT("re_replace"), &TVexString::ReReplace);
}

// ============================================================================
// printf / sprintf
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(PrintFunctions)
{
	auto& R = Registry;
	R.Fn<Void,S,VCI>(TEXT("printf"), &TVexPrint::Printf1);
	R.Fn<Void,S,S,VCI>(TEXT("printf"), &TVexPrint::Printf2);
	R.Fn<S,S,I>(TEXT("sprintf"), &TVexPrint::SprintfI);
	R.Fn<S,S,F>(TEXT("sprintf"), &TVexPrint::SprintfF);
	R.Fn<S,S,S>(TEXT("sprintf"), &TVexPrint::SprintfS);
	R.Fn<S,S,V>(TEXT("sprintf"), &TVexPrint::SprintfV);
}

// ============================================================================
// 噪声函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(NoiseFunctions)
{
	auto& R = Registry;
	// noise
	R.Fn<F,F>(TEXT("noise"), &TVexNoise::Noise1D);
	R.Fn<F,U>(TEXT("noise"), &TVexNoise::Noise2D);
	R.Fn<F,V>(TEXT("noise"), &TVexNoise::Noise3D);
	R.Fn<F,P>(TEXT("noise"), &TVexNoise::Noise4D);
	// curlnoise
	R.Fn<V,F>(TEXT("curlnoise"), &TVexNoise::CurlNoise1D);
	R.Fn<V,V>(TEXT("curlnoise"), &TVexNoise::CurlNoise3D);
	// pnoise
	R.Fn<F,F,F>(TEXT("pnoise"), &TVexNoise::PNoise1D);
	R.Fn<F,U,U>(TEXT("pnoise"), &TVexNoise::PNoise2D);
	R.Fn<F,V,V>(TEXT("pnoise"), &TVexNoise::PNoise3D);
	// vnoise
	R.Fn<V,U>(TEXT("vnoise"), &TVexNoise::VNoise2D);
	R.Fn<V,V>(TEXT("vnoise"), &TVexNoise::VNoise3D);
	// snoise
	R.Fn<F,U>(TEXT("snoise"), &TVexNoise::SNoise2D);
	R.Fn<F,V>(TEXT("snoise"), &TVexNoise::SNoise3D);
	// wnoise
	R.Fn<F,U>(TEXT("wnoise"), &TVexNoise::WNoise2D);
	R.Fn<F,V>(TEXT("wnoise"), &TVexNoise::WNoise3D);
	// onoise
	R.Fn<F,U,I>(TEXT("onoise"), &TVexNoise::ONoise2D);
	R.Fn<F,V,I>(TEXT("onoise"), &TVexNoise::ONoise3D);
	// flownoise
	R.Fn<F,U,F>(TEXT("flownoise"), &TVexNoise::FlowNoise2D);
	R.Fn<F,V,F>(TEXT("flownoise"), &TVexNoise::FlowNoise3D);
	// turbulence
	R.Fn<F,U,I>(TEXT("turbulence"), &TVexNoise::Turbulence2D);
	R.Fn<F,V,I>(TEXT("turbulence"), &TVexNoise::Turbulence3D);
	// xnoise (simplex)
	R.Fn<F,U>(TEXT("xnoise"), &TVexNoise::XNoise2D);
	R.Fn<F,V>(TEXT("xnoise"), &TVexNoise::XNoise3D);
	// anoise (anti-aliased)
	R.Fn<F,U,F>(TEXT("anoise"), &TVexNoise::ANoise2D);
	R.Fn<F,V,F>(TEXT("anoise"), &TVexNoise::ANoise3D);
}

// ============================================================================
// 曲线函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(CurveFunctions)
{
	auto& R = Registry;
	R.Fn<F,I,I,F,VCI>(TEXT("curvature"), &TVexCurve::Curvature);
	R.Fn<V,I,I,F,VCI>(TEXT("curvept"), &TVexCurve::CurvePt);
	R.Fn<V,I,I,F,VCI>(TEXT("curvetan"), &TVexCurve::CurveTan);
	R.Fn<V,F,V,V,V,V>(TEXT("bezier"), &TVexCurve::Bezier4);
	R.Fn<V,F,AV>(TEXT("bezier"), &TVexCurve::BezierN);
}

// ============================================================================
// UV/纹理函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(UVFunctions)
{
	auto& R = Registry;
	R.Fn<F,I,S,I,U,VCI>(TEXT("uvsample"), &TVexUV::UVSampleF);
	R.Fn<V,I,S,I,U,VCI>(TEXT("uvsample"), &TVexUV::UVSampleV);
	R.Fn<F,I,S,U,VCI>(TEXT("uvdist"), &TVexUV::UVDist);
}

// ============================================================================
// 实用函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(UtilityFunctions)
{
	auto& R = Registry;
	R.Fn<Void,I,S,VCI>(TEXT("assert"), &TVexUtility::Assert);
	R.Fn<Void,S,VCI>(TEXT("warning"), &TVexUtility::Warning);
	R.Fn<Void,S,VCI>(TEXT("error"), &TVexUtility::Error);
	R.Fn<S,S>(TEXT("getenv"), &TVexUtility::GetEnv);
	R.Fn<I,S>(TEXT("hasenv"), &TVexUtility::HasEnv);
}

// ============================================================================
// Channel 函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(ChannelFunctions)
{
	auto& R = Registry;
	// 1参数版本（不带默认值）
	R.Fn<F,S,VCI>(TEXT("ch"), &TVexChannel::ChF1);
	R.Fn<F,S,VCI>(TEXT("chf"), &TVexChannel::ChF1);
	R.Fn<I,S,VCI>(TEXT("chi"), &TVexChannel::ChI1);
	R.Fn<S,S,VCI>(TEXT("chs"), &TVexChannel::ChS1);
	R.Fn<U,S,VCI>(TEXT("chu"), &TVexChannel::ChU1);
	R.Fn<V,S,VCI>(TEXT("chv"), &TVexChannel::ChV1);
	R.Fn<P,S,VCI>(TEXT("chp"), &TVexChannel::ChP1);
	R.Fn<M2,S,VCI>(TEXT("ch2"), &TVexChannel::Ch21);
	R.Fn<M3,S,VCI>(TEXT("ch3"), &TVexChannel::Ch31);
	R.Fn<M4,S,VCI>(TEXT("ch4"), &TVexChannel::Ch41);
	// 2参数版本（带默认值）
	R.Fn<F,S,F,VCI>(TEXT("ch"), &TVexChannel::ChF2);
	R.Fn<F,S,F,VCI>(TEXT("chf"), &TVexChannel::ChF2);
	R.Fn<I,S,I,VCI>(TEXT("chi"), &TVexChannel::ChI2);
	R.Fn<S,S,S,VCI>(TEXT("chs"), &TVexChannel::ChS2);
	R.Fn<U,S,U,VCI>(TEXT("chu"), &TVexChannel::ChU2);
	R.Fn<V,S,V,VCI>(TEXT("chv"), &TVexChannel::ChV2);
	R.Fn<P,S,P,VCI>(TEXT("chp"), &TVexChannel::ChP2);
	R.Fn<M2,S,M2,VCI>(TEXT("ch2"), &TVexChannel::Ch22);
	R.Fn<M3,S,M3,VCI>(TEXT("ch3"), &TVexChannel::Ch32);
	R.Fn<M4,S,M4,VCI>(TEXT("ch4"), &TVexChannel::Ch42);
}

// ============================================================================
// 时间/帧函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(TimeFunctions)
{
	auto& R = Registry;
	R.Fn<F>(TEXT("@Time"), &TVexTime::Time);
	R.Fn<I>(TEXT("@Frame"), &TVexTime::Frame);
	R.Fn<F>(TEXT("@TimeInc"), &TVexTime::TimeInc);
	R.Fn<F>(TEXT("@Fps"), &TVexTime::Fps);
}

// ============================================================================
// 高级随机函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(RandomAdvancedFunctions)
{
	auto& R = Registry;
	R.Fn<F>(TEXT("nrandom"), &TVexRandomAdvanced::NRandom);
	R.Fn<F,F,F>(TEXT("nrandom"), &TVexRandomAdvanced::NRandomMS);
	R.Fn<F,I,I>(TEXT("random_sobol"), &TVexRandomAdvanced::RandomSobol);
	R.Fn<I,F>(TEXT("random_poisson"), &TVexRandomAdvanced::RandomPoisson);
}

// ============================================================================
// 类型转换函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(ConvertFunctions)
{
	auto& R = Registry;
	R.Fn<I,F>(TEXT("int"), &TVexConvert::FloatToInt);
	R.Fn<F,I>(TEXT("float"), &TVexConvert::IntToFloat);
	R.Fn<V,F>(TEXT("vector"), &TVexConvert::FloatToVec);
	R.Fn<U,F>(TEXT("vector2"), &TVexConvert::FloatToVec2);
	R.Fn<P,F>(TEXT("vector4"), &TVexConvert::FloatToVec4);
	R.Fn<V,P>(TEXT("vector"), &TVexConvert::Vec4ToVec);
	R.Fn<P,V,F>(TEXT("vector4"), &TVexConvert::VecToVec4);
	R.Fn<U,V>(TEXT("vector2"), &TVexConvert::VecToVec2);
}
