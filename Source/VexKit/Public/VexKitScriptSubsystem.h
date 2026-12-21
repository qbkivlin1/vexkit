#pragma once
#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "VexKitType.h"
#include "VexKitScriptSubsystem.generated.h"

UCLASS(MinimalAPI)
class UVexKitScriptSubsystem : public UEngineSubsystem
{
	GENERATED_BODY()
public:
	// Token
	struct FToken
	{
		EVexKit_TokenType Type; FString Literal; int32 Line, Col;
		FToken() = default;
		FToken(EVexKit_TokenType T) : Type(T), Literal("generated token"), Line(-1), Col(-1) {}
		FToken(EVexKit_TokenType T, FString L, int32 Li, int32 C) : Type(T), Literal(L), Line(Li), Col(C) {}
		VEXKIT_API FString ToString();
	};

	// Native Function Library
	struct FNativeFunctionLibrary
	{
		TMap<FString, TArray<int32>> NameToIndex;
		TArray<FVexKit_NativeFunction> Functions;
		uint32 Hash;
		void Reset() { NameToIndex.Reset(); Functions.Reset(); Hash = 0; }
	} NativeFunctionLibrary;
	
	static FNativeFunctionLibrary& GetNativeFunctionLibrary();
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	void RegisterNativeFunctions();
	
	// 反汇编 VEX 字节码
	VEXKIT_API static FString Disassemble(const FVexKit_Assembly& Assembly);

	using FScopeHandle = int32;
	using FFunctionHandle = int32;
	using FValueHandle = int32;

	// ============================================================================
	// Expression Data - Base & CRTP
	// ============================================================================
	class FExprData
	{
	public:
		virtual ~FExprData() = default;
		virtual EVexKit_ExprType GetExprType() { return EVexKit_ExprType::EMPTY; }
		template<typename T> T* Get() { return static_cast<T*>(this); }
		bool IsPrimaryTrue() { return GetExprType() == EVexKit_ExprType::PRIMARY && Get<struct FExprData_Primary>()->Token.Type == EVexKit_TokenType::BOOL_YES; }
		bool IsPrimaryFalse() { return GetExprType() == EVexKit_ExprType::PRIMARY && Get<struct FExprData_Primary>()->Token.Type == EVexKit_TokenType::BOOL_NO; }
		bool IsPrimaryEmpty() { return GetExprType() == EVexKit_ExprType::PRIMARY && Get<struct FExprData_Primary>()->Token.Type == EVexKit_TokenType::VOID; }
	};
	using FExpressionHandle = TSharedPtr<FExprData>;

#define DECL_EXPR(Name, Type) struct Name : TExprData<Name> { static constexpr EVexKit_ExprType ExprType = Type;
#define END_EXPR };
	template<typename T> struct TExprData : FExprData { EVexKit_ExprType GetExprType() override { return T::ExprType; } };

	DECL_EXPR(FExprData_TypeCase, EVexKit_ExprType::TYPE_CAST)
		bool bArray; FToken Token; FExpressionHandle RightExpr;
		FExprData_TypeCase(bool A, const FToken& T, const FExpressionHandle& R) : bArray(A), Token(T), RightExpr(R) {}
	END_EXPR

	DECL_EXPR(FExprData_Primary, EVexKit_ExprType::PRIMARY)
		FToken Token;
		explicit FExprData_Primary(const FToken& T) : Token(T) {}
	END_EXPR

	DECL_EXPR(FExprData_Literal1D, EVexKit_ExprType::LITERAL_1D)
		FToken Token; TArray<FExpressionHandle> Args;
		FExprData_Literal1D(const FToken& T, const TArray<FExpressionHandle>& A) : Token(T), Args(A) {}
	END_EXPR

	DECL_EXPR(FExprData_Literal2D, EVexKit_ExprType::LITERAL_2D)
		FToken Token; TArray<FExpressionHandle> Args;
		FExprData_Literal2D(const FToken& T, const TArray<FExpressionHandle>& A) : Token(T), Args(A) {}
	END_EXPR

	DECL_EXPR(FExprData_Call, EVexKit_ExprType::CALL)
		FToken Token; TArray<FExpressionHandle> Args;
		FExprData_Call(const FToken& T, const TArray<FExpressionHandle>& A) : Token(T), Args(A) {}
	END_EXPR

	DECL_EXPR(FExprData_Binary, EVexKit_ExprType::BINARY)
		FToken Token; FExpressionHandle Left, Right;
		FExprData_Binary(const FToken& T, const FExpressionHandle& L, const FExpressionHandle& R) : Token(T), Left(L), Right(R) {}
	END_EXPR

	DECL_EXPR(FExprData_ArgumentSeparator, EVexKit_ExprType::ARGUMENT_SEPARATOR)
		FToken Token; FExpressionHandle Left, Right;
		FExprData_ArgumentSeparator(const FToken& T, const FExpressionHandle& L, const FExpressionHandle& R) : Token(T), Left(L), Right(R) {}
	END_EXPR

	DECL_EXPR(FExprData_LogicalAnd, EVexKit_ExprType::LOGICAL_AND)
		FToken Token; TArray<FExpressionHandle> Exprs;
		FExprData_LogicalAnd(const FToken& T, const TArray<FExpressionHandle>& E) : Token(T), Exprs(E) {}
	END_EXPR

	DECL_EXPR(FExprData_LogicalOr, EVexKit_ExprType::LOGICAL_OR)
		FToken Token; TArray<FExpressionHandle> Exprs;
		FExprData_LogicalOr(const FToken& T, const TArray<FExpressionHandle>& E) : Token(T), Exprs(E) {}
	END_EXPR

	DECL_EXPR(FExprData_Ternary, EVexKit_ExprType::TERNARY)
		FToken Token; FExpressionHandle Left, Mid, Right;
		FExprData_Ternary(const FToken& T, const FExpressionHandle& L, const FExpressionHandle& M, const FExpressionHandle& R) : Token(T), Left(L), Mid(M), Right(R) {}
	END_EXPR

	DECL_EXPR(FExprData_Unary, EVexKit_ExprType::UNARY)
		FToken Token; FExpressionHandle Expr;
		FExprData_Unary(const FToken& T, const FExpressionHandle& E) : Token(T), Expr(E) {}
	END_EXPR

	DECL_EXPR(FExprData_DotIndex, EVexKit_ExprType::DOT_INDEX)
		FExpressionHandle Left; FToken Token;
		FExprData_DotIndex(const FExpressionHandle& L, const FToken& T) : Left(L), Token(T) {}
	END_EXPR

	DECL_EXPR(FExprData_SliceIndex, EVexKit_ExprType::SLICE_INDEX)
		FToken Token; FExpressionHandle Left, Mid, Right;
		FExprData_SliceIndex(const FToken& T, const FExpressionHandle& L, const FExpressionHandle& M, const FExpressionHandle& R) : Token(T), Left(L), Mid(M), Right(R) {}
	END_EXPR

	DECL_EXPR(FExprData_BracketIndex, EVexKit_ExprType::BRACKET_INDEX)
		FToken Token; TArray<FExpressionHandle> Exprs;
		FExprData_BracketIndex(const FToken& T, const TArray<FExpressionHandle>& E) : Token(T), Exprs(E) {}
	END_EXPR
#undef DECL_EXPR
#undef END_EXPR

	// ============================================================================
	// Statement Data - Base & CRTP
	// ============================================================================
	class FStmtData
	{
	public:
		virtual ~FStmtData() = default;
		virtual EVexKit_StmtType GetStmtType() = 0;
		template<typename T> T* Get() { return static_cast<T*>(this); }
	};
	using FStatementHandle = TSharedPtr<FStmtData>;

#define DECL_STMT(Name, Type) struct Name : TStmtData<Name> { static constexpr EVexKit_StmtType StmtType = Type;
#define END_STMT };
	template<typename T> struct TStmtData : FStmtData { EVexKit_StmtType GetStmtType() override { return T::StmtType; } };

	struct FStmtDeclItem { FToken Type; bool bArray; FToken Identifier; };

	DECL_STMT(FStmtData_Continue, EVexKit_StmtType::CONTINUE) END_STMT
	DECL_STMT(FStmtData_Break, EVexKit_StmtType::BREAK) END_STMT
	DECL_STMT(FStmtData_Empty, EVexKit_StmtType::EMPTY) END_STMT

	DECL_STMT(FStmtData_Return, EVexKit_StmtType::RETURN)
		FExpressionHandle Expr;
		FStmtData_Return(const FExpressionHandle& E) : Expr(E) {}
	END_STMT

	DECL_STMT(FStmtData_FuncDecl, EVexKit_StmtType::FUNCTION_DECLARATION)
		const FStmtDeclItem Ret; const FToken FuncIdentifier;
		const TArray<FStmtDeclItem> Params; const FStatementHandle Body;
		FStmtData_FuncDecl(const FStmtDeclItem& R, const FToken& F, const TArray<FStmtDeclItem>& P, const FStatementHandle& B) : Ret(R), FuncIdentifier(F), Params(P), Body(B) {}
	END_STMT

	DECL_STMT(FStmtData_For, EVexKit_StmtType::FOR)
		const FStatementHandle InitStmt, BodyStmt; const FExpressionHandle ConditionExpr, IncrementExpr;
		FStmtData_For(const FStatementHandle& I, const FStatementHandle& B, const FExpressionHandle& C, const FExpressionHandle& Inc) : InitStmt(I), BodyStmt(B), ConditionExpr(C), IncrementExpr(Inc) {}
	END_STMT

	DECL_STMT(FStmtData_Foreach, EVexKit_StmtType::FOREACH)
		const TArray<FToken> Tokens; const FStatementHandle BodyStmt;
		FStmtData_Foreach(const TArray<FToken>& T, const FStatementHandle& B) : Tokens(T), BodyStmt(B) {}
	END_STMT

	DECL_STMT(FStmtData_DoWhile, EVexKit_StmtType::DO_WHILE)
		const FStatementHandle BodyStmt; const FExpressionHandle ConditionExpr;
		FStmtData_DoWhile(const FStatementHandle& B, const FExpressionHandle& C) : BodyStmt(B), ConditionExpr(C) {}
	END_STMT

	DECL_STMT(FStmtData_While, EVexKit_StmtType::WHILE)
		const FStatementHandle BodyStmt; const FExpressionHandle ConditionExpr;
		FStmtData_While(const FStatementHandle& B, const FExpressionHandle& C) : BodyStmt(B), ConditionExpr(C) {}
	END_STMT

	DECL_STMT(FStmtData_If, EVexKit_StmtType::IF)
		const FStatementHandle TrueStmt, FalseStmt; const FExpressionHandle ConditionExpr;
		FStmtData_If(const FStatementHandle& T, const FStatementHandle& F, const FExpressionHandle& C) : TrueStmt(T), FalseStmt(F), ConditionExpr(C) {}
	END_STMT

	DECL_STMT(FStmtData_Block, EVexKit_StmtType::BLOCK)
		const TArray<FStatementHandle> BodyStmts;
		explicit FStmtData_Block(const TArray<FStatementHandle>& B) : BodyStmts(B) {}
	END_STMT

	DECL_STMT(FStmtData_VarDecl, EVexKit_StmtType::VARIABLE_DECLARATION)
		const TArray<FStmtDeclItem> Vars; const FExpressionHandle AssignExpr;
		FStmtData_VarDecl(const TArray<FStmtDeclItem>& V, const FExpressionHandle& A) : Vars(V), AssignExpr(A) {}
	END_STMT

	DECL_STMT(FStmtData_Expr, EVexKit_StmtType::EXPRESSION)
		const FExpressionHandle Expr;
		explicit FStmtData_Expr(const FExpressionHandle& E) : Expr(E) {}
	END_STMT
#undef DECL_STMT
#undef END_STMT

	// Error Types
	struct FParserError { FString Message; };
	struct FRuntimeError { FToken Token; FString Message; };

	// ============================================================================
	// Reporter - Error/Log Handler
	// ============================================================================
	struct VEXKIT_API FReporter
	{
		FString Log; bool bHasCompileError = false;
		FReporter() : Log(TEXT("")), bHasCompileError(false) {}
		void LogInfo(FString Msg);
		void LogError(int32 Line, int32 Col, FString Msg);
		void LogError(FToken Token, FString Msg);
		void Report(int32 Line, int32 Col, FString Where, FString Msg);
		void ThrowError(FToken Token, FString Msg);
	};

	// ============================================================================
	// Scanner - Lexer
	// ============================================================================
	struct VEXKIT_API FScanner
	{
		FScanner(FString Source, FReporter* Reporter);
		bool bCommentToken = false, bErrorToken = false, bWhitespaceToken = false;
		TArray<FToken> Tokens;
		FReporter* Reporter;
		FString Source, LineCurr;
		const TCHAR* Buffer = nullptr;
		int32 Start = 0, Current = 0, CurrColStart = 0, Line = 1;

		FString SubString(FString& S, int32 B, int32 E);
		bool IsAtEnd() { return Current >= Source.Len(); }
		TCHAR Advance() { return Source[Current++]; }
		void AddToken2(EVexKit_TokenType T, FString L);
		void AddToken1(EVexKit_TokenType T) { AddToken2(T, TEXT("")); }
		bool Match(TCHAR E);
		TCHAR Peek() { return IsAtEnd() ? '\0' : Source[Current]; }
		TCHAR PeekNext() { return Current + 1 >= Source.Len() ? '\0' : Source[Current + 1]; }
		TCHAR PeekOffset(int32 O) { return Current + O >= Source.Len() ? '\0' : Source[Current + O]; }
		void String();
		bool IsDigit(TCHAR C) { return C >= '0' && C <= '9'; }
		void Number();
		bool IsAttributeIdentifier(TCHAR C);
		void AttributeIdentifier();
		bool IsAlpha(TCHAR C) { return (C >= 'a' && C <= 'z') || (C >= 'A' && C <= 'Z') || C == '_'; }
		bool IsAlphaNumeric(TCHAR C) { return IsAlpha(C) || IsDigit(C); }
		void Identifier();
		void ScanToken();
		void Scan();
		void DebugTokens();
	};

	// ============================================================================
	// Parser Base - Token Navigation
	// ============================================================================
	struct FParserBase
	{
		TArray<FToken> Tokens; FReporter* Reporter; int32 Current = 0; bool bParserError = false;
		FParserBase(TArray<FToken> T, FReporter* R) : Tokens(T), Reporter(R) {}
		FToken Previous() { return Tokens[Current - 1]; }
		FToken Peek(int32 O = 0) { return Tokens[Current + O]; }
		bool IsAtEnd() { return Peek().Type == EVexKit_TokenType::END_OF_FILE; }
		FToken Advance() { if (!IsAtEnd()) Current++; return Previous(); }
		bool CheckType(EVexKit_TokenType T) { return !IsAtEnd() && Peek().Type == T; }
		bool Match(EVexKit_TokenType T) { if (CheckType(T)) { Advance(); return true; } return false; }
		template<typename... Args> bool Match(EVexKit_TokenType T, Args... A) { return Match(T) || Match(A...); }
		bool Consume(EVexKit_TokenType T, FString M, FToken& O) { if (CheckType(T)) { O = Advance(); return true; } Reporter->ThrowError(Peek(), M); return false; }
		bool Consume(EVexKit_TokenType T, FString M) { FToken D; return Consume(T, M, D); }
	};

	// ============================================================================
	// Group Pattern Parser
	// ============================================================================
	struct FGroupPatternParser : FParserBase
	{
		TArray<FVexKit_GroupPatternData> Patterns;
		FGroupPatternParser(TArray<FToken> T, FReporter* R) : FParserBase(T, R) {}
		void Synchronize();
		void Parse();
		bool ParsePattern(FVexKit_GroupPatternData& Out);
		bool ParseNumericRangeFromToken(FVector4& Out);
		bool ParseAttributeComparison(FVexKit_GroupPatternData& Out);
		bool ParseGroupName(FVexKit_GroupPatternData& Out);
		bool ParseOperator(EVexKit_TokenType& Out);
		bool ParseValueList(FVexKit_GroupPatternData& Out);
		bool ParseComponentIndex(int64& Out);
		bool ParseNumericRangeFromStr(const FString& S, FVector4& Out);
	};

	// ============================================================================
	// Edge Group Pattern Parser
	// ============================================================================
	struct FEdgeGroupPatternParser : FParserBase
	{
		TArray<FVexKit_EdgePatternData> Patterns;
		FEdgeGroupPatternParser(TArray<FToken> T, FReporter* R) : FParserBase(T, R) {}
		void Synchronize();
		void Parse();
		bool ParsePattern(FVexKit_EdgePatternData& Out);
		bool ParseNumericRangeFromToken(FVector4& Out);
	};

	// ============================================================================
	// Parser - AST Builder
	// ============================================================================
	struct FParser : FParserBase
	{
		FParser(TArray<FToken> T, FReporter* R) : FParserBase(T, R) {}
		TArray<FExpressionHandle> ExprsForDebug;
		TArray<FStatementHandle> StmtsForDebug, Stmts;
		FVexKit_ChannelVariables ChannelVariables;

		FToken Peek(int32 O = 0) { return Tokens[Current - O]; } // Note: different from base
		template<typename... Args> bool MatchSeq(EVexKit_TokenType T, Args... A);
		bool MatchSeq(EVexKit_TokenType T) { return Match(T); }
		void Synchronize();
		void Parse();

		template<typename T> FExpressionHandle MakeExpr(T* D) { auto E = TSharedPtr<FExprData>(D); ExprsForDebug.Add(E); return E; }
		template<typename T> FStatementHandle MakeStmt(T* D) { auto S = TSharedPtr<FStmtData>(D); StmtsForDebug.Add(S); return S; }

		FExpressionHandle BuiltinTrueExpr, BuiltinFalseExpr, BuiltinEmptyExpr, BuiltinZeroExpr, BuiltinMinusOneExpr, BuiltinOneExpr;
		FStatementHandle BuiltinEmptyStmt;

		// Expression parsing (precedence climbing)
		bool Primary(FExpressionHandle& O);
		bool Index(FExpressionHandle& O);
		bool Unary(FExpressionHandle& O);
		bool Factor(FExpressionHandle& O);
		bool Term(FExpressionHandle& O);
		bool Comparison(FExpressionHandle& O);
		bool Equality(FExpressionHandle& O);
		bool BitwiseAnd(FExpressionHandle& O);
		bool BitwiseXOr(FExpressionHandle& O);
		bool BitwiseOr(FExpressionHandle& O);
		bool LogicalAnd(FExpressionHandle& O);
		bool LogicalOr(FExpressionHandle& O);
		bool TernaryConditional(FExpressionHandle& O);
		bool VariableAssignment(FExpressionHandle& O);
		bool ArgumentSeparator(FExpressionHandle& O);
		bool Expression(FExpressionHandle& O) { return ArgumentSeparator(O); }

		// Statement parsing
		bool ContinueStmt(FStatementHandle& O);
		bool BreakStmt(FStatementHandle& O);
		bool ReturnStmt(FStatementHandle& O);
		bool ForStmt(FStatementHandle& O);
		bool DoWhileStmt(FStatementHandle& O);
		bool WhileStmt(FStatementHandle& O);
		bool IfStmt(FStatementHandle& O);
		bool BlockStmt(FStatementHandle& O);
		bool FuncDeclStmt(FStatementHandle& O);
		bool VarDeclStmt(FStatementHandle& O);
		bool DeclStmt(FStatementHandle& O);
		bool ExprStmt(FStatementHandle& O);
		bool ForeachStmt(FStatementHandle& O);
		bool Statement(FStatementHandle& O);
		void ResolveChannelFunction(FExpressionHandle& E);
	};

	// ============================================================================
	// Scope & Jump
	// ============================================================================
	struct FScope
	{
		FScopeHandle ParentScopeHandle = 0, VariableScopeHandle = 0;
		TArray<FScopeHandle> ChildScopeHandles;
		TMap<FString, FValueHandle> VariableMap;
		TMultiMap<FString, FFunctionHandle> FunctionMap;
		int32 BaseVariableSlot = 0, LocalVariableSlot = 0;
		FScope(FScopeHandle P, FScopeHandle V, int32 B) : ParentScopeHandle(P), VariableScopeHandle(V), BaseVariableSlot(B) {}
		int32 GetVariableSlot() const { return BaseVariableSlot + LocalVariableSlot; }
	};

	struct FJump
	{
		TArray<int32> BreakJumpAddresses; int32 LoopStart;
		FJump(int32 L) : LoopStart(L) {}
	};

	struct FIdentifierGenerator
	{
		int32 Index = -1;
		FString UniquePrefix = TEXT("__VexKitIdentifier__");
		FString Generate() { return UniquePrefix + FString::FromInt(++Index); }
	};

	struct FUseFunctionContext { bool bSkipRetTypeTerm = false; int32 CastOffset = -1; bool bUseOp = false, bUseIndex = false; };

	// ============================================================================
	// Resolver - Type Check & Bytecode Emit
	// ============================================================================
	struct FResolver
	{
		FResolver(TArray<FToken> Tokens, TArray<FStatementHandle> Stmts, FReporter* Reporter, FVexKit_Assembly* Assembly);
		TArray<FToken> Tokens;
		TArray<FStatementHandle> Stmts;
		TArray<FScope> Scopes;
		FScopeHandle CurrentScopeHandle = -1, GlobalScopeHandle = -1, DeadScopeHandle = -1;
		FReporter* Reporter;
		FVexKit_Assembly* Assembly;
		TArray<FVexKit_FunctionTypeTerm> DebugUsedFunctions;
		TArray<FFunctionHandle> FunctionStack;
		FVexKit_ScriptFunction* CurrentFunction = nullptr;
		TArray<FJump> JumpStack;
		FIdentifierGenerator IdentifierGenerator;

		// Const caches
		TMap<FString, FValueHandle> BuiltinNamedConstHandleMap;
		TMap<int32, FValueHandle> BuiltinIndexConstHandleMap;
		TMap<EVexKit_VarType, FValueHandle> BuiltinSingleDefaultConstHandleMap, BuiltinArrayDefaultConstHandleMap;
		TMap<double, FValueHandle> FloatConstHandle;
		TMap<int64, FValueHandle> IntConstHandle;
		TMap<FString, FValueHandle> StringConstHandle;

		void ConstInitialize();
		void GlobalVariableSlotInitialize();
		FValueHandle GetDefaultConstValueHandle(FVexKit_TypeTerm T) { return T.bArray ? BuiltinArrayDefaultConstHandleMap[T.Type] : BuiltinSingleDefaultConstHandleMap[T.Type]; }

		void Resolve();
		bool ResolveExpr(const FVexKit_TypeTerm& Expect, const FExpressionHandle& E, FVexKit_TypeTerm& Out);
		bool ResolveStmt(const FStatementHandle& S);
		bool ResolveToken();

		void BeginScope(bool bFunc = false);
		void EndScope();
		FFunctionHandle DeclareFunction(FStmtData_FuncDecl* F);
		FFunctionHandle DeclareFunction(FVexKit_FunctionTypeTerm& F);
		void EndDeclareFunction();
		bool DeclareBuiltinConst(FValueHandle H, FVexKit_TypeTerm& Out);
		bool DeclareConst(FExpressionHandle E, FVexKit_TypeTerm& Out);
		bool DeclareGlobalVariable(FVexKit_TypeTerm T, int32 I, FVexKit_TypeTerm& Out);
		bool DeclareVariable(FToken Id, FToken Type, bool bArr, FVexKit_TypeTerm& Out, bool bFuncArg = false);
		bool UseNamedConst(FToken Id, FVexKit_TypeTerm& Out);
		bool UseVariable(FToken Id, FVexKit_TypeTerm& Out);
		bool UseFunction(FToken Id, TArray<FVexKit_TypeTerm> Args, FUseFunctionContext Ctx, FVexKit_FunctionTypeTerm& Out);
		bool UseOperator(FToken Op, TArray<FVexKit_TypeTerm> Args, FVexKit_FunctionTypeTerm& Out);
		bool UseCast(FVexKit_TypeTerm From, FVexKit_TypeTerm To, int32 Off, FVexKit_FunctionTypeTerm& Out);
		bool UseSliceIndex(FVexKit_TypeTerm C, FVexKit_FunctionTypeTerm& Out);
		bool UseIndex(FVexKit_TypeTerm C, FVexKit_TypeTerm I, FVexKit_FunctionTypeTerm& Out);
		bool UseSwizzle(FVexKit_TypeTerm C, int32 N, FVexKit_FunctionTypeTerm& Out);
		void UsePop();

		bool IsAttributeIdentifier(FString& Id) const { return Id.Contains(TEXT("@")); }
		bool IsNamedConstIdentifier(FString& Id) const { return BuiltinNamedConstHandleMap.Contains(Id); }
		FVexKit_TypeTerm GetAttributeIdentifierTypeTerm(FString& Id) const;

		void UseBreak();
		void UseContinue();
		void UseReturn();
		int32 GetCurrentAddress() { return CurrentFunction->CodeScript.GetCurrentAddress(); }
		int32 UseJump() { return CurrentFunction->CodeScript.BeginWriteOpJump(); }
		int32 UseJumpIfFalse() { return CurrentFunction->CodeScript.BeginWriteOpJump(true); }
		void PatchJump(int32 A) { CurrentFunction->CodeScript.EndWriteOpJump(A); }
		void UseLoop(int32 A) { CurrentFunction->CodeScript.WriteOpLoop(A); }
		void ResolveBreak();

		// 调试信息：从表达式中提取 Token
		static FToken ExtractToken(const FExpressionHandle& E);
		// 调试信息：记录当前字节码地址对应的源码位置（纯函数式，无副作用）
		void EmitDebugLine(const FToken& T) { 
			if (CurrentFunction && T.Line > 0) {
				CurrentFunction->DebugInfo.EmitLine(GetCurrentAddress(), T.Line, T.Col); 
			}
		}
	};

	// ============================================================================
	// Interpreter - VM
	// ============================================================================
	struct FInterpreter
	{
		FVexKit_VexContextInstance* VexContext;
		FVexKit_Assembly* Assembly;

		// 调试状态（可选，由 Asset 提供）
		FVexDebugState* DebugState = nullptr;

		// 调试上下文
		FGuid DebugNodeGuid;        // 当前节点 GUID（用于断点匹配）
		int64 DebugElement = -1;    // 当前元素索引
		int64 DebugTotalElements = 0; // 总元素数

		FInterpreter(FVexKit_Assembly* A, FVexKit_VexContextInstance* V) : VexContext(V), Assembly(A) {}

		// 设置调试上下文
		void SetDebugContext(FVexDebugState* InDebugState, const FGuid& NodeGuid, int64 Element, int64 TotalElements)
		{
			DebugState = InDebugState;
			DebugNodeGuid = NodeGuid;
			DebugElement = Element;
			DebugTotalElements = TotalElements;
		}

		void Run();
	};
};
