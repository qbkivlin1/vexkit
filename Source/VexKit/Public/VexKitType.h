// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InstancedStruct.h"
#include "StructView.h"
#include "StructUtils/InstancedStruct.h"
#include "StructUtils/SharedStruct.h"
#include <atomic>

THIRD_PARTY_INCLUDES_START
#include <Eigen/Core>
#include <Eigen/LU>
THIRD_PARTY_INCLUDES_END

#include "VexKitType.generated.h"

static const int64 VexKit_INDEX_NONE_64 = -1;

// 前向声明
struct FVexKit_Variable;
struct FVexKit_VariableSlot;

// ============================================================================
// 调试状态 - 线程安全，用于 VM 与 UI 通信
// 每个 UVexKitAsset 拥有独立的调试状态实例
// ============================================================================
class VEXKIT_API FVexDebugState : public TSharedFromThis<FVexDebugState>
{
public:
	FVexDebugState();
	~FVexDebugState();

	// 控制信号（主线程 → VM 线程）
	FEvent* PauseEvent = nullptr;
	std::atomic<bool> bEnabled{false};    // 调试是否启用
	std::atomic<bool> bPaused{false};     // 是否暂停中
	std::atomic<bool> bStepOver{false};   // 单步执行
	std::atomic<bool> bAbort{false};      // 中止执行

	// 断点（NodeGuid -> 行号集合）
	mutable FCriticalSection BreakpointLock;
	TMap<FGuid, TSet<int32>> NodeBreakpoints;

	// 目标元素（-1 = 所有元素都断点）
	int64 TargetElement = -1;

	// 当前状态快照（VM 线程写，主线程读）
	mutable FCriticalSection SnapshotLock;
	FGuid CurrentNodeGuid;
	int32 CurrentLine = 0;
	int64 CurrentElement = -1;
	int64 TotalElements = 0;
	TArray<TPair<FString, FString>> VariableSnapshot; // [(Name, Value), ...]

	// 控制操作（主线程调用）
	void Enable();
	void Disable();
	void Continue();
	void StepOver();
	void Abort();

	// 断点管理（主线程调用）
	void SetBreakpoint(const FGuid& NodeGuid, int32 Line);
	void RemoveBreakpoint(const FGuid& NodeGuid, int32 Line);
	void ClearBreakpoints(const FGuid& NodeGuid);
	void ClearAllBreakpoints();
	TSet<int32> GetBreakpoints(const FGuid& NodeGuid) const;

	// VM 调用的方法
	bool ShouldBreak(const FGuid& NodeGuid, int32 Line, int64 Element) const;
	bool Pause(const FGuid& NodeGuid, int32 Line, int64 Element, int64 TotalElements,
		const TArray<FVexKit_Variable>& Stack, const TArray<FVexKit_VariableSlot>& VariableSlots);
};

UENUM()
enum class EVexKit_ExprType : uint8
{
	TYPE_CAST,
	LITERAL_2D,
	LITERAL_1D,
	DOT_INDEX,
	SLICE_INDEX,
	BRACKET_INDEX,
	CALL,
	PRIMARY,
	UNARY,
	BINARY,
	LOGICAL_AND,
	LOGICAL_OR,
	TERNARY,
	ARGUMENT_SEPARATOR,
	EMPTY,
};

UENUM()
enum class EVexKit_StmtType : uint8
{
	CONTINUE,
	BREAK,
	RETURN,
	FUNCTION_DECLARATION,
	FOR,
	FOREACH,
	DO_WHILE,
	WHILE,
	IF,
	BLOCK,
	VARIABLE_DECLARATION,
	EXPRESSION,
	EMPTY,
};

UENUM()
enum class EVexKit_VarType : uint8
{
	INT = 0,
	FLOAT = 1,
	MAT4 = 2,
	MAT2 = 3,
	MAT3 = 4,
	STRING = 5,
	VEC3 = 6,
	VEC2 = 7,
	VEC4 = 8,
	VOID = 9,
	DICT = 10,
	VARIANT = 11, // dict index would return the variant type. which is impl as InstancedStruct in cpp.

	DUMMY = 12,
};
UENUM()
enum class EVexKit_TokenType : uint8
{
	LEFT_PAREN, RIGHT_PAREN, // ()
	LEFT_BRACE, RIGHT_BRACE, // {}
	LEFT_BRACKETS, RIGHT_BRACKETS, // []
	MINUS, PLUS, // -, +
	MINUS_EQUAL, PLUS_EQUAL, // -=, +=
	MOD, // %
	MOD_EQUAL, // %=
	SLASH, STAR, // / , *
	SLASH_EQUAL, STAR_EQUAL, // /=, *=
	COMMA, // ,
	DOT, // .
	COLON, // :
	QUEST, // ?
	SEMICOLON, // ;
	TILDE, // ~
	TILDE_EQUAL, // ~=
	MINUS_MINUS, PLUS_PLUS, // --, ++
	// hack here.
	MINUS_MINUS_RIGHT, PLUS_PLUS_RIGHT,

	BANG, BANG_EQUAL, //!, !=
	EQUAL, EQUAL_EQUAL, // =, ==
	GREATER, GREATER_EQUAL, // >, >=
	LESS,LESS_EQUAL, // <, <=

	IDENTIFIER, STRING, NUMBER,

	BITWISE_AND, BITWISE_OR, // &, |
	BITWISE_AND_EQUAL, BITWISE_OR_EQUAL, //&=, |=
	BITWISE_XOR, // ^
	BITWISE_XOR_EQUAL, //^=
	LOGIC_AND, LOGIC_OR, // &&, ||

	FUNCTION,
	BOOL_YES,BOOL_NO,
	FOR,WHILE,FOREACH,
	IF, ELSE,
	// VAR,
	VOID,
	RETURN,
	BREAK,CONTINUE,
	DO,

	TYPE,
	CONST,EXPORT, // const, export

	WHITESPACE,

	COMMENT, ERROR,
	END_OF_FILE
};

UENUM()
enum class EVexKit_OpCode : uint8
{
	OP_CAST,
	OP_CALL_NATIVE,
	OP_CALL_SCRIPT,
	OP_CALL_REGISTRY,  // 新增：调用 FVexFuncRegistry 中的函数
	OP_CAST_REGISTRY,  // 新增：通过 FVexFuncRegistry 进行类型转换
	OP_PRINTF,         // 新增：printf 特殊指令，编译时确定参数类型
	OP_LOOP,
	OP_JUMP,
	OP_JUMP_IF_FALSE,
	OP_GET_VAR,
	OP_DECLARE_VAR,
	OP_DECLARE_GLOBAL,
	OP_GET_CONST,
	OP_RETURN,
	OP_POP,
};

constexpr int64 GVexKit_PageSize = 64;
constexpr uint8 GVexKit_AttribNum = 4;
constexpr uint8 GVexKit_AttribWithGroupNum = 8;
constexpr uint8 GVexKit_VarTypeNum = 12;
constexpr uint8 GVexKit_LogTypeNum = 3;

USTRUCT(BlueprintType) struct alignas(8) FVexKit_Int { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") int64 Value; };
USTRUCT(BlueprintType) struct alignas(8) FVexKit_IntPage { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") int64 Value[GVexKit_PageSize]; };
USTRUCT(BlueprintType) struct FVexKit_IntArray { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") TArray<int64> Value; };
USTRUCT(BlueprintType) struct FVexKit_IntArrayPage { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FVexKit_IntArray Value[GVexKit_PageSize]; };
USTRUCT(BlueprintType) struct alignas(8) FVexKit_Float { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") double Value; };
USTRUCT(BlueprintType) struct alignas(8) FVexKit_FloatPage { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") double Value[GVexKit_PageSize]; };
USTRUCT(BlueprintType) struct FVexKit_FloatArray { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") TArray<double> Value; };
USTRUCT(BlueprintType) struct FVexKit_FloatArrayPage { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FVexKit_FloatArray Value[GVexKit_PageSize]; };
USTRUCT(BlueprintType) struct FVexKit_String { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FString Value; };
USTRUCT(BlueprintType) struct FVexKit_StringPage { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FString Value[GVexKit_PageSize]; };
USTRUCT(BlueprintType) struct FVexKit_StringArray { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") TArray<FString> Value; };
USTRUCT(BlueprintType) struct FVexKit_StringArrayPage { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FVexKit_StringArray Value[GVexKit_PageSize]; };

template<> struct TStructOpsTypeTraits<FVexKit_Int> : public TStructOpsTypeTraitsBase2<FVexKit_Int> { enum { WithZeroConstructor = true }; };
template<> struct TStructOpsTypeTraits<FVexKit_IntPage> : public TStructOpsTypeTraitsBase2<FVexKit_IntPage> { enum { WithZeroConstructor = true }; };
template<> struct TStructOpsTypeTraits<FVexKit_Float> : public TStructOpsTypeTraitsBase2<FVexKit_Float> { enum { WithZeroConstructor = true }; };
template<> struct TStructOpsTypeTraits<FVexKit_FloatPage> : public TStructOpsTypeTraitsBase2<FVexKit_FloatPage> { enum { WithZeroConstructor = true }; };
USTRUCT(BlueprintType) struct FVexKit_Vec2Page { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FVector2D Value[GVexKit_PageSize]; };
USTRUCT(BlueprintType) struct FVexKit_Vec2Array { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") TArray<FVector2D> Value; };
USTRUCT(BlueprintType) struct FVexKit_Vec2ArrayPage { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FVexKit_Vec2Array Value[GVexKit_PageSize]; };
USTRUCT(BlueprintType) struct FVexKit_Vec3Page { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FVector Value[GVexKit_PageSize]; };
USTRUCT(BlueprintType) struct FVexKit_Vec3Array { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") TArray<FVector> Value; };
USTRUCT(BlueprintType) struct FVexKit_Vec3ArrayPage { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FVexKit_Vec3Array Value[GVexKit_PageSize]; };
USTRUCT(BlueprintType) struct FVexKit_Vec4Page { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FVector4 Value[GVexKit_PageSize]; };
USTRUCT(BlueprintType) struct FVexKit_Vec4Array { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") TArray<FVector4> Value; };
USTRUCT(BlueprintType) struct FVexKit_Vec4ArrayPage { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FVexKit_Vec4Array Value[GVexKit_PageSize]; };

USTRUCT(BlueprintType)
struct FVexKit_Mat2
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category="Parameter") FVector2D XPlane;
	UPROPERTY(EditAnywhere, Category="Parameter") FVector2D YPlane;
	
	Eigen::Matrix2d ToEigen() const { Eigen::Matrix2d M; M << XPlane.X, XPlane.Y, YPlane.X, YPlane.Y; return M; }
	void FromEigen(const Eigen::Matrix2d& M) { XPlane = FVector2D(M(0,0), M(0,1)); YPlane = FVector2D(M(1,0), M(1,1)); }
	
	FVexKit_Mat2 operator+(const FVexKit_Mat2& O) const { FVexKit_Mat2 R; R.FromEigen(ToEigen() + O.ToEigen()); return R; }
	FVexKit_Mat2& operator+=(const FVexKit_Mat2& O) { FromEigen(ToEigen() + O.ToEigen()); return *this; }
	FVexKit_Mat2 operator-(const FVexKit_Mat2& O) const { FVexKit_Mat2 R; R.FromEigen(ToEigen() - O.ToEigen()); return R; }
	FVexKit_Mat2& operator-=(const FVexKit_Mat2& O) { FromEigen(ToEigen() - O.ToEigen()); return *this; }
	FVexKit_Mat2 operator*(const FVexKit_Mat2& O) const { FVexKit_Mat2 R; R.FromEigen(ToEigen() * O.ToEigen()); return R; }
	FVexKit_Mat2& operator*=(const FVexKit_Mat2& O) { FromEigen(ToEigen() * O.ToEigen()); return *this; }
	FVexKit_Mat2 operator*(double S) const { FVexKit_Mat2 R; R.FromEigen(ToEigen() * S); return R; }
	FVexKit_Mat2& operator*=(double S) { FromEigen(ToEigen() * S); return *this; }
	FVexKit_Mat2 operator/(double S) const { FVexKit_Mat2 R; R.FromEigen(ToEigen() / S); return R; }
	FVexKit_Mat2& operator/=(double S) { FromEigen(ToEigen() / S); return *this; }
	FVexKit_Mat2 operator-() const { FVexKit_Mat2 R; R.FromEigen(-ToEigen()); return R; }
	bool operator==(const FVexKit_Mat2& O) const { return XPlane == O.XPlane && YPlane == O.YPlane; }
	bool operator!=(const FVexKit_Mat2& O) const { return !(*this == O); }
	double& operator[](int32 I) { return reinterpret_cast<double*>(this)[I]; }
	double Determinant() const { return ToEigen().determinant(); }
	FVexKit_Mat2 Inverse() const { FVexKit_Mat2 R; R.FromEigen(ToEigen().inverse()); return R; }
	FVexKit_Mat2 Transpose() const { FVexKit_Mat2 R; R.FromEigen(ToEigen().transpose()); return R; }
};
USTRUCT(BlueprintType) struct FVexKit_Mat2Page { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FVexKit_Mat2 Value[GVexKit_PageSize]; };
USTRUCT(BlueprintType) struct FVexKit_Mat2Array { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") TArray<FVexKit_Mat2> Value; };
USTRUCT(BlueprintType) struct FVexKit_Mat2ArrayPage { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FVexKit_Mat2Array Value[GVexKit_PageSize]; };

USTRUCT(BlueprintType)
struct FVexKit_Mat3
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category="Parameter") FVector XPlane;
	UPROPERTY(EditAnywhere, Category="Parameter") FVector YPlane;
	UPROPERTY(EditAnywhere, Category="Parameter") FVector ZPlane;
	
	Eigen::Matrix3d ToEigen() const { Eigen::Matrix3d M; M << XPlane.X, XPlane.Y, XPlane.Z, YPlane.X, YPlane.Y, YPlane.Z, ZPlane.X, ZPlane.Y, ZPlane.Z; return M; }
	void FromEigen(const Eigen::Matrix3d& M) { XPlane = FVector(M(0,0), M(0,1), M(0,2)); YPlane = FVector(M(1,0), M(1,1), M(1,2)); ZPlane = FVector(M(2,0), M(2,1), M(2,2)); }
	
	FVexKit_Mat3 operator+(const FVexKit_Mat3& O) const { FVexKit_Mat3 R; R.FromEigen(ToEigen() + O.ToEigen()); return R; }
	FVexKit_Mat3& operator+=(const FVexKit_Mat3& O) { FromEigen(ToEigen() + O.ToEigen()); return *this; }
	FVexKit_Mat3 operator-(const FVexKit_Mat3& O) const { FVexKit_Mat3 R; R.FromEigen(ToEigen() - O.ToEigen()); return R; }
	FVexKit_Mat3& operator-=(const FVexKit_Mat3& O) { FromEigen(ToEigen() - O.ToEigen()); return *this; }
	FVexKit_Mat3 operator*(const FVexKit_Mat3& O) const { FVexKit_Mat3 R; R.FromEigen(ToEigen() * O.ToEigen()); return R; }
	FVexKit_Mat3& operator*=(const FVexKit_Mat3& O) { FromEigen(ToEigen() * O.ToEigen()); return *this; }
	FVexKit_Mat3 operator*(double S) const { FVexKit_Mat3 R; R.FromEigen(ToEigen() * S); return R; }
	FVexKit_Mat3& operator*=(double S) { FromEigen(ToEigen() * S); return *this; }
	FVexKit_Mat3 operator/(double S) const { FVexKit_Mat3 R; R.FromEigen(ToEigen() / S); return R; }
	FVexKit_Mat3& operator/=(double S) { FromEigen(ToEigen() / S); return *this; }
	FVexKit_Mat3 operator-() const { FVexKit_Mat3 R; R.FromEigen(-ToEigen()); return R; }
	bool operator==(const FVexKit_Mat3& O) const { return XPlane == O.XPlane && YPlane == O.YPlane && ZPlane == O.ZPlane; }
	bool operator!=(const FVexKit_Mat3& O) const { return !(*this == O); }
	double& operator[](int32 I) { return reinterpret_cast<double*>(this)[I]; }
	double Determinant() const { return ToEigen().determinant(); }
	FVexKit_Mat3 Inverse() const { FVexKit_Mat3 R; R.FromEigen(ToEigen().inverse()); return R; }
	FVexKit_Mat3 Transpose() const { FVexKit_Mat3 R; R.FromEigen(ToEigen().transpose()); return R; }
};
USTRUCT(BlueprintType) struct FVexKit_Mat3Page { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FVexKit_Mat3 Value[GVexKit_PageSize]; };
USTRUCT(BlueprintType) struct FVexKit_Mat3Array { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") TArray<FVexKit_Mat3> Value; };
USTRUCT(BlueprintType) struct FVexKit_Mat3ArrayPage { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FVexKit_Mat3Array Value[GVexKit_PageSize]; };

USTRUCT(BlueprintType)
struct FVexKit_Mat4
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category="Parameter") FVector4 XPlane;
	UPROPERTY(EditAnywhere, Category="Parameter") FVector4 YPlane;
	UPROPERTY(EditAnywhere, Category="Parameter") FVector4 ZPlane;
	UPROPERTY(EditAnywhere, Category="Parameter") FVector4 WPlane;
	
	Eigen::Matrix4d ToEigen() const { Eigen::Matrix4d M; M << XPlane.X, XPlane.Y, XPlane.Z, XPlane.W, YPlane.X, YPlane.Y, YPlane.Z, YPlane.W, ZPlane.X, ZPlane.Y, ZPlane.Z, ZPlane.W, WPlane.X, WPlane.Y, WPlane.Z, WPlane.W; return M; }
	void FromEigen(const Eigen::Matrix4d& M) { XPlane = FVector4(M(0,0), M(0,1), M(0,2), M(0,3)); YPlane = FVector4(M(1,0), M(1,1), M(1,2), M(1,3)); ZPlane = FVector4(M(2,0), M(2,1), M(2,2), M(2,3)); WPlane = FVector4(M(3,0), M(3,1), M(3,2), M(3,3)); }
	FMatrix ToFMatrix() const { return FMatrix(FPlane(XPlane.X, XPlane.Y, XPlane.Z, XPlane.W), FPlane(YPlane.X, YPlane.Y, YPlane.Z, YPlane.W), FPlane(ZPlane.X, ZPlane.Y, ZPlane.Z, ZPlane.W), FPlane(WPlane.X, WPlane.Y, WPlane.Z, WPlane.W)); }
	void FromFMatrix(const FMatrix& M) { XPlane = FVector4(M.M[0][0], M.M[0][1], M.M[0][2], M.M[0][3]); YPlane = FVector4(M.M[1][0], M.M[1][1], M.M[1][2], M.M[1][3]); ZPlane = FVector4(M.M[2][0], M.M[2][1], M.M[2][2], M.M[2][3]); WPlane = FVector4(M.M[3][0], M.M[3][1], M.M[3][2], M.M[3][3]); }
	
	FVexKit_Mat4 operator+(const FVexKit_Mat4& O) const { FVexKit_Mat4 R; R.FromEigen(ToEigen() + O.ToEigen()); return R; }
	FVexKit_Mat4& operator+=(const FVexKit_Mat4& O) { FromEigen(ToEigen() + O.ToEigen()); return *this; }
	FVexKit_Mat4 operator-(const FVexKit_Mat4& O) const { FVexKit_Mat4 R; R.FromEigen(ToEigen() - O.ToEigen()); return R; }
	FVexKit_Mat4& operator-=(const FVexKit_Mat4& O) { FromEigen(ToEigen() - O.ToEigen()); return *this; }
	FVexKit_Mat4 operator*(const FVexKit_Mat4& O) const { FVexKit_Mat4 R; R.FromEigen(ToEigen() * O.ToEigen()); return R; }
	FVexKit_Mat4& operator*=(const FVexKit_Mat4& O) { FromEigen(ToEigen() * O.ToEigen()); return *this; }
	FVexKit_Mat4 operator*(double S) const { FVexKit_Mat4 R; R.FromEigen(ToEigen() * S); return R; }
	FVexKit_Mat4& operator*=(double S) { FromEigen(ToEigen() * S); return *this; }
	FVexKit_Mat4 operator/(double S) const { FVexKit_Mat4 R; R.FromEigen(ToEigen() / S); return R; }
	FVexKit_Mat4& operator/=(double S) { FromEigen(ToEigen() / S); return *this; }
	FVexKit_Mat4 operator-() const { FVexKit_Mat4 R; R.FromEigen(-ToEigen()); return R; }
	bool operator==(const FVexKit_Mat4& O) const { return XPlane == O.XPlane && YPlane == O.YPlane && ZPlane == O.ZPlane && WPlane == O.WPlane; }
	bool operator!=(const FVexKit_Mat4& O) const { return !(*this == O); }
	double& operator[](int32 I) { return reinterpret_cast<double*>(this)[I]; }
	double Determinant() const { return ToEigen().determinant(); }
	FVexKit_Mat4 Inverse() const { FVexKit_Mat4 R; R.FromEigen(ToEigen().inverse()); return R; }
	FVexKit_Mat4 Transpose() const { FVexKit_Mat4 R; R.FromEigen(ToEigen().transpose()); return R; }
};
USTRUCT(BlueprintType) struct FVexKit_Mat4Page { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FVexKit_Mat4 Value[GVexKit_PageSize]; };
USTRUCT(BlueprintType) struct FVexKit_Mat4Array { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") TArray<FVexKit_Mat4> Value; };
USTRUCT(BlueprintType) struct FVexKit_Mat4ArrayPage { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FVexKit_Mat4Array Value[GVexKit_PageSize]; };

USTRUCT(BlueprintType) struct FVexKit_Void { GENERATED_BODY() };
USTRUCT(BlueprintType) struct FVexKit_VoidPage { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FVexKit_Void Value[GVexKit_PageSize]; };
USTRUCT(BlueprintType) struct FVexKit_VoidArray { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") TArray<FVexKit_Void> Value; };
USTRUCT(BlueprintType) struct FVexKit_VoidArrayPage { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FVexKit_VoidArray Value[GVexKit_PageSize]; };

USTRUCT(BlueprintType) struct FVexKit_Variant { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") TArray<FInstancedStruct> Value; };
USTRUCT(BlueprintType) struct FVexKit_Dict { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") TMap<FString, FVexKit_Variant> Value; bool operator==(const FVexKit_Dict& O) const { return FVexKit_Dict::StaticStruct()->CompareScriptStruct(this, &O, 0); } };
USTRUCT(BlueprintType) struct FVexKit_DictPage { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FVexKit_Dict Value[GVexKit_PageSize]; };
USTRUCT(BlueprintType) struct FVexKit_DictArray { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") TArray<FVexKit_Dict> Value; };
USTRUCT(BlueprintType) struct FVexKit_DictArrayPage { GENERATED_BODY() UPROPERTY(EditAnywhere, Category="Parameter") FVexKit_DictArray Value[GVexKit_PageSize]; };

template<typename E>
static FString VCEnumToString(E Type)
{
	static const UEnum* Klass = StaticEnum<E>();
	FString TypeString = Klass->GetNameStringByIndex(static_cast<uint32>(Type));
	return MoveTemp(TypeString);
}
namespace VexKit_Static
{
	inline static TMap<EVexKit_VarType, TSet<EVexKit_VarType>> TypeUpgradeSingleToSingleMap = { {EVexKit_VarType::INT, {EVexKit_VarType::FLOAT, EVexKit_VarType::VEC2, EVexKit_VarType::VEC3, EVexKit_VarType::VEC4, EVexKit_VarType::MAT2, EVexKit_VarType::MAT3, EVexKit_VarType::MAT4}}, {EVexKit_VarType::FLOAT, {EVexKit_VarType::VEC2, EVexKit_VarType::VEC3, EVexKit_VarType::VEC4, EVexKit_VarType::MAT2, EVexKit_VarType::MAT3, EVexKit_VarType::MAT4}}, {EVexKit_VarType::VEC2, {EVexKit_VarType::VEC3, EVexKit_VarType::VEC4}}, {EVexKit_VarType::VEC3, {EVexKit_VarType::VEC4}}, {EVexKit_VarType::MAT4, {}}, {EVexKit_VarType::MAT2, {}}, {EVexKit_VarType::MAT3, {}}, {EVexKit_VarType::STRING, {}}, {EVexKit_VarType::VEC4, {}}, {EVexKit_VarType::VOID, {}}, {EVexKit_VarType::DICT, {}}, };
	inline static TMap<EVexKit_VarType, TSet<EVexKit_VarType>> TypeUpgradeSingleToArrayMap = { {EVexKit_VarType::INT, {}}, {EVexKit_VarType::FLOAT, {}}, {EVexKit_VarType::MAT4, {}}, {EVexKit_VarType::MAT2, {}}, {EVexKit_VarType::MAT3, {}}, {EVexKit_VarType::STRING, {}}, {EVexKit_VarType::VEC2, {}}, {EVexKit_VarType::VEC3, {}}, {EVexKit_VarType::VEC4, {}}, {EVexKit_VarType::VOID, {}}, {EVexKit_VarType::DICT, {}}, };
	inline static TMap<EVexKit_VarType, TSet<EVexKit_VarType>> TypeUpgradeArrayToSingleMap = { {EVexKit_VarType::INT,{EVexKit_VarType::VEC2,EVexKit_VarType::VEC3, EVexKit_VarType::VEC4, EVexKit_VarType::MAT2, EVexKit_VarType::MAT3, EVexKit_VarType::MAT4}}, {EVexKit_VarType::FLOAT,{}}, {EVexKit_VarType::MAT4, {}}, {EVexKit_VarType::MAT2, {}}, {EVexKit_VarType::MAT3, {}}, {EVexKit_VarType::STRING, {}}, {EVexKit_VarType::VEC2, {}}, {EVexKit_VarType::VEC3, {}}, {EVexKit_VarType::VEC4, {}}, {EVexKit_VarType::VOID, {}}, {EVexKit_VarType::DICT, {}}, };
	inline static TMap<EVexKit_VarType, TSet<EVexKit_VarType>> TypeUpgradeArrayToArrayMap = { {EVexKit_VarType::INT,{}}, {EVexKit_VarType::FLOAT,{}}, {EVexKit_VarType::MAT4, {}}, {EVexKit_VarType::MAT2, {}}, {EVexKit_VarType::MAT3, {}}, {EVexKit_VarType::STRING, {}}, {EVexKit_VarType::VEC2, {}}, {EVexKit_VarType::VEC3, {}}, {EVexKit_VarType::VEC4, {}}, {EVexKit_VarType::VOID, {}}, {EVexKit_VarType::DICT, {}}, };
	inline static TMap<EVexKit_VarType, TSet<EVexKit_VarType>> TypeCastSingleToSingleMap = { {EVexKit_VarType::INT, {EVexKit_VarType::FLOAT, EVexKit_VarType::VEC2, EVexKit_VarType::VEC3, EVexKit_VarType::VEC4, EVexKit_VarType::MAT2, EVexKit_VarType::MAT3, EVexKit_VarType::MAT4, EVexKit_VarType::STRING}}, {EVexKit_VarType::FLOAT, {EVexKit_VarType::INT, EVexKit_VarType::VEC2, EVexKit_VarType::VEC3, EVexKit_VarType::VEC4, EVexKit_VarType::MAT2, EVexKit_VarType::MAT3, EVexKit_VarType::MAT4, EVexKit_VarType::STRING}}, {EVexKit_VarType::MAT4, {}}, {EVexKit_VarType::MAT2, {}}, {EVexKit_VarType::MAT3, {}}, {EVexKit_VarType::STRING, {EVexKit_VarType::INT, EVexKit_VarType::FLOAT}}, {EVexKit_VarType::VEC3, {EVexKit_VarType::VEC4, EVexKit_VarType::STRING}}, {EVexKit_VarType::VEC2, {EVexKit_VarType::VEC3, EVexKit_VarType::VEC4}}, {EVexKit_VarType::VEC4, {}}, {EVexKit_VarType::VOID, {}}, {EVexKit_VarType::DICT, {}}, };
	inline static TMap<EVexKit_VarType, TSet<EVexKit_VarType>> TypeCastArrayToSingleMap = { {EVexKit_VarType::INT,{}}, {EVexKit_VarType::FLOAT,{EVexKit_VarType::VEC2,EVexKit_VarType::VEC3, EVexKit_VarType::VEC4, EVexKit_VarType::MAT2, EVexKit_VarType::MAT3, EVexKit_VarType::MAT4}}, {EVexKit_VarType::VEC2, {EVexKit_VarType::MAT2}}, {EVexKit_VarType::VEC3, {EVexKit_VarType::MAT3}}, {EVexKit_VarType::VEC4, {EVexKit_VarType::MAT4}}, };
	inline static TMap<EVexKit_VarType, TSet<EVexKit_VarType>> TypeCastSingleToArrayMap = { {EVexKit_VarType::VEC2, {EVexKit_VarType::FLOAT}}, {EVexKit_VarType::VEC3, {EVexKit_VarType::FLOAT}}, {EVexKit_VarType::VEC4, {EVexKit_VarType::FLOAT}}, {EVexKit_VarType::MAT2, {EVexKit_VarType::FLOAT}}, {EVexKit_VarType::MAT2, {EVexKit_VarType::VEC2}}, {EVexKit_VarType::MAT3, {EVexKit_VarType::FLOAT}}, {EVexKit_VarType::MAT3, {EVexKit_VarType::VEC3}}, {EVexKit_VarType::MAT4, {EVexKit_VarType::FLOAT}}, {EVexKit_VarType::MAT4, {EVexKit_VarType::VEC4}}, };
	inline static TMap<EVexKit_VarType, TSet<EVexKit_VarType>> TypeCastArrayToArrayMap = { {EVexKit_VarType::FLOAT, {EVexKit_VarType::INT}}, {EVexKit_VarType::INT, {EVexKit_VarType::FLOAT}}, {EVexKit_VarType::VOID, {EVexKit_VarType::INT,EVexKit_VarType::FLOAT,EVexKit_VarType::STRING, EVexKit_VarType::VEC2, EVexKit_VarType::VEC3, EVexKit_VarType::VEC4, EVexKit_VarType::MAT2, EVexKit_VarType::MAT3, EVexKit_VarType::MAT4}}, };
	inline static TMap<FString, EVexKit_TokenType> KeywordsMap = { {TEXT("if"), EVexKit_TokenType::IF}, {TEXT("else"), EVexKit_TokenType::ELSE}, {TEXT("true"), EVexKit_TokenType::BOOL_YES}, {TEXT("false"), EVexKit_TokenType::BOOL_NO}, {TEXT("for"), EVexKit_TokenType::FOR}, {TEXT("foreach"), EVexKit_TokenType::FOREACH}, {TEXT("return"), EVexKit_TokenType::RETURN}, {TEXT("break"), EVexKit_TokenType::BREAK}, {TEXT("continue"), EVexKit_TokenType::CONTINUE}, {TEXT("do"), EVexKit_TokenType::DO}, {TEXT("while"), EVexKit_TokenType::WHILE}, {TEXT("function"), EVexKit_TokenType::FUNCTION}, {TEXT("const"), EVexKit_TokenType::CONST}, {TEXT("export"), EVexKit_TokenType::EXPORT}, };
	inline static TMap<FString, EVexKit_VarType> VarTypeMap = { {TEXT("int"),EVexKit_VarType::INT}, {TEXT("float"),EVexKit_VarType::FLOAT}, {TEXT("matrix"), EVexKit_VarType::MAT4}, {TEXT("matrix2"),EVexKit_VarType::MAT2}, {TEXT("matrix3"),EVexKit_VarType::MAT3}, {TEXT("string"),EVexKit_VarType::STRING }, {TEXT("vector"), EVexKit_VarType::VEC3}, {TEXT("vector2"), EVexKit_VarType::VEC2}, {TEXT("vector4"), EVexKit_VarType::VEC4}, {TEXT("void"), EVexKit_VarType::VOID}, {TEXT("dict"), EVexKit_VarType::DICT}, };
	inline static TMap<EVexKit_VarType, FString> VarTypeInverseMap = { {EVexKit_VarType::INT, TEXT("int")}, {EVexKit_VarType::FLOAT, TEXT("float")}, {EVexKit_VarType::MAT4, TEXT("matrix")}, {EVexKit_VarType::MAT2, TEXT("matrix2")}, {EVexKit_VarType::MAT3, TEXT("matrix3")}, {EVexKit_VarType::STRING, TEXT("string")}, {EVexKit_VarType::VEC3, TEXT("vector")}, {EVexKit_VarType::VEC2, TEXT("vector2")}, {EVexKit_VarType::VEC4, TEXT("vector4")}, {EVexKit_VarType::VOID, TEXT("void")}, {EVexKit_VarType::DICT, TEXT("dict")}, };
	inline static TMap<TCHAR, EVexKit_VarType> PrefixVarTypeMap = { {TEXT('i'),EVexKit_VarType::INT}, {TEXT('f'),EVexKit_VarType::FLOAT}, {TEXT('2'),EVexKit_VarType::MAT2}, {TEXT('3'),EVexKit_VarType::MAT3}, {TEXT('4'), EVexKit_VarType::MAT4}, {TEXT('s'),EVexKit_VarType::STRING }, {TEXT('v'), EVexKit_VarType::VEC3}, {TEXT('u'), EVexKit_VarType::VEC2}, {TEXT('p'), EVexKit_VarType::VEC4}, {TEXT('d'), EVexKit_VarType::DICT}, };
	inline static TMap<FString, EVexKit_VarType> ChannelFunctionMap = { {TEXT("ch"), EVexKit_VarType::FLOAT}, {TEXT("chi"), EVexKit_VarType::INT}, {TEXT("chf"), EVexKit_VarType::FLOAT}, {TEXT("chs"), EVexKit_VarType::STRING}, {TEXT("chu"), EVexKit_VarType::VEC2}, {TEXT("chv"), EVexKit_VarType::VEC3}, {TEXT("chp"), EVexKit_VarType::VEC4}, {TEXT("ch2"), EVexKit_VarType::MAT2}, {TEXT("ch3"), EVexKit_VarType::MAT3}, {TEXT("ch4"), EVexKit_VarType::MAT4}, };
}

UENUM()
enum class EVexKit_TypeMatchFlags : uint8
{
	NONE = 0,
	EXACTLY_MATCH = 1, // exactly match
	UPGRADE_MATCH = 2, // upgrade match
	CAST_MATCH = 3, // cast match
};
UENUM()
enum class EVexKit_NativeFunctionFlags : uint8
{
	NONE = 0,
	OPERATOR = 1, // operator.
	OPERATOR_REF = 2, // operator ref.
	INDEX = 3, // index.
	CONV = 4, // cast.
	NORMAL = 5, // normal function.
};

USTRUCT()
struct VEXKIT_API FVexKit_TypeTermBase
{
	GENERATED_BODY()
	UPROPERTY()
    EVexKit_VarType Type;
    UPROPERTY()
    bool bArray;
	FVexKit_TypeTermBase() :Type(EVexKit_VarType::VOID), bArray(false) {};
	FVexKit_TypeTermBase(EVexKit_VarType InType, bool bInArray) :Type(InType), bArray(bInArray) {};

	FORCEINLINE friend uint32 GetTypeHash(const FVexKit_TypeTermBase & This)
	{
		uint32 Hash = 0;
		Hash = HashCombine(Hash, GetTypeHash(This.Type));
		Hash = HashCombine(Hash, GetTypeHash(static_cast<uint8>(This.bArray) << 8));
		return Hash;
	}

	bool operator==(const FVexKit_TypeTermBase& InOther) const
	{
		return Type == InOther.Type && bArray == InOther.bArray;
	}

	bool IsInt() const { return (Type == EVexKit_VarType::INT) && (bArray == false); };
	bool IsIntIndexable() const
	{
		if(bArray) { return true; }
		if(Type == EVexKit_VarType::STRING) { return true; }
		if(Type == EVexKit_VarType::VEC2 || Type == EVexKit_VarType::VEC3 || Type == EVexKit_VarType::VEC4) { return true; }
		if(Type == EVexKit_VarType::MAT2 || Type == EVexKit_VarType::MAT3 || Type == EVexKit_VarType::MAT4) { return true; }
		if(Type == EVexKit_VarType::DICT) { return false; }
		return false;
	}
	bool IsStringIndexable() const
	{
		if(Type == EVexKit_VarType::DICT) { return true; }
		return false;
	}
	bool IsSliceIndexable() const
	{
		if(bArray) { return true; }
		if(Type == EVexKit_VarType::STRING) { return true; }
		return false;
	}
	bool IsIndexable() const { return IsIntIndexable() || IsStringIndexable() || IsSliceIndexable(); }
	bool IsTypeMatchTo(const FVexKit_TypeTermBase& Other, EVexKit_TypeMatchFlags TypeMatchFlags) const
	{
		if(TypeMatchFlags >= EVexKit_TypeMatchFlags::EXACTLY_MATCH)
		{
			if((bArray == Other.bArray) && (Type == Other.Type)) { return true; }
		}
		if(TypeMatchFlags >= EVexKit_TypeMatchFlags::UPGRADE_MATCH)
		{
			static TArray<TMap<EVexKit_VarType, TSet<EVexKit_VarType>>*> TypeUpgradeMapRedirect = {&VexKit_Static::TypeUpgradeSingleToSingleMap,&VexKit_Static::TypeUpgradeSingleToArrayMap,&VexKit_Static::TypeUpgradeArrayToSingleMap,&VexKit_Static::TypeUpgradeArrayToArrayMap };
			const TMap<EVexKit_VarType, TSet<EVexKit_VarType>>& TypeUpgradeMap = *TypeUpgradeMapRedirect[bArray*2 + Other.bArray];
			if(TypeUpgradeMap.Contains(Type) && TypeUpgradeMap[Type].Contains(Other.Type)) { return true; };
		}
		if(TypeMatchFlags >= EVexKit_TypeMatchFlags::CAST_MATCH)
		{
			static TArray<TMap<EVexKit_VarType, TSet<EVexKit_VarType>>*> TypeCastMapRedirect = {&VexKit_Static::TypeCastSingleToSingleMap,&VexKit_Static::TypeCastSingleToArrayMap,&VexKit_Static::TypeCastArrayToSingleMap,&VexKit_Static::TypeCastArrayToArrayMap };
			const TMap<EVexKit_VarType, TSet<EVexKit_VarType>>& TypeCastMap = *TypeCastMapRedirect[bArray*2 + Other.bArray];
			if(TypeCastMap.Contains(Type) && TypeCastMap[Type].Contains(Other.Type)) { return true; };
		}
		return false;
	};
};

USTRUCT(BlueprintType)
struct FVexKit_TypeTerm : public FVexKit_TypeTermBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Identifier;
	FVexKit_TypeTerm() : Identifier(TEXT(""))  {};
	FVexKit_TypeTerm(FString Identifier, EVexKit_VarType Type, bool bArray) : FVexKit_TypeTermBase(Type, bArray), Identifier(Identifier) {};
	FVexKit_TypeTerm(EVexKit_VarType Type, bool bArray): FVexKit_TypeTermBase(Type, bArray), Identifier(TEXT("")) {};
	FVexKit_TypeTerm(FVexKit_TypeTermBase TypeTermBase) : FVexKit_TypeTermBase(TypeTermBase), Identifier(TEXT("")) {};

	FORCEINLINE friend uint32 GetTypeHash(const FVexKit_TypeTerm & This)
	{
		uint32 Hash = 0;
		Hash = HashCombine(Hash, GetTypeHash(This.Type));
		Hash = HashCombine(Hash, GetTypeHash(static_cast<uint8>(This.bArray) << 8));
		Hash = HashCombine(Hash, GetTypeHash(This.Identifier));
		return Hash;
	}

	bool operator==(const FVexKit_TypeTerm& InOther) const
	{
		return Type == InOther.Type && bArray == InOther.bArray && Identifier == InOther.Identifier;
	}
};

USTRUCT()
struct FVexKit_FunctionTypeTerm
{
	GENERATED_BODY()
	UPROPERTY()
	FString FunctionIdentifier;
	UPROPERTY()
    TArray<FVexKit_TypeTerm> ArgTypeTerms;
	UPROPERTY()
	EVexKit_NativeFunctionFlags NativeFunctionFlags;

	friend uint32 GetTypeHash(const FVexKit_FunctionTypeTerm& Self)
	{
		uint32 Hash = 0;
		Hash = GetTypeHash(Self.FunctionIdentifier);
		for (const FVexKit_TypeTerm& ArgTypeTerm : Self.ArgTypeTerms)
		{
			Hash = HashCombine(GetTypeHash(static_cast<FVexKit_TypeTermBase>(ArgTypeTerm)), Hash); 
		}
		return Hash;
	}
	
	FVexKit_FunctionTypeTerm() = default;
	FVexKit_FunctionTypeTerm(FString FunctionIdentifier, TArray<FVexKit_TypeTerm> ArgTypeTerms)
		:FunctionIdentifier(FunctionIdentifier), ArgTypeTerms(ArgTypeTerms) {};
public:
	bool IsTypeMatchTo(FVexKit_FunctionTypeTerm& Other, EVexKit_TypeMatchFlags TypeMatchFlags, bool bSkipRetTypeTerm=false, bool bUseOp=false) const
	{
		if(ArgTypeTerms.Num() != Other.ArgTypeTerms.Num()) { return false; }
		int32 I = 0;
		if(bSkipRetTypeTerm) {I = 1;};
		for(; I < ArgTypeTerms.Num(); I++)
		{
			if(!ArgTypeTerms[I].IsTypeMatchTo(Other.ArgTypeTerms[I], TypeMatchFlags)) { return false; }
		}
		if(bUseOp && Other.IsOperatorWithRef())
		{
			if(!ArgTypeTerms[1].IsTypeMatchTo(Other.ArgTypeTerms[1], EVexKit_TypeMatchFlags::EXACTLY_MATCH)) { return false; }
		}
		if(bUseOp && Other.IsOperator())
		{
			uint32 ExactlyMatchCount = 0;
			for(int32 J = 1; J < ArgTypeTerms.Num(); J++)
			{
				if(ArgTypeTerms[J].IsTypeMatchTo(Other.ArgTypeTerms[J], EVexKit_TypeMatchFlags::EXACTLY_MATCH)) { ExactlyMatchCount++; }
			}
			if(ExactlyMatchCount == 0) { return false; };
		}
		return true;
	};

	bool IsOperator() const
	{
		return NativeFunctionFlags == EVexKit_NativeFunctionFlags::OPERATOR;
	}

	bool IsOperatorWithRef() const
	{
		return NativeFunctionFlags == EVexKit_NativeFunctionFlags::OPERATOR_REF;
	}

	bool IsIndex() const
	{
		return NativeFunctionFlags == EVexKit_NativeFunctionFlags::INDEX;
	}

	FVexKit_TypeTerm GetReturnTypeTerm() const
	{
		if(UNLIKELY(IsOperatorWithRef()))
		{
			return ArgTypeTerms[1];
		}
		else if(UNLIKELY(IsIndex()))
		{
			auto& ArgTypeTerm = ArgTypeTerms[1];
			if(ArgTypeTerm.bArray || ArgTypeTerm.Type == EVexKit_VarType::STRING)
			{
				return FVexKit_TypeTerm(ArgTypeTerm.Type, false);	
			}
			else if(ArgTypeTerm.Type == EVexKit_VarType::DICT)
			{
				return FVexKit_TypeTerm(EVexKit_VarType::VARIANT, false);
			}
			else
			{
				return FVexKit_TypeTerm(EVexKit_VarType::FLOAT, false);
			}
		}
		return ArgTypeTerms[0];
		
	}
};

USTRUCT()
struct FVexKit_CodeScript
{
	GENERATED_BODY()
	
	UPROPERTY()
	TArray<uint8> Code;

	void WriteOpCast(int32 Index, int32 Offset);
	void WriteOpCastRegistry(int32 Index, int32 Offset);  // 新增
	void WriteOpDeclareGlobal(int32 Index);
	void WriteOpDeclareVar(int32 Index);
	void WriteOpGetVar(int32 Index);
	void WriteOpGetConst(int32 Index);
	void WriteOpReturn();
	void WriteOpCallScript(int32 Index);
	void WriteOpCallNative(int32 Index);
	void WriteOpCallRegistry(int32 Index);  // 新增
	void WriteOpPrintf(const TArray<EVexKit_VarType>& Types);  // printf 特殊指令
	void WriteOpLoop(int32 Index);
	int32 BeginWriteOpJump(bool bJumpIfFalse = false);
	void EndWriteOpJump(int32 Index);
	void WritePop();
	int32 GetCurrentAddress() const;
};

USTRUCT()
struct FVexKit_NativeFunction
{
	GENERATED_BODY()
	UPROPERTY()
	FVexKit_FunctionTypeTerm FunctionTypeTerm;
	UPROPERTY()
	TObjectPtr<UFunction> CodeNative = nullptr;
	UPROPERTY()
	TArray<int32> CodeNativeParamOffsets; // init by code native.
	UPROPERTY()
	TArray<int32> CodeNativeParamSizes; // init by code native.
	UPROPERTY()
	int32 VexContextOffset; // init by code native.
};

// 调试信息条目：记录字节码地址与源码位置的映射
USTRUCT()
struct FVexKit_DebugInfoEntry
{
	GENERATED_BODY()
	UPROPERTY()
	int32 BytecodeOffset = 0;  // 字节码偏移
	UPROPERTY()
	int32 SourceLine = 0;      // 源码行号 (1-based)
	UPROPERTY()
	int32 SourceColumn = 0;    // 源码列号 (1-based)，预留扩展

	FVexKit_DebugInfoEntry() = default;
	FVexKit_DebugInfoEntry(int32 Offset, int32 Line, int32 Col = 0)
		: BytecodeOffset(Offset), SourceLine(Line), SourceColumn(Col) {}
};

// 脚本函数的调试信息
USTRUCT()
struct FVexKit_DebugInfo
{
	GENERATED_BODY()

	// 行号表：稀疏表，只在行号变化时记录
	// 查询：找到 BytecodeOffset <= PC 的最后一条记录
	UPROPERTY()
	TArray<FVexKit_DebugInfoEntry> LineTable;

	// 记录调试信息（仅在行号变化时添加）
	void EmitLine(int32 BytecodeOffset, int32 Line, int32 Col = 0)
	{
		if (LineTable.Num() == 0 || LineTable.Last().SourceLine != Line)
		{
			LineTable.Emplace(BytecodeOffset, Line, Col);
		}
	}

	// 根据字节码地址查询行号
	int32 GetLineNumber(int32 PC) const
	{
		if (LineTable.Num() == 0) return 0;
		// 从后向前找第一个 BytecodeOffset <= PC 的条目
		for (int32 I = LineTable.Num() - 1; I >= 0; --I)
		{
			if (LineTable[I].BytecodeOffset <= PC)
			{
				return LineTable[I].SourceLine;
			}
		}
		return LineTable[0].SourceLine;
	}

	// 带状态的查询（用于 VM 顺序执行时 O(1) 查询）
	int32 GetLineNumber(int32 PC, int32& InOutIndex) const
	{
		if (LineTable.Num() == 0) return 0;
		// 向前回退（处理跳转）
		while (InOutIndex > 0 && LineTable[InOutIndex].BytecodeOffset > PC)
		{
			--InOutIndex;
		}
		// 向后前进（正常执行）
		while (InOutIndex < LineTable.Num() - 1 && LineTable[InOutIndex + 1].BytecodeOffset <= PC)
		{
			++InOutIndex;
		}
		return LineTable[InOutIndex].SourceLine;
	}
};

USTRUCT()
struct FVexKit_ScriptFunction
{
	GENERATED_BODY()
	UPROPERTY()
	FVexKit_FunctionTypeTerm FunctionTypeTerm;
	UPROPERTY()
	FVexKit_CodeScript CodeScript;
	UPROPERTY()
	FVexKit_DebugInfo DebugInfo;
};

USTRUCT(BlueprintType)
struct FVexKit_StructView
{
	GENERATED_BODY()
	UPROPERTY()	
	int64 ScriptStruct = 0; // UScriptStruct*
	UPROPERTY()
	int64 StructMemory = 0; // uint8*
	FVexKit_StructView() = default;
	FVexKit_StructView(const UScriptStruct* InScriptStruct, uint8* InStructMemory = nullptr)
		: ScriptStruct(reinterpret_cast<int64>(InScriptStruct))
		, StructMemory(reinterpret_cast<int64>(InStructMemory))
	{}
	FVexKit_StructView(FInstancedStruct& InstancedStruct)
		: FVexKit_StructView(InstancedStruct.GetScriptStruct(), InstancedStruct.GetMutableMemory())
	{}
	FVexKit_StructView(const FSharedStruct& SharedStruct)
		: FVexKit_StructView(SharedStruct.GetScriptStruct(), SharedStruct.GetMemory())
	{}
	template<typename T>
	static FVexKit_StructView Make(T& InStruct)
	{
		UE::StructUtils::CheckStructType<T>();
		return FVexKit_StructView(TBaseStructure<T>::Get(), reinterpret_cast<uint8*>(&InStruct));
	}
	template<typename T>
	T& Get() const
	{
		return UE::StructUtils::GetStructRef<T>(ScriptStruct, StructMemory);
	}
	template<typename T>
	T* GetPtr() const
	{
		return UE::StructUtils::GetStructPtr<T>(ScriptStruct, StructMemory);
	}
	const UScriptStruct* GetScriptStruct() const
	{
		return reinterpret_cast<UScriptStruct*>(ScriptStruct);
	}
	uint8* GetMemory() const
	{
		return reinterpret_cast<uint8*>(StructMemory);
	}
	void Reset()
	{
		StructMemory = 0;
		ScriptStruct = 0;
	}
	bool IsValid() const
	{
		return StructMemory != 0 && ScriptStruct != 0;
	}
	template <typename OtherType>
	bool operator==(const OtherType& Other) const
	{
		return ((ScriptStruct == Other.GetScriptStruct()) && (StructMemory == Other.GetMemory()));
	}
	template <typename OtherType>
	bool operator!=(const OtherType& Other) const
	{
		return !operator==(Other);
	}

	friend uint32 GetTypeHash(const FVexKit_StructView& In)
	{
		uint32 Hash = GetTypeHash(In.StructMemory);
		Hash = HashCombine(Hash, In.ScriptStruct);
		return Hash;
	}
};

USTRUCT(BlueprintType)
struct FVexKit_Variable
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FVexKit_TypeTerm TypeTerm;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FInstancedStruct InstancedStruct;
	UPROPERTY()
	FVexKit_StructView StructView;
	UPROPERTY()
	bool bRef = false;

	FVexKit_Variable() = default;
	FVexKit_Variable(FVexKit_TypeTerm TypeTerm, void* DefaultValue = nullptr, bool bRef = false);

	FVexKit_Variable Ref() const;
	FVexKit_Variable Copy() const;

	uint8* Mem();

	friend uint32 GetTypeHash(const FVexKit_Variable& In)
	{
		uint32 Hash = GetTypeHash(In.TypeTerm);
		Hash = HashCombine(Hash, GetInstancedStructTypeHash(In.InstancedStruct));
		Hash = HashCombine(Hash, GetTypeHash(In.StructView));
		Hash = HashCombine(Hash, GetTypeHash(In.bRef));
		return Hash;
	}

	template<typename T>
	static uint32 GetInstancedStructTypeHash(const T& In)
	{
		if (!In.IsValid())
		{
			return 0;
		}
		const UScriptStruct* ScriptStruct = In.GetScriptStruct();
		uint32 Hash = GetTypeHash(ScriptStruct->GetFName());
		if (const void* StructData = In.GetMemory())
		{
			for (TFieldIterator<FProperty> It(ScriptStruct); It; ++It)
			{
				FProperty* Property = *It;
				Hash = HashCombine(Hash, Property->GetValueTypeHash(Property->ContainerPtrToValuePtr<void>(StructData)));
			}
		}
		return Hash;
	}
};

USTRUCT()
struct FVexKit_VariableSlot
{
	GENERATED_BODY()
	UPROPERTY()
	FVexKit_TypeTerm TypeTerm;
	UPROPERTY()
	int32 Slot;
};

USTRUCT(BlueprintType)
struct FVexKit_ChannelVariables
{
	GENERATED_BODY();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter", EditFixedSize)
	TArray<FVexKit_Variable> Variables;

	void Update(const FVexKit_ChannelVariables& InChannelVariables);

	friend uint32 GetTypeHash(FVexKit_ChannelVariables In)
	{
		return GetTypeHash(In.Variables);
	}
};


USTRUCT()
struct FVexKit_Assembly
{
	GENERATED_BODY()
	UPROPERTY()
	uint32 NativeFunctionHash = 0;
	UPROPERTY()
	bool bHasCompileError = false;
	UPROPERTY()	
	TArray<FVexKit_ScriptFunction> ScriptFunctions;
	UPROPERTY()
	TArray<FVexKit_VariableSlot> VariableSlots;
	UPROPERTY()
	TArray<FVexKit_Variable> Consts;
	UPROPERTY()
	TArray<FVexKit_TypeTerm> GlobalVariables;
	UPROPERTY()
	FVexKit_ChannelVariables ChannelVariables; 

	friend uint32 GetTypeHash( const FVexKit_Assembly& InSelf )
	{
		uint32 Hash = 0;
		for (const FVexKit_ScriptFunction& ScriptFunction : InSelf.ScriptFunctions)
		{
			Hash = HashCombine(GetTypeHash(ScriptFunction.CodeScript.Code), Hash);
		}
		return Hash;  
	}
};

UENUM()
enum class EVexKit_AttribOwner : uint8
{
	VERTEX,
	POINT,
	PRIMITIVE,
	GLOBAL,

	VERTEX_GROUP,
	POINT_GROUP,
	PRIMITIVE_GROUP,
	EDGE_GROUP,
};

UENUM(BlueprintType)
enum class EVexKit_GeoMode : uint8
{
	SET,
	ADD,
	SUBTRACT,
	MAX,
	MIN,
	MULTIPLY,
	TOGGLE,
	APPEND,

	INVALID
};

namespace VexKit_Static
{
	static TMap<FString, EVexKit_AttribOwner> AttribClassToAttribOwnerMap = {
		{ TEXT("detail"), EVexKit_AttribOwner::GLOBAL},
		{ TEXT("global"), EVexKit_AttribOwner::GLOBAL},
		{ TEXT("point"), EVexKit_AttribOwner::POINT},
		{ TEXT("prim"), EVexKit_AttribOwner::PRIMITIVE},
		{ TEXT("vertex"), EVexKit_AttribOwner::VERTEX},
		{ TEXT("primgroup"), EVexKit_AttribOwner::PRIMITIVE_GROUP},
		{ TEXT("pointgroup"), EVexKit_AttribOwner::POINT_GROUP},
		{ TEXT("vertexgroup"), EVexKit_AttribOwner::VERTEX_GROUP},	
	};

	static TMap<FString, EVexKit_GeoMode> MoveToGeoModeMap = {
		{ TEXT("set"), EVexKit_GeoMode::SET},
		{ TEXT("add"), EVexKit_GeoMode::ADD},
		{ TEXT("min"), EVexKit_GeoMode::MIN},
		{ TEXT("minimum"), EVexKit_GeoMode::MIN},
        { TEXT("max"), EVexKit_GeoMode::MAX},
		{ TEXT("maximum"), EVexKit_GeoMode::MAX},
		{ TEXT("mult"), EVexKit_GeoMode::MULTIPLY},
		{ TEXT("multiply"), EVexKit_GeoMode::MULTIPLY},
		{ TEXT("toggle"), EVexKit_GeoMode::TOGGLE},
		{ TEXT("append"), EVexKit_GeoMode::APPEND},
	};

	namespace TypeTermBase
	{
		static FVexKit_TypeTermBase Int0 {EVexKit_VarType::INT, false}; static FVexKit_TypeTermBase Int1 {EVexKit_VarType::INT, true};
		static FVexKit_TypeTermBase Float0 {EVexKit_VarType::FLOAT, false}; static FVexKit_TypeTermBase Float1 {EVexKit_VarType::FLOAT, true};
		static FVexKit_TypeTermBase String0 {EVexKit_VarType::STRING, false}; static FVexKit_TypeTermBase String1 {EVexKit_VarType::STRING, true};
		static FVexKit_TypeTermBase Vec20 {EVexKit_VarType::VEC2, false}; static FVexKit_TypeTermBase Vec21 {EVexKit_VarType::VEC2, true};
		static FVexKit_TypeTermBase Vec30 {EVexKit_VarType::VEC3, false}; static FVexKit_TypeTermBase Vec31 {EVexKit_VarType::VEC3, true};
		static FVexKit_TypeTermBase Vec40 {EVexKit_VarType::VEC4, false}; static FVexKit_TypeTermBase Vec41 {EVexKit_VarType::VEC4, true};
		static FVexKit_TypeTermBase Mat20 {EVexKit_VarType::MAT2, false}; static FVexKit_TypeTermBase Mat21 {EVexKit_VarType::MAT2, true};
		static FVexKit_TypeTermBase Mat30 {EVexKit_VarType::MAT3, false}; static FVexKit_TypeTermBase Mat31 {EVexKit_VarType::MAT3, true};
		static FVexKit_TypeTermBase Mat40 {EVexKit_VarType::MAT4, false}; static FVexKit_TypeTermBase Mat41 {EVexKit_VarType::MAT4, true};
		static FVexKit_TypeTermBase Dict0 {EVexKit_VarType::DICT, false}; static FVexKit_TypeTermBase Dict1 {EVexKit_VarType::DICT, true};

		static FVexKit_TypeTermBase Void0 {EVexKit_VarType::VOID, false}; static FVexKit_TypeTermBase Void1 {EVexKit_VarType::VOID, true};

		template<typename T>
		static const FVexKit_TypeTermBase& Get()
		{
			if constexpr (std::is_same_v<T, int64>) { return Int0; }; if constexpr (std::is_same_v<T, TArray<int64>>) { return Int1; };
			if constexpr (std::is_same_v<T, double>) { return Float0; }; if constexpr (std::is_same_v<T, TArray<double>>) { return Float1; };
			if constexpr (std::is_same_v<T, FString>) { return String0; }; if constexpr (std::is_same_v<T, TArray<FString>>) { return String1; };
			if constexpr (std::is_same_v<T, FVector2D>) { return Vec20; }; if constexpr (std::is_same_v<T, TArray<FVector2D>>) { return Vec21; };
			if constexpr (std::is_same_v<T, FVector>) { return Vec30; }; if constexpr (std::is_same_v<T, TArray<FVector>>) { return Vec31; };
			if constexpr (std::is_same_v<T, FVector4>) { return Vec40; }; if constexpr (std::is_same_v<T, TArray<FVector4>>) { return Vec41; };
			if constexpr (std::is_same_v<T, FVexKit_Mat2>) { return Mat20; }; if constexpr (std::is_same_v<T, TArray<FVexKit_Mat2>>) { return Mat21; };
			if constexpr (std::is_same_v<T, FVexKit_Mat3>) { return Mat30; }; if constexpr (std::is_same_v<T, TArray<FVexKit_Mat3>>) { return Mat31; };
			if constexpr (std::is_same_v<T, FMatrix>) { return Mat40; }; if constexpr (std::is_same_v<T, TArray<FMatrix>>) { return Mat41; };
			if constexpr (std::is_same_v<T, FVexKit_Dict>) { return Dict0; }; if constexpr (std::is_same_v<T, TArray<FVexKit_Dict>>) { return Dict1; };
			if constexpr (std::is_same_v<T, FVexKit_Void>) { return Void0; }; if constexpr (std::is_same_v<T, TArray<FVexKit_Void>>) { return Void1; };

			if constexpr (std::is_same_v<T, struct FVexKit_PrimitiveHandle>) { return Void0; };
		};
	}
	static FSharedStruct& GetConstTopologyPage()
	{
		static FSharedStruct ConstTopologyPage;
		if(UNLIKELY(!ConstTopologyPage.IsValid()))
		{
			ConstTopologyPage = FSharedStruct::Make(FVexKit_IntPage::StaticStruct(), nullptr);
			FVexKit_IntPage& IntPage = ConstTopologyPage.Get<FVexKit_IntPage>();
			for(int32 I =0; I < GVexKit_PageSize; I++)
			{
				IntPage.Value[I] = VexKit_INDEX_NONE_64;
			}
		}
		return ConstTopologyPage;
	}
	struct FTypeTermBaseContext
	{
		FVexKit_TypeTermBase TypeTermBase;
		UScriptStruct* ScriptStruct;
		int32 ElementSize;
		FSharedStruct Page;
		TMap<EVexKit_GeoMode, TFunction<void(uint8*, uint8*)>> AttribOpMap;
		FTypeTermBaseContext(FVexKit_TypeTermBase InTypeTermBase, UScriptStruct* InScriptStruct, UScriptStruct* InPageStruct)
			:TypeTermBase(InTypeTermBase), ScriptStruct(InScriptStruct), Page(FSharedStruct::Make(InPageStruct, nullptr))
		{
			// const FProperty* FirstProperty = ScriptStruct->PropertyLink;
			// ElementSize = FirstProperty->ElementSize;
			ElementSize = ScriptStruct->GetStructureSize();
			
#define MyAttribOpDefault(GeoMode) AttribOpMap.Add(GeoMode, [](uint8*Dst, uint8*Src){});
#define MyAttribPodOp(T) MyAttribOp(EVexKit_GeoMode::SET, T, Out = In;) \
			MyAttribOp(EVexKit_GeoMode::ADD, T, Out += In;) \
			MyAttribOp(EVexKit_GeoMode::MAX, T, Out = FMath::Max(Out, In);) \
			MyAttribOp(EVexKit_GeoMode::MIN, T, Out = FMath::Min(Out, In);) \
			MyAttribOp(EVexKit_GeoMode::MULTIPLY, T, Out *= In;) \
			MyAttribOp(EVexKit_GeoMode::TOGGLE, T, Out = !Out;)
#define MyAttribCompOp(N, Op) for(int32 I = 0; I < N; I++) { *(reinterpret_cast<double*>(&Out) + I) = Op(*(reinterpret_cast<double*>(&Out) + I),*(reinterpret_cast<double*>(&In) + I)); };
#define MyAttribVectorOp(N, T) MyAttribOp(EVexKit_GeoMode::SET, T, Out = In;) \
			MyAttribOp(EVexKit_GeoMode::ADD, T, Out += In;) \
			MyAttribOp(EVexKit_GeoMode::MAX, T, MyAttribCompOp(N,FMath::Max);) \
			MyAttribOp(EVexKit_GeoMode::MIN, T, MyAttribCompOp(N,FMath::Min);) \
			MyAttribOp(EVexKit_GeoMode::MULTIPLY, T, Out *= In;)
#define MyAttribArrayOp(T) MyAttribOp(EVexKit_GeoMode::SET, T, Out = In;) \
			MyAttribOp(EVexKit_GeoMode::APPEND, T, Out.Append(In); )
#define MyAttribOp(GeoMode, T, Body) AttribOpMap.Add(GeoMode, [](uint8*Dst, uint8*Src) {T& Out = *reinterpret_cast<T*>(Dst); T& In = *reinterpret_cast<T*>(Src); {Body}; });
			MyAttribOpDefault(EVexKit_GeoMode::SET);
			MyAttribOpDefault(EVexKit_GeoMode::ADD);
			MyAttribOpDefault(EVexKit_GeoMode::MAX);
			MyAttribOpDefault(EVexKit_GeoMode::MIN);
			MyAttribOpDefault(EVexKit_GeoMode::MULTIPLY);
			MyAttribOpDefault(EVexKit_GeoMode::TOGGLE);
			MyAttribOpDefault(EVexKit_GeoMode::APPEND);
			if (TypeTermBase == TypeTermBase::Int0) { MyAttribPodOp(int64); }
			if (TypeTermBase == TypeTermBase::Int1) { MyAttribArrayOp(TArray<int64>) }
			if (TypeTermBase == TypeTermBase::Float0) { MyAttribPodOp(double); }
			if (TypeTermBase == TypeTermBase::Float1) { MyAttribArrayOp(TArray<double>) }
			if (TypeTermBase == TypeTermBase::String0) { MyAttribArrayOp(FString) }
			if (TypeTermBase == TypeTermBase::String1) { MyAttribArrayOp(TArray<FString>) }
			if (TypeTermBase == TypeTermBase::Vec20) { MyAttribVectorOp(2, FVector2D) }
			if (TypeTermBase == TypeTermBase::Vec21) { MyAttribArrayOp(TArray<FVector2D>) }
			if (TypeTermBase == TypeTermBase::Vec30) { MyAttribVectorOp(3, FVector) }
			if (TypeTermBase == TypeTermBase::Vec31) { MyAttribArrayOp(TArray<FVector>) }
			if (TypeTermBase == TypeTermBase::Vec40) { MyAttribVectorOp(4, FVector4) }
			if (TypeTermBase == TypeTermBase::Vec41) { MyAttribArrayOp(TArray<FVector4>) }
			if (TypeTermBase == TypeTermBase::Mat20) { MyAttribVectorOp(4, FVexKit_Mat2) }
			if (TypeTermBase == TypeTermBase::Mat21) { MyAttribArrayOp(TArray<FVexKit_Mat2>) }
			if (TypeTermBase == TypeTermBase::Mat30) { MyAttribVectorOp(9, FVexKit_Mat3) }
			if (TypeTermBase == TypeTermBase::Mat31) { MyAttribArrayOp(TArray<FVexKit_Mat3>) }
			if (TypeTermBase == TypeTermBase::Mat40) { MyAttribVectorOp(16, FMatrix) }
			if (TypeTermBase == TypeTermBase::Mat41) { MyAttribArrayOp(TArray<FMatrix>) }
			if (TypeTermBase == TypeTermBase::Dict0)
			{
				MyAttribOp(EVexKit_GeoMode::SET, FVexKit_Dict, Out = In;)
				MyAttribOp(EVexKit_GeoMode::APPEND, FVexKit_Dict, Out.Value.Append(In.Value); )
			}
			if (TypeTermBase == TypeTermBase::Dict1) { MyAttribArrayOp(TArray<FVexKit_Dict>) }
#undef MyAttribOpDefault
#undef MyAttribPodOp
#undef MyAttribCompOp
#undef MyAttribVectorOp
#undef MyAttribArrayOp
#undef MyAttribOp
		}
	};
	static TMap<FVexKit_TypeTermBase, FTypeTermBaseContext>& GetTypeTermBaseToScriptStructMap()
	{
#define MyTypeTermSingle(Key, SingleType, PageType) { TypeTermBase::##Key, {TypeTermBase::##Key, SingleType, PageType} }
#define MyTypeTermBuilder(Key) MyTypeTermSingle(Key##0, FVexKit_##Key::StaticStruct(), FVexKit_##Key##Page::StaticStruct()), MyTypeTermSingle(Key##1, FVexKit_##Key##Array::StaticStruct(), FVexKit_##Key##ArrayPage::StaticStruct()) 
#define MyTypeTermVariantBuilder(Key, Type) MyTypeTermSingle(Key##0, TBaseStructure<##Type##>::Get(), FVexKit_##Key##Page::StaticStruct()), MyTypeTermSingle(Key##1, FVexKit_##Key##Array::StaticStruct(), FVexKit_##Key##ArrayPage::StaticStruct())
		static TMap<FVexKit_TypeTermBase, FTypeTermBaseContext> TypeTermBaseToScriptStructMap = {
			// MyTypeTermBuilder(Int),
			// MyTypeTermBuilder(Float),
			// MyTypeTermBuilder(String),
			// MyTypeTermVariantBuilder(Vec2, FVector2D),
			// MyTypeTermVariantBuilder(Vec3, FVector),
			// MyTypeTermVariantBuilder(Vec4, FVector4),
			// MyTypeTermBuilder(Mat2),
			// MyTypeTermBuilder(Mat3),
			// MyTypeTermVariantBuilder(Mat4, FMatrix),
			// MyTypeTermBuilder(Dict)

			{ TypeTermBase::Int0, {TypeTermBase::Int0, FVexKit_Int::StaticStruct(), FVexKit_IntPage::StaticStruct()} }, { TypeTermBase::Int1, {TypeTermBase::Int1, FVexKit_IntArray::StaticStruct(), FVexKit_IntArrayPage::StaticStruct()} },
			{ TypeTermBase::Float0, {TypeTermBase::Float0, FVexKit_Float::StaticStruct(), FVexKit_FloatPage::StaticStruct()} }, { TypeTermBase::Float1, {TypeTermBase::Float1, FVexKit_FloatArray::StaticStruct(), FVexKit_FloatArrayPage::StaticStruct()} },
			{ TypeTermBase::String0, {TypeTermBase::String0, FVexKit_String::StaticStruct(), FVexKit_StringPage::StaticStruct()} }, { TypeTermBase::String1, {TypeTermBase::String1, FVexKit_StringArray::StaticStruct(), FVexKit_StringArrayPage::StaticStruct()} },
			{ TypeTermBase::Vec20, {TypeTermBase::Vec20, TBaseStructure<FVector2D>::Get(), FVexKit_Vec2Page::StaticStruct()} }, { TypeTermBase::Vec21, {TypeTermBase::Vec21, FVexKit_Vec2Array::StaticStruct(), FVexKit_Vec2ArrayPage::StaticStruct()} },
			{ TypeTermBase::Vec30, {TypeTermBase::Vec30, TBaseStructure<FVector>::Get(), FVexKit_Vec3Page::StaticStruct()} }, { TypeTermBase::Vec31, {TypeTermBase::Vec31, FVexKit_Vec3Array::StaticStruct(), FVexKit_Vec3ArrayPage::StaticStruct()} },
			{ TypeTermBase::Vec40, {TypeTermBase::Vec40, TBaseStructure<FVector4>::Get(), FVexKit_Vec4Page::StaticStruct()} }, { TypeTermBase::Vec41, {TypeTermBase::Vec41, FVexKit_Vec4Array::StaticStruct(), FVexKit_Vec4ArrayPage::StaticStruct()} },
			{ TypeTermBase::Mat20, {TypeTermBase::Mat20, FVexKit_Mat2::StaticStruct(), FVexKit_Mat2Page::StaticStruct()} }, { TypeTermBase::Mat21, {TypeTermBase::Mat21, FVexKit_Mat2Array::StaticStruct(), FVexKit_Mat2ArrayPage::StaticStruct()} },
			{ TypeTermBase::Mat30, {TypeTermBase::Mat30, FVexKit_Mat3::StaticStruct(), FVexKit_Mat3Page::StaticStruct()} }, { TypeTermBase::Mat31, {TypeTermBase::Mat31, FVexKit_Mat3Array::StaticStruct(), FVexKit_Mat3ArrayPage::StaticStruct()} },
			{ TypeTermBase::Mat40, {TypeTermBase::Mat40, TBaseStructure<FMatrix>::Get(), FVexKit_Mat4Page::StaticStruct()} }, { TypeTermBase::Mat41, {TypeTermBase::Mat41, FVexKit_Mat4Array::StaticStruct(), FVexKit_Mat4ArrayPage::StaticStruct()} },
			{ TypeTermBase::Dict0, {TypeTermBase::Dict0, FVexKit_Dict::StaticStruct(), FVexKit_DictPage::StaticStruct()} }, { TypeTermBase::Dict1, {TypeTermBase::Dict1, FVexKit_DictArray::StaticStruct(), FVexKit_DictArrayPage::StaticStruct()} },
			{ TypeTermBase::Void0, {TypeTermBase::Void0, FVexKit_Void::StaticStruct(), FVexKit_VoidPage::StaticStruct()} }, { TypeTermBase::Void1, {TypeTermBase::Void1, FVexKit_VoidArray::StaticStruct(), FVexKit_VoidArrayPage::StaticStruct()} },
		};
#undef MyTypeTermSingle
#undef MyTypeTermBuilder
#undef MyTypeTermVariantBuilder
		return TypeTermBaseToScriptStructMap;
	}
	static TArray<FVexKit_TypeTerm>& GetBuiltinGlobalVariableNameArray()
	{
		static TArray<FVexKit_TypeTerm> BuiltinGlobalVariableNameArray = {
			{TEXT("@elemnum"),EVexKit_VarType::INT,false},
			{TEXT("@numelem"),EVexKit_VarType::INT,false},
			{TEXT("@ptnum"),EVexKit_VarType::INT,false},
			{TEXT("@primnum"),EVexKit_VarType::INT,false},
			{TEXT("@vtxnum"),EVexKit_VarType::INT,false},
			{TEXT("@numpt"),EVexKit_VarType::INT,false},
			{TEXT("@numprim"),EVexKit_VarType::INT,false},
			{TEXT("@numvtx"),EVexKit_VarType::INT,false},

			{TEXT("@P"),EVexKit_VarType::VEC3,false},
			{TEXT("@uv"),EVexKit_VarType::VEC2,false},
			{TEXT("@Cd"),EVexKit_VarType::VEC3,false},
			{TEXT("@N"),EVexKit_VarType::VEC3,false},
			{TEXT("@scale"),EVexKit_VarType::VEC3,false},
			{TEXT("@PrimType"),EVexKit_VarType::INT,false},
		};

		return BuiltinGlobalVariableNameArray;
	}
}

//--------------geometry section begin---------------

UENUM()
enum class EVexKitAttributeSerializationVersion : uint8
{
	V0 = 0, // script struct, page array, dirty array, page lock array.
	CurrentVersion = V0,
};

struct FVexKit_SpinLock
{
	void Lock();
	bool TryLock();
	void Unlock();
	std::atomic<bool> bFlag{ false };
	FVexKit_SpinLock() = default;
	FVexKit_SpinLock(const FVexKit_SpinLock& InOther);
};

// be careful of serialize.
USTRUCT(BlueprintType)
struct VEXKIT_API FVexKit_Attribute
{
	GENERATED_BODY()
public:
	virtual ~FVexKit_Attribute() = default;
	UPROPERTY(VisibleAnywhere, Category="Attribute")
	FVexKit_TypeTermBase TypeTermBase;
	UPROPERTY(VisibleAnywhere, Category="Attribute")
	TArray<bool> DirtyArray; // used to detect whether we should copy on write.
	TArray<FRWLock> PageLockArray;
	TArray<FSharedStruct> PageArray; // copy on write is base on page. any write occur, we would copy a page.
	VexKit_Static::FTypeTermBaseContext* TypeTermBaseContext = nullptr;
	void CopyOnWrite(int64 InIndex);
	virtual void AddConstPage(int64 InPageCount);
	virtual void AddSharedPage(int64 InPageCount, const FSharedStruct& InSharedPage);
	virtual bool Serialize(FArchive& Ar);
	
	void Apply(EVexKit_GeoMode InMode, int64 InIndex, uint8* Src);
	virtual void ApplyInternal(EVexKit_GeoMode InMode, int64 InIndex, uint8* Dst, uint8* Src);
	virtual int32 GetElementSize();

	bool IsValidIndex(int64 InIndex) const;

	void ClearDirty();
	
	struct VEXKIT_API FAttributeDefer
	{
		FVexKit_Attribute& Outer;
		int64 Index;
		FAttributeDefer(FVexKit_Attribute& InOuter, const int64& InIndex) : Outer(InOuter), Index(InIndex) {};
		template<typename T>
		operator const T&() const
		{
			if(UNLIKELY(!Outer.IsValidIndex(Index)))
			{
				static const T Default{};
				return Default;
			}
			FReadScopeLock ReadScopeLock(Outer.PageLockArray[Index/GVexKit_PageSize]);
			return Get<T>();
		}
		template<typename T>
		T& GetMutableRef() const
		{
			if(UNLIKELY(!Outer.IsValidIndex(Index)))
			{
				static T Default{};
				return Default;
			}
			FReadScopeLock ReadScopeLock(Outer.PageLockArray[Index/GVexKit_PageSize]);
			return Get<T>();
		}
		template<typename T>
		T& operator=(const T& InOther) const
		{
			if(UNLIKELY(!Outer.IsValidIndex(Index)))
			{
				static T Default{};
				return Default;
			}
        	FWriteScopeLock FWriteScopeLock(Outer.PageLockArray[Index/GVexKit_PageSize]);
        	Outer.CopyOnWrite(Index);
        	return Get<T>() = InOther;
        }
		template<typename T>
		bool operator==(const T& InOther) const
		{
			if(UNLIKELY(!Outer.IsValidIndex(Index)))
			{
				return T{} == InOther;
			}
			FReadScopeLock ReadScopeLock(Outer.PageLockArray[Index/GVexKit_PageSize]);
			return Get<T>() == InOther;
		}
		template<typename T>
		bool operator!=(const T& InOther) const
		{
			if(UNLIKELY(!Outer.IsValidIndex(Index)))
			{
				return T{} != InOther;
			}
			FReadScopeLock ReadScopeLock(Outer.PageLockArray[Index/GVexKit_PageSize]);
			return Get<T>() != InOther;
		}
		template<typename T>
		T& Get() const
		{
			return *reinterpret_cast<T*>(GetMemory());
		}
		void Apply(EVexKit_GeoMode InMode, const FAttributeDefer& InOther);
		FAttributeDefer& operator=(const FAttributeDefer& InOther);
		uint8* GetMemory() const; // no lock version.
	private:
		uint8* GetPageMemory() const;
		friend FVexKit_Attribute;
	};
	FAttributeDefer operator[](int64 Index);

public:
	FVexKit_Attribute() = default;
	FVexKit_Attribute(const FVexKit_TypeTermBase& InTypeTermBase);
	FVexKit_Attribute(const FVexKit_Attribute& InOther);
	FVexKit_Attribute& operator=(const FVexKit_Attribute& InOther);
};

template<>
struct TStructOpsTypeTraits<FVexKit_Attribute> : TStructOpsTypeTraitsBase2<FVexKit_Attribute>
{
	enum 
	{ 
		WithSerializer = true
	};
};

// be careful of serialize.
USTRUCT(BlueprintType)
struct FVexKit_ATITopology : public FVexKit_Attribute
{
	GENERATED_BODY()
	
	virtual int64 Num() const;
	FVexKit_ATITopology();

	FVexKit_ATITopology(const FVexKit_ATITopology& InOther);
	FVexKit_ATITopology& operator=(const FVexKit_ATITopology& InOther);

	bool ReleasePageIfNeeded();

	virtual bool Serialize(FArchive& Ar);
};

template<>
struct TStructOpsTypeTraits<FVexKit_ATITopology> : TStructOpsTypeTraitsBase2<FVexKit_ATITopology>
{
	enum 
	{ 
		WithSerializer = true
	};
};

// be careful of serialize.
USTRUCT(BlueprintType)
struct FVexKit_OffsetList : public FVexKit_ATITopology
{
	GENERATED_BODY()
	UPROPERTY()
	int64 FixedNum = 0;
	virtual int64 Num() const override;
	FVexKit_OffsetList();

	FVexKit_OffsetList(const FVexKit_OffsetList& InOther);
	FVexKit_OffsetList& operator=(const FVexKit_OffsetList& InOther);

	virtual bool Serialize(FArchive& Ar);
};

template<>
struct TStructOpsTypeTraits<FVexKit_OffsetList> : TStructOpsTypeTraitsBase2<FVexKit_OffsetList>
{
	enum 
	{ 
		WithSerializer = true
	};
};

USTRUCT(BlueprintType)
struct FVexKit_IndexMap
{
	GENERATED_BODY()
	UPROPERTY()                                                    
	FVexKit_ATITopology IndexToOffset;
	UPROPERTY()
	FVexKit_OffsetList OffsetToIndex;
}; 

UENUM(BlueprintType)
enum class EVexKit_PrimitiveType : uint8
{
	NONE = 0,
	POLYGON = 1,
	POLYLINE = 2,
	VOLUME = 3,
	PACKED = 4,
	BEZIER = 5,
};

USTRUCT(BlueprintType)
struct VEXKIT_API FVexKit_PrimitiveBody : public FVexKit_Attribute
{
	GENERATED_BODY()

	// Override methods to handle different primitive types
	virtual void AddConstPage(int64 InPageCount) override;
	virtual bool Serialize(FArchive& Ar) override;
	virtual int32 GetElementSize() override;
	virtual void ApplyInternal(EVexKit_GeoMode InMode, int64 InIndex, uint8* Dst, uint8* Src) override;
	
};
template<>
struct TStructOpsTypeTraits<FVexKit_PrimitiveBody> : TStructOpsTypeTraitsBase2<FVexKit_PrimitiveBody>
{
	enum 
	{ 
		WithSerializer = true
	};
};
USTRUCT(BlueprintType)
struct FVexKit_PrimitiveHandle 
{
	GENERATED_BODY()
	FSharedStruct Prim;
	
	FVexKit_PrimitiveHandle();
	FVexKit_PrimitiveHandle(const UScriptStruct* InScriptStruct);
	virtual ~FVexKit_PrimitiveHandle() = default;
	virtual bool Serialize(FArchive& Ar);

	static const FVexKit_PrimitiveHandle& GetConstHandle(const EVexKit_PrimitiveType& InPrimType);
private:
	static UScriptStruct* GetPrimStruct(const EVexKit_PrimitiveType& InPrimType);
};
template<>
struct TStructOpsTypeTraits<FVexKit_PrimitiveHandle> : TStructOpsTypeTraitsBase2<FVexKit_PrimitiveHandle>
{
	enum 
	{ 
		WithSerializer = true
	};
};

USTRUCT(BlueprintType)
struct FVexKit_PrimitivePage 
{
	GENERATED_BODY()
	FVexKit_PrimitiveHandle Value[GVexKit_PageSize];
};

USTRUCT(BlueprintType)
struct FVexKit_Topology
{
	GENERATED_BODY()
	UPROPERTY()
	FVexKit_ATITopology PrimitiveToVertex;
	UPROPERTY()
	FVexKit_ATITopology VertexToPoint;
	UPROPERTY()
	FVexKit_ATITopology VertexToPrimitive;
	UPROPERTY()
	FVexKit_ATITopology PointToVertex;
	UPROPERTY()
	FVexKit_ATITopology VertexToVertexPrev;
	UPROPERTY()
    FVexKit_ATITopology VertexToVertexNext;
	UPROPERTY()
	FVexKit_ATITopology VertexToHedgePrev;
	UPROPERTY()
	FVexKit_ATITopology VertexToHedgeNext;
};

USTRUCT(BlueprintType)
struct VEXKIT_API FVexKit_AttributeDict
{
	GENERATED_BODY()
	TMap<FName, FVexKit_Attribute> Data;
};

USTRUCT(BlueprintType)
struct VEXKIT_API FVexKit_AttributeSet
{
	GENERATED_BODY()
	UPROPERTY()
	FVexKit_AttributeDict Data[GVexKit_AttribWithGroupNum];

	FVexKit_AttributeDict& Get(EVexKit_AttribOwner InAttribOwner);
};

USTRUCT(BlueprintType)
struct VEXKIT_API FVexKit_IndexSet
{
	GENERATED_BODY()
	UPROPERTY()
	FVexKit_IndexMap Data[GVexKit_AttribNum];
	// tips. global index always has a single entry.
	FVexKit_IndexMap& Get(EVexKit_AttribOwner InAttribOwner);
};

static FName VexKit_Attrib_P = TEXT("P");
static FName VexKit_Attrib_PrimType = TEXT("PrimType");
static FName VexKit_Attrib_PrimBody = TEXT("PrimBody");
static FName VexKit_Attrib_ElemNum = TEXT("elemnum");
static FName VexKit_Attrib_NumElem = TEXT("numelem");
static FName VexKit_Attrib_PtNum = TEXT("ptnum");
static FName VexKit_Attrib_PrimNum = TEXT("primnum");
static FName VexKit_Attrib_VtxNum = TEXT("vtxnum");
static FName VexKit_Attrib_NumPt = TEXT("numpt");
static FName VexKit_Attrib_NumPrim = TEXT("numprim");
static FName VexKit_Attrib_NumVtx = TEXT("numvtx");

USTRUCT(BlueprintType)
struct VEXKIT_API FVexKit_Geo
{
	GENERATED_BODY()
	FVexKit_Geo();
	FVexKit_Geo(const FVexKit_Geo& InOther);
	FVexKit_Geo& operator=(const FVexKit_Geo& InOther);
	void Merge(const FVexKit_Geo& InOther);

	int64 GetElemNum(EVexKit_AttribOwner InAttribOwner, int64 InNum);
	int64 GetPointNum(EVexKit_AttribOwner InAttribOwner, int64 InNum);
	int64 GetPrimNum(EVexKit_AttribOwner InAttribOwner, int64 InNum);
	int64 GetVertexNum(EVexKit_AttribOwner InAttribOwner, int64 InNum);
	int64 GetNumElem(EVexKit_AttribOwner InAttribOwner, int64 InNum = 0);
	int64 GetNumPoint();
	int64 GetNumPrim();
	int64 GetNumVertex();

	static EVexKit_AttribOwner GetGroupOwnerFromAttribOwner(EVexKit_AttribOwner InAttribOwner);
	static FString GetPrimTypeString(const int64& InPrimType);

	FVexKit_Attribute* GetAttrib(EVexKit_AttribOwner InAttribOwner, FName InName);
	
	UPROPERTY()
	FVexKit_IndexSet Indices;
	UPROPERTY()
	FVexKit_AttributeSet Attributes; // edge group is tarray<int64> edge group attribs point to other point offset.
	UPROPERTY()
	FVexKit_Topology Topology;
	UPROPERTY()
	FVexKit_Attribute P; // point p.
	UPROPERTY()
	FVexKit_ATITopology PrimType; // primitive type.
	UPROPERTY()
	FDateTime CookTime;
	UPROPERTY()
	FVexKit_PrimitiveBody PrimBody;

	void AddNum(int64 InNumPoint, int64 InNumPrim, int64 InNumVertex);
	void CreateAttrib(struct FVexKit_GeoAttribEdit& InGeoAttribEdit); // not thread safe.
	void CreateEdgeGroup(FName Name); // not thread safe.
	static int64 CalcPageAdd(int64 InNumAdd, const FVexKit_ATITopology& InTopology);	

	void RemovePointFromEdgeGroup(int64 InPointOffset); // not thread safe.

	void ClearDirty(); // clear dirty for downstream node as input to trigger copy on write.

	template<typename TLambda>
	void WriteLock(EVexKit_AttribOwner InAttribOwner, const int64 Offset, TLambda&& InLambda);
	
	bool CanCreateAttrib(EVexKit_AttribOwner InAttribOwner, FName InName);

	int64 GetBuiltinAttribValue(const FName& InName, EVexKit_AttribOwner InAttribOwner, int64 InNum);
};


// begin of primitive.
USTRUCT(BlueprintType)
struct VEXKIT_API FVexKit_Primitive 
{
	GENERATED_BODY()
};
// Primitive Types for PackedPrim
USTRUCT(BlueprintType)
struct VEXKIT_API FVexKit_PrimPacked : public FVexKit_Primitive
{
	GENERATED_BODY()
private:
	UPROPERTY(EditAnywhere, Category="Primitive")
	FVexKit_Geo Geo;
public:
	// Packed Prim直接更换Geo，但是不允许直接修改Geo的内容
	const FVexKit_Geo& GetGeo();
	bool SetGeo(const FVexKit_Geo& InGeo);
};

// Primitive Types for Volume
USTRUCT(BlueprintType)
struct VEXKIT_API FVexKit_PrimVolume : public FVexKit_Primitive
{
	GENERATED_BODY()
private:
	UPROPERTY(EditAnywhere, Category="Primitive")
	FVexKit_Geo Geo;
	UPROPERTY(EditAnywhere, Category="Primitive")
	FUintVector Resolution = FUintVector::ZeroValue;
	UPROPERTY(EditAnywhere, Category="Primitive")
	double VoxelSize = 100.0;
public:
	bool SetResolution(const FUintVector& InResolution);
	const FUintVector& GetResolution() const;
	bool SetVoxelSize(double InVoxelSize);
	const double& GetVoxelSize();
	const double& GetDensity(const FUintVector& InCoordinate);
	bool GetDensity_Batch(TArray<double>& InOutDensities);
	void VolumeWrangle(TFunctionRef<void(struct FVexKit_VexContextInstance& VCI)> InBody, bool bCommit = true, TArray<struct FVexKit_TypeTerm>* InLocalVarTypes = nullptr, struct FVexKit_ChannelVariables* InChannelVariables = nullptr);
};


//--------------geometry command begin---------------

UENUM(BlueprintType)
enum class EVexKit_LogLevel : uint8
{
	VERBOSE,
	WARNING,
	ERROR,
};


USTRUCT(BlueprintType)
struct FVexKit_GeoCommand
{
	GENERATED_BODY()
};

USTRUCT(BlueprintType)
struct FVexKit_DataCommandLog : public FVexKit_GeoCommand
{
	GENERATED_BODY()
	UPROPERTY()
	EVexKit_LogLevel LogLevel;
	UPROPERTY()
	FString Message;
};

USTRUCT(BlueprintType)
struct FVexKit_GeoCommandPrimAdd : public FVexKit_GeoCommand
{
	GENERATED_BODY()
	UPROPERTY()
	EVexKit_PrimitiveType PrimType;
};

USTRUCT(BlueprintType)
struct FVexKit_GeoCommandPointAdd : public FVexKit_GeoCommand
{
	GENERATED_BODY()
	UPROPERTY()
	FVector Pos = {0,0,0};
	UPROPERTY()
	int64 SrcPt = VexKit_INDEX_NONE_64;
};

USTRUCT(BlueprintType)
struct FVexKit_GeoCommandVertexAdd : public FVexKit_GeoCommand
{
	GENERATED_BODY()
	UPROPERTY()
	int64 PrimNum;
	UPROPERTY()
	int64 PtNum;
};

USTRUCT(BlueprintType)
struct FVexKit_DataCommandAttribEdit : public FVexKit_GeoCommand
{
	GENERATED_BODY()
	UPROPERTY()
	int64 ObjId;
	UPROPERTY()
	int64 SecId;
	UPROPERTY()
	EVexKit_GeoMode Mode;
	UPROPERTY()
	FInstancedStruct Data;
};

USTRUCT(BlueprintType)
struct FVexKit_GeoCommandVertexRewire : public FVexKit_GeoCommand
{
	GENERATED_BODY()
	UPROPERTY()
	int64 PrimNum;
	UPROPERTY()
	int64 VtxIdx;
	UPROPERTY()
	int64 PtNum;
};

USTRUCT(BlueprintType)
struct FVexKit_AttribEditId
{
	GENERATED_BODY()
	UPROPERTY()
	EVexKit_AttribOwner AttribOwner;
	UPROPERTY()
	FName Name;
	
	FORCEINLINE friend uint32 GetTypeHash(const FVexKit_AttribEditId & This)
	{
		uint32 Hash = 0;
		Hash = HashCombine(Hash, GetTypeHash(This.AttribOwner));
		Hash = HashCombine(Hash, GetTypeHash(This.Name));
		return Hash;
	}

	bool operator ==( const FVexKit_AttribEditId& InOther ) const
	{
		return AttribOwner == InOther.AttribOwner && Name == InOther.Name;
	}
};

USTRUCT(BlueprintType)
struct FVexKit_GeoAttribEdit
{
	GENERATED_BODY()
	UPROPERTY()
	FVexKit_TypeTermBase TypeTermBase;
	UPROPERTY()
	FVexKit_AttribEditId AttribEditId;
	UPROPERTY()
	bool bDoCreate;
	UPROPERTY()
	FInstancedStruct DefaultValue;
	UPROPERTY()
	TArray<FVexKit_DataCommandAttribEdit> CmdList;
};

USTRUCT(BlueprintType)
struct FVexKit_GeoAttribRemove
{
	GENERATED_BODY()
	UPROPERTY()
	TArray<FName> Names;
};



USTRUCT(BlueprintType)
struct FVexKit_GeoCommandEdgeGroupEdit : public FVexKit_GeoCommand
{
	GENERATED_BODY()
	UPROPERTY()
	int64 PtNum0;
	UPROPERTY()
	int64 PtNum1;
	UPROPERTY()
	int64 Data;
};

USTRUCT(BlueprintType)
struct FVexKit_GeoEditGroupEdit
{
	GENERATED_BODY()
	UPROPERTY()
	FName GroupName;
	UPROPERTY()
	TArray<FVexKit_GeoCommandEdgeGroupEdit> CmdList;
};

USTRUCT(BlueprintType)
struct FVexKit_GeoCommandObjectRemove : public FVexKit_GeoCommand
{
	GENERATED_BODY()
	UPROPERTY()
	int64 ObjId;
	UPROPERTY()
	bool bRemoveWith;
};
USTRUCT(BlueprintType)
struct FVexKit_LocalVar
{
	GENERATED_BODY()
	UPROPERTY()
	FInstancedStruct Value;
};
USTRUCT(BlueprintType)
struct FVexKit_GeoCommandQueue
{
	GENERATED_BODY()
	UPROPERTY()
	TArray<FVexKit_GeoCommandPointAdd> PointAdd;
	UPROPERTY()
	TArray<FVexKit_GeoCommandPrimAdd> PrimAdd;
	UPROPERTY()
	TArray<FVexKit_GeoCommandVertexAdd> VertexAdd;
	UPROPERTY()
	TArray<FVexKit_GeoCommandVertexRewire> VertexRewires;
	UPROPERTY()
	TArray<FVexKit_GeoAttribEdit> AttribEdit;
	UPROPERTY()
	TMap<FVexKit_AttribEditId, int64> AttribEditIndexMap;
	UPROPERTY()
	TArray<FVexKit_GeoEditGroupEdit> EdgeGroupEdit;
	UPROPERTY()
	TArray<FVexKit_GeoCommandObjectRemove> PointRemove;
	UPROPERTY()
	TArray<FVexKit_GeoCommandObjectRemove> PrimRemove;
	UPROPERTY()
	TArray<FVexKit_GeoCommandObjectRemove> VertexRemove;
	UPROPERTY()
	FVexKit_GeoAttribRemove AttribRemoval[GVexKit_AttribWithGroupNum]; // EVexKit_AttribOwner count;
	UPROPERTY()
	TArray<FVexKit_DataCommandLog> Log;
	UPROPERTY()
	TArray<FVexKit_LocalVar> LocalVars;
};

USTRUCT(BlueprintType)
struct FVexKit_GeoInput
{
	GENERATED_BODY()
	UPROPERTY()
	TArray<FVexKit_Geo> Inputs;
	UPROPERTY()
	TArray<FVexKit_Geo> Outputs;

	void CopyInputsToOutputs();
};

// group pattern data

UENUM(BlueprintType)
enum class EVexKit_GroupPatternType : uint8
{
	GenericPattern,
	GroupNamePattern,
	AttribPattern,
	NumericPattern
};
UENUM(BlueprintType)
enum class EVexKit_GroupPatternPrefixFlag : uint8
{
	Not,
	Exclude,
	Union,
};

USTRUCT(BlueprintType)
struct FVexKit_GroupPatternData
{
	GENERATED_BODY();
	
	UPROPERTY()
	FString LHS_Name; // group_name, or attrib_name
	UPROPERTY()
	int64 ComponentIdx; // attrib_name[I]
	UPROPERTY()
	EVexKit_TokenType Op; // OP: attrib_op
	UPROPERTY()
	TArray<FVector4> RHS_NumericPatterns; // n, m, step, keep
	UPROPERTY()
	TArray<FString> RHS_Strings; //  attrib_value_list or group_exclude_patterns.
	UPROPERTY()
	EVexKit_GroupPatternType Type = EVexKit_GroupPatternType::GenericPattern; // !<pattern>
	UPROPERTY()
	EVexKit_GroupPatternPrefixFlag PrefixFlag = EVexKit_GroupPatternPrefixFlag::Union;
};


USTRUCT(BlueprintType)
struct FVexKit_VexContextInstance
{
	GENERATED_BODY();
	UPROPERTY()
	FVexKit_GeoCommandQueue GeoCommandQueue;
	UPROPERTY()
	int32 NetVertices = 0;
	UPROPERTY()
	int32 NetPoints = 0;
	UPROPERTY()
	int32 NetPrimitives = 0;
	UPROPERTY()
	int32 NumVertex = 0;
	UPROPERTY()
	int32 NumPoint = 0;
	UPROPERTY()
	int32 NumPrimitive = 0;
	UPROPERTY()
	int64 SourceElem = VexKit_INDEX_NONE_64;
	FVexKit_VexContext* Owner = nullptr;
	int64 GeoHandle = 0;

	FVexKit_VexContextInstance() = default;
	FVexKit_VexContextInstance(FVexKit_VexContext* InOwner, int64 InSourceElem, int32 InNumVertex, int32 InNumPoint, int32 InNumPrimitive);
};

USTRUCT(BlueprintType)
struct FVexKit_VexContext
{
	GENERATED_BODY();
	UPROPERTY()
	FVexKit_GeoInput GeoInput;
	UPROPERTY()
	TArray<FVexKit_VexContextInstance> Instances;
	UPROPERTY()
	FString Log;
	UPROPERTY()
	EVexKit_AttribOwner LocalVarAttribOwner;
	UPROPERTY()
	TArray<FVexKit_TypeTerm> LocalVarTypes;
	UPROPERTY()
	FVexKit_ChannelVariables ChannelVariables;
	UPROPERTY()
	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	UPROPERTY()
	bool bInvertGroupPattern = false;
	UPROPERTY()
	bool bForceSingleThread = false;

	EParallelForFlags ParallelForFlags = EParallelForFlags::ForceSingleThread;

	void Commit(bool bReset=true);
	FInt64Vector ParallelPrefixSum(int64 InMin, int64 InMax);
	void Reset();
	void Wrangle(EVexKit_AttribOwner InAttribOwner, TFunctionRef<void(FVexKit_VexContextInstance& InVexContext)> InBody);
	static bool PickVertexOffset(FVexKit_Geo& OutGeo, int64 OutVertexIndex, int64 OutPrimIndex, const FVexKit_VexContextInstance& InInstance, int64& OutVertexOffset);
};

USTRUCT(BlueprintType)
struct FVexKit_Edge
{
	GENERATED_BODY();
	UPROPERTY()
	int64 PtNum0 = -1;
	UPROPERTY()
	int64 PtNum1 = -1;
	
	FVexKit_Edge() = default;
	FVexKit_Edge(int64 A, int64 B)
	{
		// 确保总是小索引在前
		PtNum0 = FMath::Min(A, B);
		PtNum1 = FMath::Max(A, B);
	}
    
	friend bool operator==(const FVexKit_Edge& Lhs, const FVexKit_Edge& Rhs)
	{
		return Lhs.PtNum0 == Rhs.PtNum0 && Lhs.PtNum1 == Rhs.PtNum1;
	}
    
	friend uint32 GetTypeHash(const FVexKit_Edge& Edge)
	{
		return HashCombine(Edge.PtNum0, Edge.PtNum1);
	}
};

// Edge Group Pattern Type
// Houdini Edge Group Syntax:
// n       - All edges in primitive n
// pn      - Edges with point n
// nem     - Edge m of primitive n
// pa-b    - Edge between point a and point b
UENUM(BlueprintType)
enum class EVexKit_EdgePatternType : uint8
{
	PrimitiveEdges,    // n - all edges of primitive n
	PointEdges,        // pn - edges containing point n
	PrimitiveEdgeIndex,// nem - edge m of primitive n
	PointPair,         // pa-b - edge between point a and b
};

USTRUCT(BlueprintType)
struct FVexKit_EdgePatternData
{
	GENERATED_BODY();
	
	UPROPERTY()
	EVexKit_EdgePatternType Type = EVexKit_EdgePatternType::PrimitiveEdges;
	UPROPERTY()
	EVexKit_GroupPatternPrefixFlag PrefixFlag = EVexKit_GroupPatternPrefixFlag::Union;
	UPROPERTY()
	TArray<FVector4> NumericRanges; // (start, end, step, keep) for first number
	UPROPERTY()
	TArray<FVector4> SecondNumericRanges; // for edge index or second point
};

