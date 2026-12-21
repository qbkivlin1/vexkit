// Copyright VexKit. All Rights Reserved.
// VexKit - 函数静态注册
// 使用 VEXKIT_REGISTER_FUNCTIONS 宏在各模块中注册函数

#include "VexKitFunctionRegistry.h"

// 类型别名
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
using AM2 = TArray<FVexKit_Mat2>;
using AM3 = TArray<FVexKit_Mat3>;
using AM4 = TArray<FVexKit_Mat4>;
using AVoid = TArray<FVexKit_Void>;

// ============================================================================
// Int64 运算符
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(IntOperators)
{
	auto& R = Registry;
	// 算术
	R.Op<I,I,I>(TEXT("OP_PLUS"), &TVexOp<I,I,I>::Add);
	R.Op<I,I,I>(TEXT("OP_MINUS"), &TVexOp<I,I,I>::Sub);
	R.Op<I,I,I>(TEXT("OP_STAR"), &TVexOp<I,I,I>::Mul);
	R.Op<I,I,I>(TEXT("OP_SLASH"), &TVexOp<I,I,I>::Div);
	R.Op<I,I,I>(TEXT("OP_MOD"), &TVexOp<I,I,I>::Mod);
	// 比较
	R.Op<I,I,I>(TEXT("OP_EQUAL_EQUAL"), &TVexOp<I,I,I>::Equal);
	R.Op<I,I,I>(TEXT("OP_BANG_EQUAL"), &TVexOp<I,I,I>::NotEqual);
	R.Op<I,I,I>(TEXT("OP_GREATER"), &TVexOp<I,I,I>::Greater);
	R.Op<I,I,I>(TEXT("OP_GREATER_EQUAL"), &TVexOp<I,I,I>::GreaterEqual);
	R.Op<I,I,I>(TEXT("OP_LESS"), &TVexOp<I,I,I>::Less);
	R.Op<I,I,I>(TEXT("OP_LESS_EQUAL"), &TVexOp<I,I,I>::LessEqual);
	// 位运算
	R.Op<I,I,I>(TEXT("OP_BITWISE_AND"), &TVexOp<I,I,I>::BitAnd);
	R.Op<I,I,I>(TEXT("OP_BITWISE_OR"), &TVexOp<I,I,I>::BitOr);
	R.Op<I,I,I>(TEXT("OP_BITWISE_XOR"), &TVexOp<I,I,I>::BitXor);
	// 逻辑
	// R.Op<I,I,I>(TEXT("OP_LOGIC_AND"), &TVexOp<I,I,I>::LogicAnd);
	// R.Op<I,I,I>(TEXT("OP_LOGIC_OR"), &TVexOp<I,I,I>::LogicOr);
	// 一元
	R.Op<I,I>(TEXT("OP_MINUS_UNARY"), &TVexUnaryOp<I,I>::Negate);
	R.Op<I,I>(TEXT("OP_BANG"), &TVexUnaryOp<I,I>::LogicNot);
	R.Op<I,I>(TEXT("OP_TILDE"), &TVexUnaryOp<I,I>::BitNot);
	R.Op<I,I>(TEXT("OP_PLUS_PLUS"), &TVexUnaryOp<I,I>::PreInc);
	R.Op<I,I>(TEXT("OP_MINUS_MINUS"), &TVexUnaryOp<I,I>::PreDec);
	R.Op<I,I>(TEXT("OP_PLUS_PLUS_RIGHT"), &TVexUnaryOp<I,I>::PostInc);
	R.Op<I,I>(TEXT("OP_MINUS_MINUS_RIGHT"), &TVexUnaryOp<I,I>::PostDec);
	// 赋值
	R.OpRef<Void,I,I>(TEXT("OP_EQUAL"), &TVexAssignOp<Void,I,I>::Assign);
	R.OpRef<Void,I,I>(TEXT("OP_PLUS_EQUAL"), &TVexAssignOp<Void,I,I>::AddAssign);
	R.OpRef<Void,I,I>(TEXT("OP_MINUS_EQUAL"), &TVexAssignOp<Void,I,I>::SubAssign);
	R.OpRef<Void,I,I>(TEXT("OP_STAR_EQUAL"), &TVexAssignOp<Void,I,I>::MulAssign);
	R.OpRef<Void,I,I>(TEXT("OP_SLASH_EQUAL"), &TVexAssignOp<Void,I,I>::DivAssign);
	R.OpRef<Void,I,I>(TEXT("OP_MOD_EQUAL"), &TVexAssignOp<Void,I,I>::ModAssign);
	R.OpRef<Void,I,I>(TEXT("OP_BITWISE_AND_EQUAL"), &TVexAssignOp<Void,I,I>::BitAndAssign);
	R.OpRef<Void,I,I>(TEXT("OP_BITWISE_OR_EQUAL"), &TVexAssignOp<Void,I,I>::BitOrAssign);
	R.OpRef<Void,I,I>(TEXT("OP_BITWISE_XOR_EQUAL"), &TVexAssignOp<Void,I,I>::BitXorAssign);
}

// ============================================================================
// Double 运算符
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(DoubleOperators)
{
	auto& R = Registry;
	// 算术
	R.Op<F,F,F>(TEXT("OP_PLUS"), &TVexOp<F,F,F>::Add);
	R.Op<F,F,F>(TEXT("OP_MINUS"), &TVexOp<F,F,F>::Sub);
	R.Op<F,F,F>(TEXT("OP_STAR"), &TVexOp<F,F,F>::Mul);
	R.Op<F,F,F>(TEXT("OP_SLASH"), &TVexOp<F,F,F>::Div);
	R.Op<F,F,F>(TEXT("OP_MOD"), &TVexOp<F,F,F>::Mod);
	// 比较
	R.Op<I,F,F>(TEXT("OP_EQUAL_EQUAL"), &TVexOp<I,F,F>::Equal);
	R.Op<I,F,F>(TEXT("OP_BANG_EQUAL"), &TVexOp<I,F,F>::NotEqual);
	R.Op<I,F,F>(TEXT("OP_GREATER"), &TVexOp<I,F,F>::Greater);
	R.Op<I,F,F>(TEXT("OP_GREATER_EQUAL"), &TVexOp<I,F,F>::GreaterEqual);
	R.Op<I,F,F>(TEXT("OP_LESS"), &TVexOp<I,F,F>::Less);
	R.Op<I,F,F>(TEXT("OP_LESS_EQUAL"), &TVexOp<I,F,F>::LessEqual);
	// 逻辑
	// R.Op<I,F,F>(TEXT("OP_LOGIC_AND"), &TVexOp<I,F,F>::LogicAnd);
	// R.Op<I,F,F>(TEXT("OP_LOGIC_OR"), &TVexOp<I,F,F>::LogicOr);
	// 一元
	R.Op<F,F>(TEXT("OP_MINUS_UNARY"), &TVexUnaryOp<F,F>::Negate);
	R.Op<I,F>(TEXT("OP_BANG"), &TVexUnaryOp<I,F>::LogicNot);
	R.Op<F,F>(TEXT("OP_PLUS_PLUS"), &TVexUnaryOp<F,F>::PreInc);
	R.Op<F,F>(TEXT("OP_MINUS_MINUS"), &TVexUnaryOp<F,F>::PreDec);
	R.Op<F,F>(TEXT("OP_PLUS_PLUS_RIGHT"), &TVexUnaryOp<F,F>::PostInc);
	R.Op<F,F>(TEXT("OP_MINUS_MINUS_RIGHT"), &TVexUnaryOp<F,F>::PostDec);
	// 赋值
	R.OpRef<Void,F,F>(TEXT("OP_EQUAL"), &TVexAssignOp<Void,F,F>::Assign);
	R.OpRef<Void,F,F>(TEXT("OP_PLUS_EQUAL"), &TVexAssignOp<Void,F,F>::AddAssign);
	R.OpRef<Void,F,F>(TEXT("OP_MINUS_EQUAL"), &TVexAssignOp<Void,F,F>::SubAssign);
	R.OpRef<Void,F,F>(TEXT("OP_STAR_EQUAL"), &TVexAssignOp<Void,F,F>::MulAssign);
	R.OpRef<Void,F,F>(TEXT("OP_SLASH_EQUAL"), &TVexAssignOp<Void,F,F>::DivAssign);
}

// ============================================================================
// 混合类型运算符 (Int64 <-> Double)
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(MixedOperators)
{
	auto& R = Registry;
	R.Op<F,I,F>(TEXT("OP_PLUS"), &TVexOp<F,I,F>::Add);
	R.Op<F,I,F>(TEXT("OP_MINUS"), &TVexOp<F,I,F>::Sub);
	R.Op<F,I,F>(TEXT("OP_STAR"), &TVexOp<F,I,F>::Mul);
	R.Op<F,I,F>(TEXT("OP_SLASH"), &TVexOp<F,I,F>::Div);
	R.Op<F,F,I>(TEXT("OP_PLUS"), &TVexOp<F,F,I>::Add);
	R.Op<F,F,I>(TEXT("OP_MINUS"), &TVexOp<F,F,I>::Sub);
	R.Op<F,F,I>(TEXT("OP_STAR"), &TVexOp<F,F,I>::Mul);
	R.Op<F,F,I>(TEXT("OP_SLASH"), &TVexOp<F,F,I>::Div);
	R.Op<I,I,F>(TEXT("OP_EQUAL_EQUAL"), &TVexOp<I,I,F>::Equal);
	R.Op<I,F,I>(TEXT("OP_EQUAL_EQUAL"), &TVexOp<I,F,I>::Equal);
	R.Op<I,I,F>(TEXT("OP_BANG_EQUAL"), &TVexOp<I,I,F>::NotEqual);
	R.Op<I,F,I>(TEXT("OP_BANG_EQUAL"), &TVexOp<I,F,I>::NotEqual);
	R.Op<I,I,F>(TEXT("OP_GREATER"), &TVexOp<I,I,F>::Greater);
	R.Op<I,F,I>(TEXT("OP_GREATER"), &TVexOp<I,F,I>::Greater);
	R.Op<I,I,F>(TEXT("OP_LESS"), &TVexOp<I,I,F>::Less);
	R.Op<I,F,I>(TEXT("OP_LESS"), &TVexOp<I,F,I>::Less);
}

// ============================================================================
// 类型转换
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(Conversions)
{
	auto& R = Registry;
	// 基本类型互转
	R.Conv<I,F>(TEXT("CONV"), &TVexConv<I,F>::Convert);
	R.Conv<F,I>(TEXT("CONV"), &TVexConv<F,I>::Convert);
	R.Conv<S,I>(TEXT("CONV"), &TVexConv<S,I>::Convert);
	R.Conv<S,F>(TEXT("CONV"), &TVexConv<S,F>::Convert);
	R.Conv<I,S>(TEXT("CONV"), &TVexConv<I,S>::Convert);
	R.Conv<F,S>(TEXT("CONV"), &TVexConv<F,S>::Convert);
	// Scalar -> Vector
	R.Conv<V,F>(TEXT("CONV"), &TVexConv<V,F>::Convert);
	R.Conv<V,I>(TEXT("CONV"), &TVexConv<V,I>::Convert);
	R.Conv<U,F>(TEXT("CONV"), &TVexConv<U,F>::Convert);
	R.Conv<U,I>(TEXT("CONV"), &TVexConv<U,I>::Convert);
	R.Conv<P,F>(TEXT("CONV"), &TVexConv<P,F>::Convert);
	R.Conv<P,I>(TEXT("CONV"), &TVexConv<P,I>::Convert);
	// Vector 互转
	R.Conv<V,P>(TEXT("CONV"), &TVexConv<V,P>::Convert);
	R.Conv<P,V>(TEXT("CONV"), &TVexConv<P,V>::Convert);
	R.Conv<V,U>(TEXT("CONV"), &TVexConv<V,U>::Convert);
	R.Conv<U,V>(TEXT("CONV"), &TVexConv<U,V>::Convert);
	R.Conv<P,U>(TEXT("CONV"), &TVexConv<P,U>::Convert);
	R.Conv<U,P>(TEXT("CONV"), &TVexConv<U,P>::Convert);
	// String -> Vector
	R.Conv<V,S>(TEXT("CONV"), &TVexConv<V,S>::Convert);
	R.Conv<U,S>(TEXT("CONV"), &TVexConv<U,S>::Convert);
	R.Conv<P,S>(TEXT("CONV"), &TVexConv<P,S>::Convert);
	// Vector -> String
	R.Conv<S,V>(TEXT("CONV"), &TVexConv<S,V>::Convert);
	R.Conv<S,U>(TEXT("CONV"), &TVexConv<S,U>::Convert);
	R.Conv<S,P>(TEXT("CONV"), &TVexConv<S,P>::Convert);
	// Matrix 互转
	R.Conv<M3,M2>(TEXT("CONV"), &TVexConv<M3,M2>::Convert);
	R.Conv<M4,M2>(TEXT("CONV"), &TVexConv<M4,M2>::Convert);
	R.Conv<M2,M3>(TEXT("CONV"), &TVexConv<M2,M3>::Convert);
	R.Conv<M4,M3>(TEXT("CONV"), &TVexConv<M4,M3>::Convert);
	R.Conv<M2,M4>(TEXT("CONV"), &TVexConv<M2,M4>::Convert);
	R.Conv<M3,M4>(TEXT("CONV"), &TVexConv<M3,M4>::Convert);
	// Matrix -> String
	R.Conv<S,M2>(TEXT("CONV"), &TVexConv<S,M2>::Convert);
	R.Conv<S,M3>(TEXT("CONV"), &TVexConv<S,M3>::Convert);
	R.Conv<S,M4>(TEXT("CONV"), &TVexConv<S,M4>::Convert);
}

// ============================================================================
// Vector 运算符
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(VectorOperators)
{
	auto& R = Registry;
	// Vector3
	R.Op<V,V,V>(TEXT("OP_PLUS"), &TVexOp<V,V,V>::Add);
	R.Op<V,V,V>(TEXT("OP_MINUS"), &TVexOp<V,V,V>::Sub);
	R.Op<V,V,V>(TEXT("OP_STAR"), &TVexOp<V,V,V>::Mul);
	R.Op<V,V,V>(TEXT("OP_SLASH"), &TVexOp<V,V,V>::Div);
	R.Op<V,V,F>(TEXT("OP_STAR"), &TVexOp<V,V,F>::Mul);
	R.Op<V,F,V>(TEXT("OP_STAR"), &TVexOp<V,F,V>::Mul);
	R.Op<V,V,I>(TEXT("OP_STAR"), &TVexOp<V,V,I>::Mul);
	R.Op<V,I,V>(TEXT("OP_STAR"), &TVexOp<V,I,V>::Mul);
	R.Op<V,V,F>(TEXT("OP_SLASH"), &TVexOp<V,V,F>::Div);
	R.Op<V,V,I>(TEXT("OP_SLASH"), &TVexOp<V,V,I>::Div);
	R.Op<V,V>(TEXT("OP_MINUS_UNARY"), &TVexUnaryOp<V,V>::Negate);
	R.OpRef<Void,V,V>(TEXT("OP_EQUAL"), &TVexAssignOp<Void,V,V>::Assign);
	R.OpRef<Void,V,AVoid>(TEXT("OP_EQUAL"), &TVexDefaultConstruct<V>::Assign); // vector v = {}
	R.OpRef<Void,V,V>(TEXT("OP_PLUS_EQUAL"), &TVexAssignOp<Void,V,V>::AddAssign);
	R.OpRef<Void,V,V>(TEXT("OP_MINUS_EQUAL"), &TVexAssignOp<Void,V,V>::SubAssign);
	R.OpRef<Void,V,F>(TEXT("OP_STAR_EQUAL"), &TVexAssignOp<Void,V,F>::MulAssign);
	R.OpRef<Void,V,F>(TEXT("OP_SLASH_EQUAL"), &TVexAssignOp<Void,V,F>::DivAssign);
	R.OpRef<Void,V,I>(TEXT("OP_STAR_EQUAL"), &TVexAssignOp<Void,V,I>::MulAssign);
	R.OpRef<Void,V,I>(TEXT("OP_SLASH_EQUAL"), &TVexAssignOp<Void,V,I>::DivAssign);
	R.Op<I,V,V>(TEXT("OP_EQUAL_EQUAL"), &TVexOp<I,V,V>::Equal);
	R.Op<I,V,V>(TEXT("OP_BANG_EQUAL"), &TVexOp<I,V,V>::NotEqual);
	// Vector2D
	R.Op<U,U,U>(TEXT("OP_PLUS"), &TVexOp<U,U,U>::Add);
	R.Op<U,U,U>(TEXT("OP_MINUS"), &TVexOp<U,U,U>::Sub);
	R.Op<U,U,U>(TEXT("OP_STAR"), &TVexOp<U,U,U>::Mul);
	R.Op<U,U,U>(TEXT("OP_SLASH"), &TVexOp<U,U,U>::Div);
	R.Op<U,U,F>(TEXT("OP_STAR"), &TVexOp<U,U,F>::Mul);
	R.Op<U,F,U>(TEXT("OP_STAR"), &TVexOp<U,F,U>::Mul);
	R.Op<U,U,I>(TEXT("OP_STAR"), &TVexOp<U,U,I>::Mul);
	R.Op<U,I,U>(TEXT("OP_STAR"), &TVexOp<U,I,U>::Mul);
	R.Op<U,U,F>(TEXT("OP_SLASH"), &TVexOp<U,U,F>::Div);
	R.Op<U,U,I>(TEXT("OP_SLASH"), &TVexOp<U,U,I>::Div);
	R.Op<U,U>(TEXT("OP_MINUS_UNARY"), &TVexUnaryOp<U,U>::Negate);
	R.OpRef<Void,U,U>(TEXT("OP_EQUAL"), &TVexAssignOp<Void,U,U>::Assign);
	R.OpRef<Void,U,AVoid>(TEXT("OP_EQUAL"), &TVexDefaultConstruct<U>::Assign); // vector2 u = {}
	R.OpRef<Void,U,U>(TEXT("OP_PLUS_EQUAL"), &TVexAssignOp<Void,U,U>::AddAssign);
	R.OpRef<Void,U,U>(TEXT("OP_MINUS_EQUAL"), &TVexAssignOp<Void,U,U>::SubAssign);
	R.OpRef<Void,U,F>(TEXT("OP_STAR_EQUAL"), &TVexAssignOp<Void,U,F>::MulAssign);
	R.OpRef<Void,U,F>(TEXT("OP_SLASH_EQUAL"), &TVexAssignOp<Void,U,F>::DivAssign);
	R.OpRef<Void,U,I>(TEXT("OP_STAR_EQUAL"), &TVexAssignOp<Void,U,I>::MulAssign);
	R.OpRef<Void,U,I>(TEXT("OP_SLASH_EQUAL"), &TVexAssignOp<Void,U,I>::DivAssign);
	R.Op<I,U,U>(TEXT("OP_EQUAL_EQUAL"), &TVexOp<I,U,U>::Equal);
	R.Op<I,U,U>(TEXT("OP_BANG_EQUAL"), &TVexOp<I,U,U>::NotEqual);
	// Vector4
	R.Op<P,P,P>(TEXT("OP_PLUS"), &TVexOp<P,P,P>::Add);
	R.Op<P,P,P>(TEXT("OP_MINUS"), &TVexOp<P,P,P>::Sub);
	R.Op<P,P,P>(TEXT("OP_STAR"), &TVexOp<P,P,P>::Mul);
	R.Op<P,P,P>(TEXT("OP_SLASH"), &TVexOp<P,P,P>::Div);
	R.Op<P,P,F>(TEXT("OP_STAR"), &TVexOp<P,P,F>::Mul);
	R.Op<P,F,P>(TEXT("OP_STAR"), &TVexOp<P,F,P>::Mul);
	R.Op<P,P,I>(TEXT("OP_STAR"), &TVexOp<P,P,I>::Mul);
	R.Op<P,I,P>(TEXT("OP_STAR"), &TVexOp<P,I,P>::Mul);
	R.Op<P,P,F>(TEXT("OP_SLASH"), &TVexOp<P,P,F>::Div);
	R.Op<P,P,I>(TEXT("OP_SLASH"), &TVexOp<P,P,I>::Div);
	R.Op<P,P>(TEXT("OP_MINUS_UNARY"), &TVexUnaryOp<P,P>::Negate);
	R.OpRef<Void,P,P>(TEXT("OP_EQUAL"), &TVexAssignOp<Void,P,P>::Assign);
	R.OpRef<Void,P,AVoid>(TEXT("OP_EQUAL"), &TVexDefaultConstruct<P>::Assign); // vector4 p = {}
	R.OpRef<Void,P,P>(TEXT("OP_PLUS_EQUAL"), &TVexAssignOp<Void,P,P>::AddAssign);
	R.OpRef<Void,P,P>(TEXT("OP_MINUS_EQUAL"), &TVexAssignOp<Void,P,P>::SubAssign);
	R.OpRef<Void,P,F>(TEXT("OP_STAR_EQUAL"), &TVexAssignOp<Void,P,F>::MulAssign);
	R.OpRef<Void,P,F>(TEXT("OP_SLASH_EQUAL"), &TVexAssignOp<Void,P,F>::DivAssign);
	R.OpRef<Void,P,I>(TEXT("OP_STAR_EQUAL"), &TVexAssignOp<Void,P,I>::MulAssign);
	R.OpRef<Void,P,I>(TEXT("OP_SLASH_EQUAL"), &TVexAssignOp<Void,P,I>::DivAssign);
	R.Op<I,P,P>(TEXT("OP_EQUAL_EQUAL"), &TVexOp<I,P,P>::Equal);
	R.Op<I,P,P>(TEXT("OP_BANG_EQUAL"), &TVexOp<I,P,P>::NotEqual);
}

// ============================================================================
// String 运算符
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(StringOperators)
{
	auto& R = Registry;
	R.Op<S,S,S>(TEXT("OP_PLUS"), &TVexOp<S,S,S>::Add);
	R.OpRef<Void,S,S>(TEXT("OP_EQUAL"), &TVexAssignOp<Void,S,S>::Assign);
	R.OpRef<Void,S,S>(TEXT("OP_PLUS_EQUAL"), &TVexAssignOp<Void,S,S>::AddAssign);
	R.Op<I,S,S>(TEXT("OP_EQUAL_EQUAL"), &TVexOp<I,S,S>::Equal);
	R.Op<I,S,S>(TEXT("OP_BANG_EQUAL"), &TVexOp<I,S,S>::NotEqual);
	R.Op<I,S,S>(TEXT("OP_GREATER"), &TVexOp<I,S,S>::Greater);
	R.Op<I,S,S>(TEXT("OP_LESS"), &TVexOp<I,S,S>::Less);
}

// ============================================================================
// Matrix 运算符
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(MatrixOperators)
{
	auto& R = Registry;
	// Matrix2
	R.Op<M2,M2,M2>(TEXT("OP_PLUS"), &TVexOp<M2,M2,M2>::Add);
	R.Op<M2,M2,M2>(TEXT("OP_MINUS"), &TVexOp<M2,M2,M2>::Sub);
	R.Op<M2,M2,M2>(TEXT("OP_STAR"), &TVexOp<M2,M2,M2>::Mul);
	R.Op<M2,M2,F>(TEXT("OP_STAR"), &TVexOp<M2,M2,F>::Mul);
	R.Op<M2,F,M2>(TEXT("OP_STAR"), &TVexOp<M2,F,M2>::Mul);
	R.Op<M2,M2,I>(TEXT("OP_STAR"), &TVexOp<M2,M2,I>::Mul);
	R.Op<M2,I,M2>(TEXT("OP_STAR"), &TVexOp<M2,I,M2>::Mul);
	R.Op<M2,M2,F>(TEXT("OP_SLASH"), &TVexOp<M2,M2,F>::Div);
	R.Op<M2,M2,I>(TEXT("OP_SLASH"), &TVexOp<M2,M2,I>::Div);
	R.Op<U,M2,U>(TEXT("OP_STAR"), &TVexMatVec<U,M2,U>::Mul);
	R.Op<M2,M2>(TEXT("OP_MINUS_UNARY"), &TVexUnaryOp<M2,M2>::Negate);
	R.OpRef<Void,M2,M2>(TEXT("OP_EQUAL"), &TVexAssignOp<Void,M2,M2>::Assign);
	R.OpRef<Void,M2,AVoid>(TEXT("OP_EQUAL"), &TVexDefaultConstruct<M2>::Assign); // matrix2 m = {}
	R.OpRef<Void,M2,M2>(TEXT("OP_PLUS_EQUAL"), &TVexAssignOp<Void,M2,M2>::AddAssign);
	R.OpRef<Void,M2,M2>(TEXT("OP_MINUS_EQUAL"), &TVexAssignOp<Void,M2,M2>::SubAssign);
	R.OpRef<Void,M2,M2>(TEXT("OP_STAR_EQUAL"), &TVexAssignOp<Void,M2,M2>::MulAssign);
	R.OpRef<Void,M2,F>(TEXT("OP_STAR_EQUAL"), &TVexAssignOp<Void,M2,F>::MulAssign);
	R.OpRef<Void,M2,F>(TEXT("OP_SLASH_EQUAL"), &TVexAssignOp<Void,M2,F>::DivAssign);
	R.Op<I,M2,M2>(TEXT("OP_EQUAL_EQUAL"), &TVexOp<I,M2,M2>::Equal);
	R.Op<I,M2,M2>(TEXT("OP_BANG_EQUAL"), &TVexOp<I,M2,M2>::NotEqual);
	// Matrix3
	R.Op<M3,M3,M3>(TEXT("OP_PLUS"), &TVexOp<M3,M3,M3>::Add);
	R.Op<M3,M3,M3>(TEXT("OP_MINUS"), &TVexOp<M3,M3,M3>::Sub);
	R.Op<M3,M3,M3>(TEXT("OP_STAR"), &TVexOp<M3,M3,M3>::Mul);
	R.Op<M3,M3,F>(TEXT("OP_STAR"), &TVexOp<M3,M3,F>::Mul);
	R.Op<M3,F,M3>(TEXT("OP_STAR"), &TVexOp<M3,F,M3>::Mul);
	R.Op<M3,M3,I>(TEXT("OP_STAR"), &TVexOp<M3,M3,I>::Mul);
	R.Op<M3,I,M3>(TEXT("OP_STAR"), &TVexOp<M3,I,M3>::Mul);
	R.Op<M3,M3,F>(TEXT("OP_SLASH"), &TVexOp<M3,M3,F>::Div);
	R.Op<M3,M3,I>(TEXT("OP_SLASH"), &TVexOp<M3,M3,I>::Div);
	R.Op<V,M3,V>(TEXT("OP_STAR"), &TVexMatVec<V,M3,V>::Mul);
	R.Op<M3,M3>(TEXT("OP_MINUS_UNARY"), &TVexUnaryOp<M3,M3>::Negate);
	R.OpRef<Void,M3,M3>(TEXT("OP_EQUAL"), &TVexAssignOp<Void,M3,M3>::Assign);
	R.OpRef<Void,M3,AVoid>(TEXT("OP_EQUAL"), &TVexDefaultConstruct<M3>::Assign); // matrix3 m = {}
	R.OpRef<Void,M3,M3>(TEXT("OP_PLUS_EQUAL"), &TVexAssignOp<Void,M3,M3>::AddAssign);
	R.OpRef<Void,M3,M3>(TEXT("OP_MINUS_EQUAL"), &TVexAssignOp<Void,M3,M3>::SubAssign);
	R.OpRef<Void,M3,M3>(TEXT("OP_STAR_EQUAL"), &TVexAssignOp<Void,M3,M3>::MulAssign);
	R.OpRef<Void,M3,F>(TEXT("OP_STAR_EQUAL"), &TVexAssignOp<Void,M3,F>::MulAssign);
	R.OpRef<Void,M3,F>(TEXT("OP_SLASH_EQUAL"), &TVexAssignOp<Void,M3,F>::DivAssign);
	R.Op<I,M3,M3>(TEXT("OP_EQUAL_EQUAL"), &TVexOp<I,M3,M3>::Equal);
	R.Op<I,M3,M3>(TEXT("OP_BANG_EQUAL"), &TVexOp<I,M3,M3>::NotEqual);
	// Matrix4
	R.Op<M4,M4,M4>(TEXT("OP_PLUS"), &TVexOp<M4,M4,M4>::Add);
	R.Op<M4,M4,M4>(TEXT("OP_MINUS"), &TVexOp<M4,M4,M4>::Sub);
	R.Op<M4,M4,M4>(TEXT("OP_STAR"), &TVexOp<M4,M4,M4>::Mul);
	R.Op<M4,M4,F>(TEXT("OP_STAR"), &TVexOp<M4,M4,F>::Mul);
	R.Op<M4,F,M4>(TEXT("OP_STAR"), &TVexOp<M4,F,M4>::Mul);
	R.Op<M4,M4,I>(TEXT("OP_STAR"), &TVexOp<M4,M4,I>::Mul);
	R.Op<M4,I,M4>(TEXT("OP_STAR"), &TVexOp<M4,I,M4>::Mul);
	R.Op<M4,M4,F>(TEXT("OP_SLASH"), &TVexOp<M4,M4,F>::Div);
	R.Op<M4,M4,I>(TEXT("OP_SLASH"), &TVexOp<M4,M4,I>::Div);
	R.Op<P,M4,P>(TEXT("OP_STAR"), &TVexMatVec<P,M4,P>::Mul);
	R.Op<M4,M4>(TEXT("OP_MINUS_UNARY"), &TVexUnaryOp<M4,M4>::Negate);
	R.OpRef<Void,M4,M4>(TEXT("OP_EQUAL"), &TVexAssignOp<Void,M4,M4>::Assign);
	R.OpRef<Void,M4,AVoid>(TEXT("OP_EQUAL"), &TVexDefaultConstruct<M4>::Assign); // matrix4 m = {}
	R.OpRef<Void,M4,M4>(TEXT("OP_PLUS_EQUAL"), &TVexAssignOp<Void,M4,M4>::AddAssign);
	R.OpRef<Void,M4,M4>(TEXT("OP_MINUS_EQUAL"), &TVexAssignOp<Void,M4,M4>::SubAssign);
	R.OpRef<Void,M4,M4>(TEXT("OP_STAR_EQUAL"), &TVexAssignOp<Void,M4,M4>::MulAssign);
	R.OpRef<Void,M4,F>(TEXT("OP_STAR_EQUAL"), &TVexAssignOp<Void,M4,F>::MulAssign);
	R.OpRef<Void,M4,F>(TEXT("OP_SLASH_EQUAL"), &TVexAssignOp<Void,M4,F>::DivAssign);
	R.Op<I,M4,M4>(TEXT("OP_EQUAL_EQUAL"), &TVexOp<I,M4,M4>::Equal);
	R.Op<I,M4,M4>(TEXT("OP_BANG_EQUAL"), &TVexOp<I,M4,M4>::NotEqual);
}

// ============================================================================
// 数组运算符
// ============================================================================
VEXKIT_REGISTER_FUNCTIONS(ArrayOperators)
{
	auto& R = Registry;
	// 赋值
	R.OpRef<Void,AI,AI>(TEXT("OP_EQUAL"), &TVexAssignOp<Void,AI,AI>::Assign);
	R.OpRef<Void,AF,AF>(TEXT("OP_EQUAL"), &TVexAssignOp<Void,AF,AF>::Assign);
	R.OpRef<Void,AS,AS>(TEXT("OP_EQUAL"), &TVexAssignOp<Void,AS,AS>::Assign);
	R.OpRef<Void,AV,AV>(TEXT("OP_EQUAL"), &TVexAssignOp<Void,AV,AV>::Assign);
	R.OpRef<Void,AU,AU>(TEXT("OP_EQUAL"), &TVexAssignOp<Void,AU,AU>::Assign);
	R.OpRef<Void,AP,AP>(TEXT("OP_EQUAL"), &TVexAssignOp<Void,AP,AP>::Assign);
	R.OpRef<Void,AM2,AM2>(TEXT("OP_EQUAL"), &TVexAssignOp<Void,AM2,AM2>::Assign);
	R.OpRef<Void,AM3,AM3>(TEXT("OP_EQUAL"), &TVexAssignOp<Void,AM3,AM3>::Assign);
	R.OpRef<Void,AM4,AM4>(TEXT("OP_EQUAL"), &TVexAssignOp<Void,AM4,AM4>::Assign);
	// 数组清空赋值（用于 int[] arr = {} 这种语法）
	R.OpRef<Void,AI,AVoid>(TEXT("OP_EQUAL"), &TVexArrayClear<AI>::Clear);
	R.OpRef<Void,AF,AVoid>(TEXT("OP_EQUAL"), &TVexArrayClear<AF>::Clear);
	R.OpRef<Void,AS,AVoid>(TEXT("OP_EQUAL"), &TVexArrayClear<AS>::Clear);
	R.OpRef<Void,AV,AVoid>(TEXT("OP_EQUAL"), &TVexArrayClear<AV>::Clear);
	R.OpRef<Void,AU,AVoid>(TEXT("OP_EQUAL"), &TVexArrayClear<AU>::Clear);
	R.OpRef<Void,AP,AVoid>(TEXT("OP_EQUAL"), &TVexArrayClear<AP>::Clear);
	R.OpRef<Void,AM2,AVoid>(TEXT("OP_EQUAL"), &TVexArrayClear<AM2>::Clear);
	R.OpRef<Void,AM3,AVoid>(TEXT("OP_EQUAL"), &TVexArrayClear<AM3>::Clear);
	R.OpRef<Void,AM4,AVoid>(TEXT("OP_EQUAL"), &TVexArrayClear<AM4>::Clear);
	// 数组索引 - 返回元素指针（int64）
	R.Index<I,AI,I>(TEXT("INDEX"), &TVexArrayIndex<AI,I>::Get);
	R.Index<I,AF,I>(TEXT("INDEX"), &TVexArrayIndex<AF,F>::Get);
	R.Index<I,AS,I>(TEXT("INDEX"), &TVexArrayIndex<AS,S>::Get);
	R.Index<I,AV,I>(TEXT("INDEX"), &TVexArrayIndex<AV,V>::Get);
	R.Index<I,AU,I>(TEXT("INDEX"), &TVexArrayIndex<AU,U>::Get);
	R.Index<I,AP,I>(TEXT("INDEX"), &TVexArrayIndex<AP,P>::Get);
	R.Index<I,AM2,I>(TEXT("INDEX"), &TVexArrayIndex<AM2,M2>::Get);
	R.Index<I,AM3,I>(TEXT("INDEX"), &TVexArrayIndex<AM3,M3>::Get);
	R.Index<I,AM4,I>(TEXT("INDEX"), &TVexArrayIndex<AM4,M4>::Get);
	// 向量分量索引 - 返回分量指针（int64）
	R.Index<I,U,I>(TEXT("INDEX"), &TVexVectorIndex<U>::Get);
	R.Index<I,V,I>(TEXT("INDEX"), &TVexVectorIndex<V>::Get);
	R.Index<I,P,I>(TEXT("INDEX"), &TVexVectorIndex<P>::Get);
}
