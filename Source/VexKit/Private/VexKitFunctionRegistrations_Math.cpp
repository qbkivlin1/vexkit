// Copyright VexKit. All Rights Reserved.
// VexKit - 数学函数静态注册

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
// 数学函数 - 一元
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(MathUnary)
{
	auto& R = Registry;
	// abs
	R.Fn<I,I>(TEXT("abs"), &TVexMath<I>::Abs);
	R.Fn<F,F>(TEXT("abs"), &TVexMath<F>::Abs);
	R.Fn<V,V>(TEXT("abs"), &TVexMath<V>::Abs);
	R.Fn<U,U>(TEXT("abs"), &TVexMath<U>::Abs);
	R.Fn<P,P>(TEXT("abs"), &TVexMath<P>::Abs);
	// sign
	R.Fn<I,I>(TEXT("sign"), &TVexMath<I>::Sign);
	R.Fn<F,F>(TEXT("sign"), &TVexMath<F>::Sign);
	// floor, ceil, round, trunc, frac
	R.Fn<F,F>(TEXT("floor"), &TVexMath<F>::Floor);
	R.Fn<V,V>(TEXT("floor"), &TVexMath<V>::Floor);
	R.Fn<F,F>(TEXT("ceil"), &TVexMath<F>::Ceil);
	R.Fn<V,V>(TEXT("ceil"), &TVexMath<V>::Ceil);
	R.Fn<F,F>(TEXT("round"), &TVexMath<F>::Round);
	R.Fn<V,V>(TEXT("round"), &TVexMath<V>::Round);
	R.Fn<F,F>(TEXT("trunc"), &TVexMath<F>::Trunc);
	R.Fn<F,F>(TEXT("frac"), &TVexMath<F>::Frac);
	R.Fn<V,V>(TEXT("frac"), &TVexMath<V>::Frac);
	// sqrt, exp, log
	R.Fn<F,F>(TEXT("sqrt"), &TVexMath<F>::Sqrt);
	R.Fn<F,F>(TEXT("exp"), &TVexMath<F>::Exp);
	R.Fn<F,F>(TEXT("log"), &TVexMath<F>::Log);
	R.Fn<F,F>(TEXT("log10"), &TVexMath<F>::Log10);
	R.Fn<F,F>(TEXT("log2"), &TVexMath<F>::Log2);
	// 三角函数
	R.Fn<F,F>(TEXT("sin"), &TVexMath<F>::Sin);
	R.Fn<F,F>(TEXT("cos"), &TVexMath<F>::Cos);
	R.Fn<F,F>(TEXT("tan"), &TVexMath<F>::Tan);
	R.Fn<F,F>(TEXT("asin"), &TVexMath<F>::Asin);
	R.Fn<F,F>(TEXT("acos"), &TVexMath<F>::Acos);
	R.Fn<F,F>(TEXT("atan"), &TVexMath<F>::Atan);
	R.Fn<F,F>(TEXT("sinh"), &TVexMath<F>::Sinh);
	R.Fn<F,F>(TEXT("cosh"), &TVexMath<F>::Cosh);
	R.Fn<F,F>(TEXT("tanh"), &TVexMath<F>::Tanh);
	R.Fn<F,F>(TEXT("degrees"), &TVexMath<F>::Degrees);
	R.Fn<F,F>(TEXT("radians"), &TVexMath<F>::Radians);
	// 其他
	R.Fn<F,F>(TEXT("rint"), &TVexMath<F>::Rint);
	R.Fn<F,F>(TEXT("cbrt"), &TVexMath<F>::Cbrt);
	R.Fn<F,F>(TEXT("exp2"), &TVexMath<F>::Exp2);
	R.Fn<I,F>(TEXT("isnan"), &TVexMath<F>::IsNan);
	R.Fn<I,F>(TEXT("isinf"), &TVexMath<F>::IsInf);
	R.Fn<F,F>(TEXT("saturate"), &TVexMath<F>::Saturate);
	R.Fn<V,V>(TEXT("saturate"), &TVexMath<V>::Saturate);
	R.Fn<F,F>(TEXT("erf"), &TVexMath<F>::Erf);
}

// ============================================================================
// 数学函数 - 二元
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(MathBinary)
{
	auto& R = Registry;
	// pow
	R.Fn<F,F,F>(TEXT("pow"), &TVexMath2<F,F,F>::Pow);
	R.Fn<F,F,I>(TEXT("pow"), &TVexMath2<F,F,I>::Pow);
	R.Fn<F,I,F>(TEXT("pow"), &TVexMath2<F,I,F>::Pow);
	R.Fn<F,I,I>(TEXT("pow"), &TVexMath2<F,I,I>::Pow);
	// atan2
	R.Fn<F,F,F>(TEXT("atan2"), &TVexMath2<F,F,F>::Atan2);
	// min, max
	R.Fn<I,I,I>(TEXT("min"), &TVexMath2<I,I,I>::Min);
	R.Fn<F,F,F>(TEXT("min"), &TVexMath2<F,F,F>::Min);
	R.Fn<V,V,V>(TEXT("min"), &TVexMath2<V,V,V>::Min);
	R.Fn<I,I,I>(TEXT("max"), &TVexMath2<I,I,I>::Max);
	R.Fn<F,F,F>(TEXT("max"), &TVexMath2<F,F,F>::Max);
	R.Fn<V,V,V>(TEXT("max"), &TVexMath2<V,V,V>::Max);
	// fmod
	R.Fn<F,F,F>(TEXT("fmod"), &TVexMath2<F,F,F>::Fmod);
	// step
	R.Fn<F,F,F>(TEXT("step"), &TVexMath<F>::Step);
	// bias, gain
	R.Fn<F,F,F>(TEXT("bias"), &TVexMathExtra::Bias);
	R.Fn<F,F,F>(TEXT("gain"), &TVexMathExtra::Gain);
}

// ============================================================================
// 数学函数 - 三元及以上
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(MathTernary)
{
	auto& R = Registry;
	// clamp
	R.Fn<I,I,I,I>(TEXT("clamp"), &TVexMath3<I,I,I,I>::Clamp);
	R.Fn<F,F,F,F>(TEXT("clamp"), &TVexMath3<F,F,F,F>::Clamp);
	R.Fn<V,V,V,V>(TEXT("clamp"), &TVexMath3<V,V,V,V>::Clamp);
	// lerp
	R.Fn<F,F,F,F>(TEXT("lerp"), &TVexMath3<F,F,F,F>::Lerp);
	R.Fn<V,V,V,F>(TEXT("lerp"), &TVexMath3<V,V,V,F>::Lerp);
	R.Fn<P,P,P,F>(TEXT("lerp"), &TVexMath3<P,P,P,F>::Lerp);
	// smooth (smoothstep)
	R.Fn<F,F,F,F>(TEXT("smooth"), &TVexMath3<F,F,F,F>::Smooth);
	R.Fn<F,F,F,F>(TEXT("smoothstep"), &TVexMathExtra::SmoothStep);
	// spline
	R.Fn<F,F,AF>(TEXT("spline"), &TVexMathExtra::Spline);
	R.Fn<V,F,AV>(TEXT("spline"), &TVexMathExtra::SplineV);
	// fit
	R.Fn<F,F,F,F,F,F>(TEXT("fit"), &TVexFit<F,F,F,F,F,F>::Fit);
	R.Fn<F,F,F,F>(TEXT("fit01"), &TVexFit<F,F,F,F,F,F>::Fit01);
	// select
	R.Fn<I,I,I,I>(TEXT("select"), &TVexSelect::SelectI);
	R.Fn<F,I,F,F>(TEXT("select"), &TVexSelect::SelectF);
	R.Fn<V,I,V,V>(TEXT("select"), &TVexSelect::SelectV);
	R.Fn<S,I,S,S>(TEXT("select"), &TVexSelect::SelectS);
}

// ============================================================================
// 向量函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(VectorFunctions)
{
	auto& R = Registry;
	// length
	R.Fn<F,V>(TEXT("length"), &TVexVec<F,V>::Length);
	R.Fn<F,U>(TEXT("length"), &TVexVec<F,U>::Length);
	R.Fn<F,P>(TEXT("length"), &TVexVec<F,P>::Length);
	R.Fn<F,V>(TEXT("length2"), &TVexVec<F,V>::Length2);
	R.Fn<F,U>(TEXT("length2"), &TVexVec<F,U>::Length2);
	R.Fn<F,P>(TEXT("length2"), &TVexVec<F,P>::Length2);
	// normalize
	R.Fn<V,V>(TEXT("normalize"), &TVexVec<F,V>::Normalize);
	R.Fn<U,U>(TEXT("normalize"), &TVexVec<F,U>::Normalize);
	R.Fn<P,P>(TEXT("normalize"), &TVexVec<F,P>::Normalize);
	// dot
	R.Fn<F,V,V>(TEXT("dot"), &TVexVec2<F,V,V>::Dot);
	R.Fn<F,U,U>(TEXT("dot"), &TVexVec2<F,U,U>::Dot);
	R.Fn<F,P,P>(TEXT("dot"), &TVexVec2<F,P,P>::Dot);
	// cross
	R.Fn<V,V,V>(TEXT("cross"), &TVexVec2<V,V,V>::Cross);
	// distance
	R.Fn<F,V,V>(TEXT("distance"), &TVexVec2<F,V,V>::Distance);
	R.Fn<F,U,U>(TEXT("distance"), &TVexVec2<F,U,U>::Distance);
	R.Fn<F,V,V>(TEXT("distance2"), &TVexVec2<F,V,V>::Distance2);
	R.Fn<F,U,U>(TEXT("distance2"), &TVexVec2<F,U,U>::Distance2);
	// reflect, refract, project, angle
	R.Fn<V,V,V>(TEXT("reflect"), &TVexVec2<V,V,V>::Reflect);
	R.Fn<V,V,V,F>(TEXT("refract"), &TVexVecExtra::Refract);
	R.Fn<V,V,V>(TEXT("project"), &TVexVecExtra::Project);
	R.Fn<F,V,V>(TEXT("angle"), &TVexVecExtra::Angle);
	// set, getcomp, setcomp
	R.Fn<U,F,F>(TEXT("set"), &TVexSet::Vec2);
	R.Fn<V,F,F,F>(TEXT("set"), &TVexSet::Vec3);
	R.Fn<P,F,F,F,F>(TEXT("set"), &TVexSet::Vec4);
	R.Fn<F,V,I>(TEXT("getcomp"), &TVexGetComp::Vec3);
	R.Fn<F,U,I>(TEXT("getcomp"), &TVexGetComp::Vec2);
	R.Fn<F,P,I>(TEXT("getcomp"), &TVexGetComp::Vec4);
	R.Fn<Void,V,I,F>(TEXT("setcomp"), &TVexSetComp::Vec3);
	R.Fn<Void,U,I,F>(TEXT("setcomp"), &TVexSetComp::Vec2);
	R.Fn<Void,P,I,F>(TEXT("setcomp"), &TVexSetComp::Vec4);
}

// ============================================================================
// 随机函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(RandomFunctions)
{
	auto& R = Registry;
	R.Fn<F,I>(TEXT("rand"), &TVexRandom::RandFromSeed);
	R.Fn<F,F>(TEXT("rand"), &TVexRandom::RandFromFloat);
	R.Fn<F,V>(TEXT("rand"), &TVexRandom::RandFromVec);
	R.Fn<F,F,F>(TEXT("fit01"), &TVexRandom::Fit01);
	R.Fn<F,F,F,F>(TEXT("fit"), &TVexRandom::Fit3);
}

// ============================================================================
// 矩阵函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(MatrixFunctions)
{
	auto& R = Registry;
	// determinant
	R.Fn<F,M2>(TEXT("determinant"), &TVexMatrix<M2>::Determinant);
	R.Fn<F,M3>(TEXT("determinant"), &TVexMatrix<M3>::Determinant);
	R.Fn<F,M4>(TEXT("determinant"), &TVexMatrix<M4>::Determinant);
	// inverse
	R.Fn<M2,M2>(TEXT("invert"), &TVexMatrix<M2>::Inverse);
	R.Fn<M3,M3>(TEXT("invert"), &TVexMatrix<M3>::Inverse);
	R.Fn<M4,M4>(TEXT("invert"), &TVexMatrix<M4>::Inverse);
	// transpose
	R.Fn<M2,M2>(TEXT("transpose"), &TVexMatrix<M2>::Transpose);
	R.Fn<M3,M3>(TEXT("transpose"), &TVexMatrix<M3>::Transpose);
	R.Fn<M4,M4>(TEXT("transpose"), &TVexMatrix<M4>::Transpose);
	// identity
	R.Fn<M2>(TEXT("ident"), &TVexIdentity::Identity2);
	R.Fn<M3>(TEXT("ident"), &TVexIdentity::Identity3);
	R.Fn<M4>(TEXT("ident"), &TVexIdentity::Identity4);
	// trace
	R.Fn<F,M2>(TEXT("trace"), &TVexMatrix<M2>::Trace);
	R.Fn<F,M3>(TEXT("trace"), &TVexMatrix<M3>::Trace);
	R.Fn<F,M4>(TEXT("trace"), &TVexMatrix<M4>::Trace);
	// getcomp/setcomp
	R.Fn<F,M2,I,I>(TEXT("getcomp"), &TVexMatComp::GetComp2);
	R.Fn<F,M3,I,I>(TEXT("getcomp"), &TVexMatComp::GetComp3);
	R.Fn<F,M4,I,I>(TEXT("getcomp"), &TVexMatComp::GetComp4);
	R.Fn<Void,M2,I,I,F>(TEXT("setcomp"), &TVexMatComp::SetComp2);
	R.Fn<Void,M3,I,I,F>(TEXT("setcomp"), &TVexMatComp::SetComp3);
	R.Fn<Void,M4,I,I,F>(TEXT("setcomp"), &TVexMatComp::SetComp4);
	// outerproduct
	R.Fn<M2,U,U>(TEXT("outerproduct"), &TVexOuterProduct::Vec2);
	R.Fn<M3,V,V>(TEXT("outerproduct"), &TVexOuterProduct::Vec3);
	R.Fn<M4,P,P>(TEXT("outerproduct"), &TVexOuterProduct::Vec4);
	// transform
	R.Fn<M3,F,V>(TEXT("rotate"), &TVexTransform::Rotate3);
	R.Fn<M4,F,V>(TEXT("rotate"), &TVexTransform::Rotate4);
	R.Fn<M3,V>(TEXT("scale"), &TVexTransform::Scale3);
	R.Fn<M4,V>(TEXT("scale"), &TVexTransform::Scale4);
	R.Fn<M4,V>(TEXT("translate"), &TVexTransform::Translate4);
	R.Fn<M4,V,V,V>(TEXT("maketransform"), &TVexTransform::MakeTransform);
	R.Fn<M3,V,V,V>(TEXT("lookat"), &TVexTransform::LookAt);
	R.Fn<M3,V,V>(TEXT("dihedral"), &TVexTransform::Dihedral);
	R.Fn<V,V,M3>(TEXT("ptransform"), &TVexTransform::PTransform3);
	R.Fn<V,V,M4>(TEXT("ptransform"), &TVexTransform::PTransform4);
	R.Fn<V,V,M3>(TEXT("vtransform"), &TVexTransform::VTransform3);
	R.Fn<V,V,M4>(TEXT("vtransform"), &TVexTransform::VTransform4);
	R.Fn<V,V,M3>(TEXT("ntransform"), &TVexTransform::NTransform3);
	R.Fn<V,V,M4>(TEXT("ntransform"), &TVexTransform::NTransform4);
}

// ============================================================================
// 四元数函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(QuaternionFunctions)
{
	auto& R = Registry;
	R.Fn<P,F,V>(TEXT("quaternion"), &TVexQuaternion::FromAxisAngle);
	R.Fn<P,M3>(TEXT("quaternion"), &TVexQuaternion::FromMatrix3);
	R.Fn<M3,P>(TEXT("qconvert"), &TVexQuaternion::ToMatrix3);
	R.Fn<M4,P>(TEXT("qconvert"), &TVexQuaternion::ToMatrix4);
	R.Fn<P,P,P>(TEXT("qmultiply"), &TVexQuaternion::Multiply);
	R.Fn<P,P>(TEXT("qinvert"), &TVexQuaternion::Invert);
	R.Fn<P,P,P,F>(TEXT("slerp"), &TVexQuaternion::Slerp);
	R.Fn<P,V>(TEXT("eulertoquaternion"), &TVexQuaternion::FromEuler);
	R.Fn<V,P>(TEXT("quaterniontoeuler"), &TVexQuaternion::ToEuler);
	R.Fn<V,P,V>(TEXT("qrotate"), &TVexQuaternion::RotateVector);
}

// ============================================================================
// 高级变换函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(TransformAdvancedFunctions)
{
	auto& R = Registry;
	R.Fn<V,M3>(TEXT("eigenvalues"), &TVexTransformAdvanced::Eigenvalues);
	R.Fn<M4,V,V,V,V>(TEXT("instance"), &TVexTransformAdvanced::Instance);
}

// ============================================================================
// 采样函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(SampleFunctions)
{
	auto& R = Registry;
	R.Fn<V,F,F>(TEXT("sample_sphere_uniform"), &TVexSample::SampleSphereUniform);
	R.Fn<V,F,F,V>(TEXT("sample_hemisphere"), &TVexSample::SampleHemisphere);
	R.Fn<V,F,F,V>(TEXT("sample_cosine_hemisphere"), &TVexSample::SampleCosineHemisphere);
	R.Fn<U,F>(TEXT("sample_circle_uniform"), &TVexSample::SampleCircleUniform);
	R.Fn<U,F,F>(TEXT("sample_disk_uniform"), &TVexSample::SampleDiskUniform);
	R.Fn<V,F,F,V,F>(TEXT("sample_direction_cone"), &TVexSample::SampleDirectionCone);
	R.Fn<P,F,F,F>(TEXT("sample_hypersphere_uniform"), &TVexSample::SampleHypersphereUniform);
}

// ============================================================================
// 高级数学函数
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(AdvancedMathFunctions)
{
	auto& R = Registry;
	R.Fn<AF,F,F,F,F>(TEXT("solvecubic"), &TVexMathAdvanced::SolveCubic);
	R.Fn<AF,F,F,F>(TEXT("solvequadratic"), &TVexMathAdvanced::SolveQuadratic);
	R.Fn<I,V,V,V,F>(TEXT("planesphereintersect"), &TVexMathAdvanced::PlaneSphereIntersect);
	R.Fn<F,V,V,V,V>(TEXT("planerayintersect"), &TVexMathAdvanced::PlaneRayIntersect);
	R.Fn<F,V,V,V,F>(TEXT("raysphereintersect"), &TVexMathAdvanced::RaySphereIntersect);
	R.Fn<V,F,F,F>(TEXT("hsvtorgb"), &TVexMathAdvanced::HSVToRGB);
	R.Fn<V,F,F,F>(TEXT("rgbtohsv"), &TVexMathAdvanced::RGBToHSV);
	R.Fn<V,V>(TEXT("hsvtorgb"), &TVexMathAdvanced::HSVToRGBV);
	R.Fn<V,V>(TEXT("rgbtohsv"), &TVexMathAdvanced::RGBToHSVV);
	R.Fn<F,V>(TEXT("luminance"), &TVexMathAdvanced::Luminance);
	R.Fn<V,V>(TEXT("complement"), &TVexMathAdvanced::Complement);
}
