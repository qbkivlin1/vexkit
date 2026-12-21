#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionLibrary.h"
#include "VexKitFunctions/VexKitFunctionRegistry.h"
#include "VexKitFunctions/VexKitFunctionString.h"
UE_DISABLE_OPTIMIZATION

// CVar 用于切换新旧函数注册系统
TAutoConsoleVariable<int32> CVarVexKitUseNewFuncRegistry(
    TEXT("VexKit.UseNewFuncRegistry"),
    1,
    TEXT("0 = Use old NativeFunctionLibrary (UFUNCTION based)\n")
    TEXT("1 = Use new FVexFuncRegistry (static registration based)"),
    ECVF_Default
);

// 反汇编 VEX 字节码
FString UVexKitScriptSubsystem::Disassemble(const FVexKit_Assembly& Assembly)
{
    FString Result;
    auto& NL = GetNativeFunctionLibrary();
    auto& FR = FVexFuncRegistry::Get();

    // 生成函数签名字符串的 lambda
    auto GetSignature = [](const FVexKit_FunctionTypeTerm& FT) -> FString {
        // Flag 名称映射
        static const TCHAR* FlagNames[] = { TEXT("NONE"), TEXT("OP"), TEXT("OP_REF"), TEXT("INDEX"), TEXT("CONV"), TEXT("FN") };
        FString Sig = FT.FunctionIdentifier + TEXT("(");
        for (int32 I = 0; I < FT.ArgTypeTerms.Num(); I++) {
            if (I > 0) Sig += TEXT(", ");
            const auto& T = FT.ArgTypeTerms[I];
            Sig += VexKit_Static::VarTypeInverseMap.Contains(T.Type) ? VexKit_Static::VarTypeInverseMap[T.Type] : TEXT("?");
            if (T.bArray) Sig += TEXT("[]");
        }
        Sig += TEXT(") [");
        Sig += FlagNames[static_cast<uint8>(FT.NativeFunctionFlags)];
        Sig += TEXT("]");
        return Sig;
    };

    for (int32 FuncIdx = 0; FuncIdx < Assembly.ScriptFunctions.Num(); FuncIdx++)
    {
        const FVexKit_ScriptFunction& Func = Assembly.ScriptFunctions[FuncIdx];
        Result += FString::Printf(TEXT("=== Function %d ===\n"), FuncIdx);

        // 输出行号表
        if (Func.DebugInfo.LineTable.Num() > 0)
        {
            Result += TEXT("LineTable: ");
            for (int32 I = 0; I < Func.DebugInfo.LineTable.Num(); I++)
            {
                const auto& Entry = Func.DebugInfo.LineTable[I];
                if (I > 0) Result += TEXT(", ");
                Result += FString::Printf(TEXT("%d->L%d"), Entry.BytecodeOffset, Entry.SourceLine);
            }
            Result += TEXT("\n");
        }

        FMemoryReader Reader(Func.CodeScript.Code, true);
        int32 Addr = 0;
        int32 LineIndex = 0;  // 用于带状态的行号查询
        int32 LastLine = -1;  // 上一条指令的行号

        while (!Reader.AtEnd())
        {
            Addr = Reader.Tell();

            // 查询当前地址对应的行号
            int32 CurrentLine = Func.DebugInfo.GetLineNumber(Addr, LineIndex);
            FString LinePrefix;
            if (CurrentLine > 0 && CurrentLine != LastLine)
            {
                LinePrefix = FString::Printf(TEXT("L%-4d "), CurrentLine);
                LastLine = CurrentLine;
            }
            else
            {
                LinePrefix = TEXT("      ");
            }

            EVexKit_OpCode Op;
            Reader << Op;

            switch (Op)
            {
            case EVexKit_OpCode::OP_CAST:
                {
                    int32 I, O; Reader << I << O;
                    FString Sig = NL.Functions.IsValidIndex(I) ? GetSignature(NL.Functions[I].FunctionTypeTerm) : TEXT("?");
                    Result += FString::Printf(TEXT("%s%04d: OP_CAST %d %d  ; %s\n"), *LinePrefix, Addr, I, O, *Sig);
                }
                break;
            case EVexKit_OpCode::OP_CAST_REGISTRY:
                {
                    int32 I, O; Reader << I << O;
                    FString Sig = FR.GetAll().IsValidIndex(I) ? GetSignature(FR.GetAll()[I].FuncTerm) : TEXT("?");
                    Result += FString::Printf(TEXT("%s%04d: OP_CAST_REGISTRY %d %d  ; %s\n"), *LinePrefix, Addr, I, O, *Sig);
                }
                break;
            case EVexKit_OpCode::OP_CALL_NATIVE:
                {
                    int32 I; Reader << I;
                    FString Sig = NL.Functions.IsValidIndex(I) ? GetSignature(NL.Functions[I].FunctionTypeTerm) : TEXT("?");
                    Result += FString::Printf(TEXT("%s%04d: OP_CALL_NATIVE %d  ; %s\n"), *LinePrefix, Addr, I, *Sig);
                }
                break;
            case EVexKit_OpCode::OP_CALL_REGISTRY:
                {
                    int32 I; Reader << I;
                    FString Sig = FR.GetAll().IsValidIndex(I) ? GetSignature(FR.GetAll()[I].FuncTerm) : TEXT("?");
                    Result += FString::Printf(TEXT("%s%04d: OP_CALL_REGISTRY %d  ; %s\n"), *LinePrefix, Addr, I, *Sig);
                }
                break;
            case EVexKit_OpCode::OP_CALL_SCRIPT:
                {
                    int32 I; Reader << I;
                    Result += FString::Printf(TEXT("%s%04d: OP_CALL_SCRIPT %d\n"), *LinePrefix, Addr, I);
                }
                break;
            case EVexKit_OpCode::OP_PRINTF:
                {
                    int32 N; Reader << N;
                    TArray<EVexKit_VarType> Types; Types.SetNum(N);
                    for (int32 I = 0; I < N; I++) Reader << Types[I];
                    FString TypeStr;
                    for (int32 I = 0; I < N; I++) {
                        if (I > 0) TypeStr += TEXT(", ");
                        TypeStr += VexKit_Static::VarTypeInverseMap.Contains(Types[I]) ? VexKit_Static::VarTypeInverseMap[Types[I]] : TEXT("?");
                    }
                    Result += FString::Printf(TEXT("%s%04d: OP_PRINTF %d  ; printf(%s)\n"), *LinePrefix, Addr, N, *TypeStr);
                }
                break;
            case EVexKit_OpCode::OP_LOOP:
                {
                    int32 I; Reader << I;
                    Result += FString::Printf(TEXT("%s%04d: OP_LOOP %d  ; -> %d\n"), *LinePrefix, Addr, I, Addr - I + 4);
                }
                break;
            case EVexKit_OpCode::OP_JUMP:
                {
                    int32 I; Reader << I;
                    Result += FString::Printf(TEXT("%s%04d: OP_JUMP %d  ; -> %d\n"), *LinePrefix, Addr, I, Addr + I + 5);
                }
                break;
            case EVexKit_OpCode::OP_JUMP_IF_FALSE:
                {
                    int32 I; Reader << I;
                    Result += FString::Printf(TEXT("%s%04d: OP_JUMP_IF_FALSE %d  ; -> %d\n"), *LinePrefix, Addr, I, Addr + I + 5);
                }
                break;
            case EVexKit_OpCode::OP_GET_VAR:
                {
                    int32 I; Reader << I;
                    Result += FString::Printf(TEXT("%s%04d: OP_GET_VAR %d\n"), *LinePrefix, Addr, I);
                }
                break;
            case EVexKit_OpCode::OP_DECLARE_VAR:
                {
                    int32 I; Reader << I;
                    FString VarName = Assembly.VariableSlots.IsValidIndex(I) ? FString::Printf(TEXT("slot%d"), Assembly.VariableSlots[I].Slot) : TEXT("?");
                    Result += FString::Printf(TEXT("%s%04d: OP_DECLARE_VAR %d  ; %s\n"), *LinePrefix, Addr, I, *VarName);
                }
                break;
            case EVexKit_OpCode::OP_DECLARE_GLOBAL:
                {
                    int32 I; Reader << I;
                    FString VarName = Assembly.GlobalVariables.IsValidIndex(I) ? Assembly.GlobalVariables[I].Identifier : TEXT("?");
                    Result += FString::Printf(TEXT("%s%04d: OP_DECLARE_GLOBAL %d  ; %s\n"), *LinePrefix, Addr, I, *VarName);
                }
                break;
            case EVexKit_OpCode::OP_GET_CONST:
                {
                    int32 I; Reader << I;
                    Result += FString::Printf(TEXT("%s%04d: OP_GET_CONST %d\n"), *LinePrefix, Addr, I);
                }
                break;
            case EVexKit_OpCode::OP_RETURN:
                Result += FString::Printf(TEXT("%s%04d: OP_RETURN\n"), *LinePrefix, Addr);
                break;
            case EVexKit_OpCode::OP_POP:
                Result += FString::Printf(TEXT("%s%04d: OP_POP\n"), *LinePrefix, Addr);
                break;
            default:
                Result += FString::Printf(TEXT("%s%04d: UNKNOWN(%d)\n"), *LinePrefix, Addr, (int32)Op);
                break;
            }
        }
        Result += TEXT("\n");
    }
    return Result;
}

FString UVexKitScriptSubsystem::FToken::ToString() { return FString::Printf(TEXT("[L%d:%d] %s %s"), Line, Col, *VCEnumToString(Type), *Literal); }
UVexKitScriptSubsystem::FNativeFunctionLibrary& UVexKitScriptSubsystem::GetNativeFunctionLibrary() { return GEngine->GetEngineSubsystem<UVexKitScriptSubsystem>()->NativeFunctionLibrary; }
void UVexKitScriptSubsystem::Initialize(FSubsystemCollectionBase& C) { Super::Initialize(C); RegisterNativeFunctions(); FVexFuncRegistry::Get().Initialize(); }
void UVexKitScriptSubsystem::Deinitialize() { Super::Deinitialize(); NativeFunctionLibrary.Reset(); }

void UVexKitScriptSubsystem::RegisterNativeFunctions()
{
	NativeFunctionLibrary.Reset();
	TArray<UClass*> DC; GetDerivedClasses(UVexKitFunctionBaseLibrary::StaticClass(), DC, true);
	for (const UClass* C : DC)
	{
		for (TFieldIterator<UFunction> It(C, EFieldIterationFlags::IncludeSuper); It; ++It)
		{
			UFunction* F = *It; if (!F || F->HasAnyFunctionFlags(FUNC_Event | FUNC_BlueprintEvent)) continue;
			TArray<FProperty*> Props; for (TFieldIterator<FProperty> P(F); P && (P->PropertyFlags & CPF_Parm); ++P) Props.Add(*P);
			if (Props.Num() < 2) continue;
			bool bVex = false; if (auto* S = CastField<FStructProperty>(Props.Last())) bVex = S->Struct == FVexKit_VexContextInstance::StaticStruct();
			if (!bVex) continue;

			FVexKit_NativeFunction NF; NF.CodeNative = F; auto& FTT = NF.FunctionTypeTerm;
			for (int32 I = 0; I < Props.Num(); ++I)
			{
				FProperty* P = Props[I]; if (P->PropertyFlags & CPF_ReturnParm) continue;
				int32 Off = P->GetOffset_ForUFunction(), Sz = P->GetSize();
				if (auto* SP = CastField<FStructProperty>(P); SP && SP->Struct == FVexKit_VexContextInstance::StaticStruct()) { NF.VexContextOffset = Off; continue; }
				NF.CodeNativeParamOffsets.Add(Off); NF.CodeNativeParamSizes.Add(Sz);

				FVexKit_TypeTerm& TT = FTT.ArgTypeTerms.AddDefaulted_GetRef(); TT.Type = EVexKit_VarType::VOID; TT.bArray = false; TT.Identifier = P->GetNameCPP();
				FProperty* CP = P; if (auto* AP = CastField<FArrayProperty>(CP)) { TT.bArray = true; CP = AP->Inner; }
				if (CastField<FInt64Property>(CP)) TT.Type = EVexKit_VarType::INT;
				else if (CastField<FDoubleProperty>(CP)) TT.Type = EVexKit_VarType::FLOAT;
				else if (CastField<FStrProperty>(CP)) TT.Type = EVexKit_VarType::STRING;
				else if (auto* SP = CastField<FStructProperty>(CP)) {
					if (SP->Struct == TBaseStructure<FVector2D>::Get()) TT.Type = EVexKit_VarType::VEC2;
					else if (SP->Struct == TBaseStructure<FVector>::Get()) TT.Type = EVexKit_VarType::VEC3;
					else if (SP->Struct == TBaseStructure<FVector4>::Get()) TT.Type = EVexKit_VarType::VEC4;
					else if (SP->Struct == FVexKit_Mat2::StaticStruct()) TT.Type = EVexKit_VarType::MAT2;
					else if (SP->Struct == FVexKit_Mat3::StaticStruct()) TT.Type = EVexKit_VarType::MAT3;
					else if (SP->Struct == TBaseStructure<FMatrix>::Get()) TT.Type = EVexKit_VarType::MAT4;
					else if (SP->Struct == FVexKit_Void::StaticStruct()) TT.Type = EVexKit_VarType::VOID;
					else if (SP->Struct == FVexKit_Dict::StaticStruct()) TT.Type = EVexKit_VarType::DICT;
				}
			}
			FString FN = F->GetName(); FString& FI = FTT.FunctionIdentifier; auto& NFF = FTT.NativeFunctionFlags;
			if (FN.StartsWith(TEXT("OP_"), ESearchCase::CaseSensitive)) {
				FI = FN; int32 Idx; FI.FindLastChar('_', Idx); FI.LeftInline(Idx);
				NFF = EVexKit_NativeFunctionFlags::OPERATOR;
				if (auto* SP = CastField<FStructProperty>(Props[0]); SP && SP->Struct == FVexKit_Void::StaticStruct()) NFF = EVexKit_NativeFunctionFlags::OPERATOR_REF;
			} else if (FN.StartsWith(TEXT("CONV_"), ESearchCase::CaseSensitive)) { FI = TEXT("CONV"); NFF = EVexKit_NativeFunctionFlags::CONV; }
			else if (FN.StartsWith(TEXT("INDEX_"), ESearchCase::CaseSensitive)) {
				FI = TEXT("INDEX"); NFF = EVexKit_NativeFunctionFlags::INDEX;
				FString TI = FN; int32 Idx; TI.FindLastChar('_', Idx); TI.RightChopInline(Idx + 1);
				int32 O = 1; bool bA = TI[O] == 'T'; if (bA) O++;
				FTT.ArgTypeTerms[1].Type = VexKit_Static::PrefixVarTypeMap[FChar::ToLower(TI[O])]; FTT.ArgTypeTerms[1].bArray = bA;
			} else { FI = FN; int32 Idx; FI.FindLastChar('_', Idx); FI.LeftInline(Idx); NFF = EVexKit_NativeFunctionFlags::NORMAL; }
			NativeFunctionLibrary.Hash = HashCombine(GetTypeHash(FTT), NativeFunctionLibrary.Hash);
			int32 Idx = NativeFunctionLibrary.Functions.Add(NF);
			if (!NativeFunctionLibrary.NameToIndex.Contains(FI)) NativeFunctionLibrary.NameToIndex.Add(FI, {});
			NativeFunctionLibrary.NameToIndex[FI].Push(Idx);
		}
	}
}

// Reporter
void UVexKitScriptSubsystem::FReporter::LogInfo(FString M) { Log += FString::Format(TEXT("log: {0}\n"), {M}); }
void UVexKitScriptSubsystem::FReporter::LogError(int32 L, int32 C, FString M) { Report(L, C, "", M); }
void UVexKitScriptSubsystem::FReporter::LogError(FToken T, FString M) { Report(T.Line, T.Col, T.Type == EVexKit_TokenType::END_OF_FILE ? TEXT(" at end") : TEXT(" at '") + T.Literal + TEXT("'"), M); }
void UVexKitScriptSubsystem::FReporter::Report(int32 L, int32 C, FString W, FString M) { Log += FString::Format(TEXT("error: [line {0}:{1}] {2} : {3}\n"), {L, C, W, M}); bHasCompileError = true; }
void UVexKitScriptSubsystem::FReporter::ThrowError(FToken T, FString M) { LogError(T, M); }

// Scanner
UVexKitScriptSubsystem::FScanner::FScanner(FString Src, FReporter* R) : Reporter(R), Source(Src), Buffer(*Src) {}
FString UVexKitScriptSubsystem::FScanner::SubString(FString& S, int32 B, int32 E) { return S.Left(E).RightChop(B); }
void UVexKitScriptSubsystem::FScanner::AddToken2(EVexKit_TokenType T, FString L) { Tokens.Add({T, L, Line, Current - CurrColStart}); }
bool UVexKitScriptSubsystem::FScanner::Match(TCHAR E) { if (IsAtEnd() || Source[Current] != E) return false; Current++; return true; }
void UVexKitScriptSubsystem::FScanner::String() { while (Peek() != '"' && !IsAtEnd()) { if (Peek() == '\n') { Line++; CurrColStart = Current; } else if (Peek() == '\r' && PeekNext() != '\n') { Line++; CurrColStart = Current; } Advance(); } if (IsAtEnd()) { Reporter->LogError(Line, Current - CurrColStart, "unterminated string."); return; } Advance(); AddToken2(EVexKit_TokenType::STRING, SubString(Source, Start + 1, Current - 1)); }
void UVexKitScriptSubsystem::FScanner::Number() { while (IsDigit(Peek())) Advance(); if (Peek() == '.' && IsDigit(PeekNext())) { Advance(); while (IsDigit(Peek())) Advance(); } AddToken2(EVexKit_TokenType::NUMBER, SubString(Source, Start, Current)); }
bool UVexKitScriptSubsystem::FScanner::IsAttributeIdentifier(TCHAR C) { if (VexKit_Static::PrefixVarTypeMap.Contains(C)) { if (Peek() == '@' && IsAlpha(PeekNext())) return true; if (Peek() == '[' && PeekOffset(1) == ']' && PeekOffset(2) == '@' && IsAlpha(PeekOffset(3))) return true; } if (C == '@' && IsAlpha(Peek())) return true; if (C == '[' && Peek() == ']' && PeekOffset(1) == '@' && IsAlpha(PeekOffset(2))) return true; return false; }
void UVexKitScriptSubsystem::FScanner::AttributeIdentifier() { TCHAR C = PeekOffset(-1); int32 PC = 0; if (VexKit_Static::PrefixVarTypeMap.Contains(C)) { if (Peek() == '@' && IsAlpha(PeekNext())) PC = 2; else if (Peek() == '[' && PeekOffset(1) == ']' && PeekOffset(2) == '@' && IsAlpha(PeekOffset(3))) PC = 4; } else if (C == '@' && IsAlpha(Peek())) PC = 1; else if (C == '[' && Peek() == ']' && PeekOffset(1) == '@' && IsAlpha(PeekOffset(2))) PC = 3; for (int32 I = 0; I < PC; ++I) Advance(); while (IsAlphaNumeric(Peek())) Advance(); FString T = SubString(Source, Start, Current), Id = SubString(T, PC, T.Len()); if (VexKit_Static::VarTypeMap.Contains(Id)) Reporter->LogError(Line, Current - CurrColStart, "cannot use builtin type as attribute identifier."); else if (VexKit_Static::KeywordsMap.Contains(Id)) Reporter->LogError(Line, Current - CurrColStart, "cannot use builtin keyword as attribute identifier."); else AddToken2(EVexKit_TokenType::IDENTIFIER, T); }
void UVexKitScriptSubsystem::FScanner::Identifier() { while (IsAlphaNumeric(Peek())) Advance(); FString T = SubString(Source, Start, Current); if (VexKit_Static::VarTypeMap.Contains(T)) AddToken2(EVexKit_TokenType::TYPE, T); else AddToken2(VexKit_Static::KeywordsMap.Contains(T) ? VexKit_Static::KeywordsMap[T] : EVexKit_TokenType::IDENTIFIER, T); }
void UVexKitScriptSubsystem::FScanner::ScanToken() {
	TCHAR C = Advance();
	switch (C) {
	case '~': AddToken1(Match('=') ? EVexKit_TokenType::TILDE_EQUAL : EVexKit_TokenType::TILDE); break;
	case '?': AddToken1(EVexKit_TokenType::QUEST); break;
	case '(': AddToken1(EVexKit_TokenType::LEFT_PAREN); break;
	case ')': AddToken1(EVexKit_TokenType::RIGHT_PAREN); break;
	case '{': AddToken1(EVexKit_TokenType::LEFT_BRACE); break;
	case '}': AddToken1(EVexKit_TokenType::RIGHT_BRACE); break;
	case '[': AddToken1(EVexKit_TokenType::LEFT_BRACKETS); break;
	case ']': AddToken1(EVexKit_TokenType::RIGHT_BRACKETS); break;
	case ',': AddToken1(EVexKit_TokenType::COMMA); break;
	case '.': AddToken1(EVexKit_TokenType::DOT); break;
	case '-': AddToken1(Match('-') ? EVexKit_TokenType::MINUS_MINUS : Match('=') ? EVexKit_TokenType::MINUS_EQUAL : EVexKit_TokenType::MINUS); break;
	case '%': AddToken1(Match('=') ? EVexKit_TokenType::MOD_EQUAL : EVexKit_TokenType::MOD); break;
	case '+': AddToken1(Match('+') ? EVexKit_TokenType::PLUS_PLUS : Match('=') ? EVexKit_TokenType::PLUS_EQUAL : EVexKit_TokenType::PLUS); break;
	case ';': AddToken1(EVexKit_TokenType::SEMICOLON); break;
	case '*': AddToken1(Match('=') ? EVexKit_TokenType::STAR_EQUAL : EVexKit_TokenType::STAR); break;
	case ':': AddToken1(EVexKit_TokenType::COLON); break;
	case '!': AddToken1(Match('=') ? EVexKit_TokenType::BANG_EQUAL : EVexKit_TokenType::BANG); break;
	case '=': AddToken1(Match('=') ? EVexKit_TokenType::EQUAL_EQUAL : EVexKit_TokenType::EQUAL); break;
	case '<': AddToken1(Match('=') ? EVexKit_TokenType::LESS_EQUAL : EVexKit_TokenType::LESS); break;
	case '>': AddToken1(Match('=') ? EVexKit_TokenType::GREATER_EQUAL : EVexKit_TokenType::GREATER); break;
	case '|': AddToken1(Match('|') ? EVexKit_TokenType::LOGIC_OR : Match('=') ? EVexKit_TokenType::BITWISE_OR_EQUAL : EVexKit_TokenType::BITWISE_OR); break;
	case '&': AddToken1(Match('&') ? EVexKit_TokenType::LOGIC_AND : Match('=') ? EVexKit_TokenType::BITWISE_AND_EQUAL : EVexKit_TokenType::BITWISE_AND); break;
	case '^': AddToken1(Match('=') ? EVexKit_TokenType::BITWISE_XOR_EQUAL : EVexKit_TokenType::BITWISE_XOR); break;
	case '/': if (Match('/')) { while (!IsAtEnd() && Peek() != '\r' && Peek() != '\n') Advance(); if (bCommentToken) AddToken2(EVexKit_TokenType::COMMENT, SubString(Source, Start, Current)); }
		else if (Match('*')) { bool bC = false; while (!IsAtEnd()) { if (Peek() == '*' && PeekNext() == '/') { bC = true; break; } Advance(); } if (!bC && bErrorToken) AddToken2(EVexKit_TokenType::ERROR, SubString(Source, Start, Current)); if (!bC) Reporter->LogError(Line, Current - CurrColStart, "need */ at the end of comment."); else if (bCommentToken) AddToken2(EVexKit_TokenType::COMMENT, SubString(Source, Start, Current)); if (bC) { Advance(); Advance(); } }
		else if (Match('=')) AddToken1(EVexKit_TokenType::SLASH_EQUAL); else AddToken1(EVexKit_TokenType::SLASH); break;
	case '\r': if (Match('\n')) { Line++; CurrColStart = Current; } break;
	case '\t': case ' ': if (bWhitespaceToken) AddToken1(EVexKit_TokenType::WHITESPACE); break;
	case '\n': Line++; CurrColStart = Current; break;
	case '"': String(); break;
	default: if (IsAttributeIdentifier(C)) AttributeIdentifier(); else if (IsDigit(C)) Number(); else if (IsAlpha(C)) Identifier(); else { if (bErrorToken) AddToken2(EVexKit_TokenType::ERROR, SubString(Source, Start, Current)); Reporter->LogError(Line, Current - CurrColStart, TEXT("unexpected character.")); } break;
	}
}
void UVexKitScriptSubsystem::FScanner::Scan() { while (!IsAtEnd()) { Start = Current; ScanToken(); } Tokens.Add({EVexKit_TokenType::END_OF_FILE, TEXT(""), Line, Current - CurrColStart}); }
void UVexKitScriptSubsystem::FScanner::DebugTokens() { for (auto& T : Tokens) UE_LOG(LogTemp, Log, TEXT("%s"), *T.ToString()); }

// Group Pattern Parser
void UVexKitScriptSubsystem::FGroupPatternParser::Synchronize() { Advance(); while (!IsAtEnd()) { if (Previous().Type == EVexKit_TokenType::WHITESPACE) return; Advance(); } }
void UVexKitScriptSubsystem::FGroupPatternParser::Parse() { while (!IsAtEnd()) { FVexKit_GroupPatternData P; if (ParsePattern(P)) Patterns.Add(P); else Synchronize(); } }
bool UVexKitScriptSubsystem::FGroupPatternParser::ParsePattern(FVexKit_GroupPatternData& O) {
	while (Match(EVexKit_TokenType::WHITESPACE)) {}
	O.Type = EVexKit_GroupPatternType::GenericPattern;
	if (Match(EVexKit_TokenType::BANG)) O.PrefixFlag = EVexKit_GroupPatternPrefixFlag::Not;
	else if (Match(EVexKit_TokenType::BITWISE_XOR)) O.PrefixFlag = EVexKit_GroupPatternPrefixFlag::Exclude;
	else O.PrefixFlag = EVexKit_GroupPatternPrefixFlag::Union;
	if (Match(EVexKit_TokenType::STAR)) { O.LHS_Name = TEXT("*"); return true; }
	if (Match(EVexKit_TokenType::QUEST)) { if (Match(EVexKit_TokenType::STAR)) { O.LHS_Name = TEXT("?*"); return true; } Reporter->ThrowError(Peek(), TEXT("Expected '*' after '?'")); return false; }
	if (CheckType(EVexKit_TokenType::IDENTIFIER) && Peek().Literal[0] == '@') { O.Type = EVexKit_GroupPatternType::AttribPattern; return ParseAttributeComparison(O); }
	if (CheckType(EVexKit_TokenType::NUMBER)) { O.LHS_Name = TEXT("elemnum"); O.ComponentIdx = 0; O.Type = EVexKit_GroupPatternType::NumericPattern; O.Op = EVexKit_TokenType::EQUAL_EQUAL; FVector4 R; if (ParseNumericRangeFromToken(R)) { O.RHS_NumericPatterns.Add(R); return true; } return false; }
	O.Type = EVexKit_GroupPatternType::GroupNamePattern; return ParseGroupName(O);
}
bool UVexKitScriptSubsystem::FGroupPatternParser::ParseNumericRangeFromToken(FVector4& O) { FToken ST; if (!Consume(EVexKit_TokenType::NUMBER, TEXT("Expected number"), ST)) return false; int64 S = FCString::Atoi64(*ST.Literal), E = S, St = 1, K = 1; if (Match(EVexKit_TokenType::MINUS)) { FToken ET; if (!Consume(EVexKit_TokenType::NUMBER, TEXT("Expected number after '-'"), ET)) return false; E = FCString::Atoi64(*ET.Literal); if (Match(EVexKit_TokenType::COLON)) { FToken StT; if (!Consume(EVexKit_TokenType::NUMBER, TEXT("Expected number after ':'"), StT)) return false; if (Match(EVexKit_TokenType::COMMA)) { K = FCString::Atoi64(*StT.Literal); FToken St2; if (!Consume(EVexKit_TokenType::NUMBER, TEXT("Expected number after ','"), St2)) return false; St = FCString::Atoi64(*St2.Literal); } else St = FCString::Atoi64(*StT.Literal); } } O = FVector4(S, E, St, K); return true; }
bool UVexKitScriptSubsystem::FGroupPatternParser::ParseAttributeComparison(FVexKit_GroupPatternData& O) { if (Match(EVexKit_TokenType::IDENTIFIER)) O.LHS_Name = Previous().Literal; if (!ParseComponentIndex(O.ComponentIdx)) return false; if (!ParseOperator(O.Op)) return false; return ParseValueList(O); }
bool UVexKitScriptSubsystem::FGroupPatternParser::ParseGroupName(FVexKit_GroupPatternData& O) {
	O.LHS_Name = TEXT(""); O.ComponentIdx = 0;
	auto GN = [&](const FToken& T) { FString N = T.Literal; while (Match(EVexKit_TokenType::STAR, EVexKit_TokenType::QUEST, EVexKit_TokenType::DOT)) { auto P = Previous(); if (P.Type == EVexKit_TokenType::STAR) N += TEXT("*"); if (P.Type == EVexKit_TokenType::QUEST) N += TEXT("?"); if (P.Type == EVexKit_TokenType::DOT) N += TEXT("."); } return N; };
	if (Match(EVexKit_TokenType::LEFT_BRACE)) { FToken PT; if (!Consume(EVexKit_TokenType::IDENTIFIER, TEXT("Expected group name"), PT)) return false; O.LHS_Name = GN(PT); if (Match(EVexKit_TokenType::BITWISE_XOR)) { FToken ET; if (!Consume(EVexKit_TokenType::IDENTIFIER, TEXT("Expected exclude pattern"), ET)) return false; O.RHS_Strings.Add(GN(ET)); } return Consume(EVexKit_TokenType::RIGHT_BRACE, TEXT("Expected '}'")); }
	FToken NT; if (Consume(EVexKit_TokenType::IDENTIFIER, TEXT("Expected group name"), NT)) { O.LHS_Name = GN(NT); return true; } return false;
}
bool UVexKitScriptSubsystem::FGroupPatternParser::ParseOperator(EVexKit_TokenType& O) { if (Match(EVexKit_TokenType::GREATER_EQUAL)) { O = EVexKit_TokenType::GREATER_EQUAL; return true; } if (Match(EVexKit_TokenType::LESS_EQUAL)) { O = EVexKit_TokenType::LESS_EQUAL; return true; } if (Match(EVexKit_TokenType::BANG_EQUAL)) { O = EVexKit_TokenType::BANG_EQUAL; return true; } if (Match(EVexKit_TokenType::GREATER)) { O = EVexKit_TokenType::GREATER; return true; } if (Match(EVexKit_TokenType::LESS)) { O = EVexKit_TokenType::LESS; return true; } if (Match(EVexKit_TokenType::EQUAL)) { O = EVexKit_TokenType::EQUAL; return true; } if (Match(EVexKit_TokenType::EQUAL_EQUAL)) { O = EVexKit_TokenType::EQUAL_EQUAL; return true; } Reporter->ThrowError(Peek(), TEXT("Expected comparison operator")); return false; }
bool UVexKitScriptSubsystem::FGroupPatternParser::ParseValueList(FVexKit_GroupPatternData& O) {
	auto PNP = [&](const FString& V) { TArray<FVector4> R; TArray<FString> P; V.ParseIntoArray(P, TEXT(" "), true); for (auto& Pt : P) { FVector4 NP; if (ParseNumericRangeFromStr(Pt, NP)) R.Add(NP); } return R; };
	if (CheckType(EVexKit_TokenType::NUMBER) || CheckType(EVexKit_TokenType::IDENTIFIER) || CheckType(EVexKit_TokenType::STRING)) {
		do { auto VT = Peek(); if (VT.Type == EVexKit_TokenType::NUMBER) { FVector4 NP; ParseNumericRangeFromToken(NP); O.RHS_NumericPatterns.Add(NP); } else if (VT.Type == EVexKit_TokenType::STRING) { FString V = Previous().Literal; O.RHS_NumericPatterns.Append(PNP(V)); O.RHS_Strings.Add(V); } else { O.RHS_Strings.Add(VT.Literal); Advance(); } } while (Match(EVexKit_TokenType::COMMA));
		if (O.Op != EVexKit_TokenType::EQUAL && O.Op != EVexKit_TokenType::EQUAL_EQUAL) { if (O.RHS_NumericPatterns.Num() > 1 || O.RHS_Strings.Num() > 1) { Reporter->ThrowError(Peek(), TEXT("Expected single attrib value")); return false; } } return true;
	} Reporter->ThrowError(Peek(), TEXT("Expected value or value list")); return false;
}
bool UVexKitScriptSubsystem::FGroupPatternParser::ParseComponentIndex(int64& O) { O = 0; if (Match(EVexKit_TokenType::LEFT_BRACKETS)) { FToken IT; if (!Consume(EVexKit_TokenType::NUMBER, TEXT("Expected component index"), IT)) return false; O = FCString::Atoi64(*IT.Literal); return Consume(EVexKit_TokenType::RIGHT_BRACKETS, TEXT("Expected ']'")); } if (Match(EVexKit_TokenType::DOT)) { FToken CT; if (!Consume(EVexKit_TokenType::IDENTIFIER, TEXT("Expected component name"), CT)) return false; FString C = CT.Literal.ToLower(); if (C == TEXT("x") || C == TEXT("r") || C == TEXT("u")) O = 0; else if (C == TEXT("y") || C == TEXT("g") || C == TEXT("v")) O = 1; else if (C == TEXT("z") || C == TEXT("b") || C == TEXT("w")) O = 2; else { Reporter->ThrowError(CT, TEXT("Invalid component name")); return false; } } return true; }
bool UVexKitScriptSubsystem::FGroupPatternParser::ParseNumericRangeFromStr(const FString& S, FVector4& O) { TArray<FString> A; S.ParseIntoArray(A, TEXT("-"), false); if (A.Num() == 2) { TArray<FString> E; A[1].ParseIntoArray(E, TEXT(","), false); A.Pop(); A.Append(E); } O = FVector4(0, 0, 1, 1); for (int32 I = 0; I < FMath::Min(4, A.Num()); I++) { if (!A[I].IsNumeric()) return false; O[I] = FCString::Atoi64(*A[I]); } return true; }

// Edge Group Pattern Parser
void UVexKitScriptSubsystem::FEdgeGroupPatternParser::Synchronize() { Advance(); while (!IsAtEnd()) { if (Previous().Type == EVexKit_TokenType::WHITESPACE) return; Advance(); } }
void UVexKitScriptSubsystem::FEdgeGroupPatternParser::Parse() { while (!IsAtEnd()) { FVexKit_EdgePatternData P; if (ParsePattern(P)) Patterns.Add(P); else Synchronize(); } }
bool UVexKitScriptSubsystem::FEdgeGroupPatternParser::ParsePattern(FVexKit_EdgePatternData& O) {
	while (Match(EVexKit_TokenType::WHITESPACE)) {}
	if (Match(EVexKit_TokenType::BANG)) O.PrefixFlag = EVexKit_GroupPatternPrefixFlag::Not; else if (Match(EVexKit_TokenType::BITWISE_XOR)) O.PrefixFlag = EVexKit_GroupPatternPrefixFlag::Exclude; else O.PrefixFlag = EVexKit_GroupPatternPrefixFlag::Union;
	if (CheckType(EVexKit_TokenType::IDENTIFIER) && Peek().Literal.Equals(TEXT("p"), ESearchCase::IgnoreCase)) { Advance(); FVector4 R1; if (!ParseNumericRangeFromToken(R1)) { Reporter->ThrowError(Peek(), TEXT("Expected number after 'p'")); return false; } O.NumericRanges.Add(R1); if (Match(EVexKit_TokenType::MINUS)) { FVector4 R2; if (!ParseNumericRangeFromToken(R2)) { Reporter->ThrowError(Peek(), TEXT("Expected second point number after '-'")); return false; } O.SecondNumericRanges.Add(R2); O.Type = EVexKit_EdgePatternType::PointPair; } else O.Type = EVexKit_EdgePatternType::PointEdges; return true; }
	if (CheckType(EVexKit_TokenType::NUMBER)) { FVector4 PR; if (!ParseNumericRangeFromToken(PR)) return false; O.NumericRanges.Add(PR); if (CheckType(EVexKit_TokenType::IDENTIFIER) && Peek().Literal.Equals(TEXT("e"), ESearchCase::IgnoreCase)) { Advance(); FVector4 ER; if (!ParseNumericRangeFromToken(ER)) { Reporter->ThrowError(Peek(), TEXT("Expected edge number after 'e'")); return false; } O.SecondNumericRanges.Add(ER); O.Type = EVexKit_EdgePatternType::PrimitiveEdgeIndex; } else O.Type = EVexKit_EdgePatternType::PrimitiveEdges; return true; }
	Reporter->ThrowError(Peek(), TEXT("Expected edge pattern (n, pn, nem, or pa-b)")); return false;
}
bool UVexKitScriptSubsystem::FEdgeGroupPatternParser::ParseNumericRangeFromToken(FVector4& O) { FToken ST; if (!Consume(EVexKit_TokenType::NUMBER, TEXT("Expected number"), ST)) return false; int64 S = FCString::Atoi64(*ST.Literal), E = S, St = 1, K = 1; if (Match(EVexKit_TokenType::MINUS) && CheckType(EVexKit_TokenType::NUMBER)) { FToken ET; if (!Consume(EVexKit_TokenType::NUMBER, TEXT("Expected number after '-'"), ET)) return false; E = FCString::Atoi64(*ET.Literal); if (Match(EVexKit_TokenType::COLON)) { FToken StT; if (!Consume(EVexKit_TokenType::NUMBER, TEXT("Expected number after ':'"), StT)) return false; if (Match(EVexKit_TokenType::COMMA)) { K = FCString::Atoi64(*StT.Literal); FToken St2; if (!Consume(EVexKit_TokenType::NUMBER, TEXT("Expected number after ','"), St2)) return false; St = FCString::Atoi64(*St2.Literal); } else St = FCString::Atoi64(*StT.Literal); } } else if (Match(EVexKit_TokenType::MINUS)) Current--; O = FVector4(S, E, St, K); return true; }

// Parser
template<typename... Args> bool UVexKitScriptSubsystem::FParser::MatchSeq(EVexKit_TokenType T, Args... A) { int32 F = Current; bool S = Match(T) && MatchSeq(A...); if (!S) Current = F; return S; }
void UVexKitScriptSubsystem::FParser::Synchronize() { Advance(); while (!IsAtEnd()) { if (Previous().Type == EVexKit_TokenType::SEMICOLON) return; auto T = FParserBase::Peek().Type; if (T == EVexKit_TokenType::FUNCTION || T == EVexKit_TokenType::FOR || T == EVexKit_TokenType::IF || T == EVexKit_TokenType::WHILE || T == EVexKit_TokenType::DO || T == EVexKit_TokenType::RETURN) return; Advance(); } }
void UVexKitScriptSubsystem::FParser::Parse() {
	BuiltinTrueExpr = MakeExpr(new FExprData_Primary(FToken(EVexKit_TokenType::BOOL_YES))); BuiltinFalseExpr = MakeExpr(new FExprData_Primary(FToken(EVexKit_TokenType::BOOL_NO))); BuiltinEmptyExpr = MakeExpr(new FExprData_Primary(FToken(EVexKit_TokenType::VOID))); BuiltinEmptyStmt = MakeStmt(new FStmtData_Empty());
	BuiltinZeroExpr = MakeExpr(new FExprData_Primary(FToken(EVexKit_TokenType::NUMBER, TEXT("0"), -1, -1))); BuiltinMinusOneExpr = MakeExpr(new FExprData_Primary(FToken(EVexKit_TokenType::NUMBER, TEXT("-1"), -1, -1))); BuiltinOneExpr = MakeExpr(new FExprData_Primary(FToken(EVexKit_TokenType::NUMBER, TEXT("1"), -1, -1)));
	while (!IsAtEnd()) { FStatementHandle S; if (DeclStmt(S)) Stmts.Add(S); else Synchronize(); }
}

bool UVexKitScriptSubsystem::FParser::Primary(FExpressionHandle& O) {
	FToken T;
	// C 风格类型转换 (type)expr - 只解析 Unary 表达式
	if (MatchSeq(EVexKit_TokenType::LEFT_PAREN, EVexKit_TokenType::TYPE, EVexKit_TokenType::RIGHT_PAREN)) { T = Peek(2); FExpressionHandle R; if (!Unary(R)) return false; O = MakeExpr(new FExprData_TypeCase(false, T, R)); return true; }
	// 函数风格类型转换 type(expr) - 解析整个 Expression
	if (MatchSeq(EVexKit_TokenType::TYPE, EVexKit_TokenType::LEFT_PAREN)) { T = Peek(2); FExpressionHandle R; if (CheckType(EVexKit_TokenType::RIGHT_PAREN)) R = BuiltinZeroExpr; else if (!Expression(R)) return false; if (!Consume(EVexKit_TokenType::RIGHT_PAREN, TEXT("expect ')' after type cast."))) return false; O = MakeExpr(new FExprData_TypeCase(false, T, R)); return true; }
	// C 风格数组类型转换 (type[])expr - 只解析 Unary 表达式
	if (MatchSeq(EVexKit_TokenType::LEFT_PAREN, EVexKit_TokenType::TYPE, EVexKit_TokenType::LEFT_BRACKETS, EVexKit_TokenType::RIGHT_BRACKETS, EVexKit_TokenType::RIGHT_PAREN)) { T = Peek(4); FExpressionHandle R; if (!Unary(R)) return false; O = MakeExpr(new FExprData_TypeCase(true, T, R)); return true; }
	// 函数风格数组类型转换 type[](expr) - 解析整个 Expression
	if (MatchSeq(EVexKit_TokenType::TYPE, EVexKit_TokenType::LEFT_BRACKETS, EVexKit_TokenType::RIGHT_BRACKETS, EVexKit_TokenType::LEFT_PAREN)) { T = Peek(4); FExpressionHandle R; if (CheckType(EVexKit_TokenType::RIGHT_PAREN)) R = BuiltinZeroExpr; else if (!Expression(R)) return false; if (!Consume(EVexKit_TokenType::RIGHT_PAREN, TEXT("expect ')' after type cast."))) return false; O = MakeExpr(new FExprData_TypeCase(false, T, R)); return true; }
	if (Match(EVexKit_TokenType::BOOL_NO, EVexKit_TokenType::BOOL_YES, EVexKit_TokenType::NUMBER, EVexKit_TokenType::STRING)) { O = MakeExpr(new FExprData_Primary(Previous())); return true; }
	if (Match(EVexKit_TokenType::IDENTIFIER)) { T = Previous(); if (Match(EVexKit_TokenType::LEFT_PAREN)) { TArray<FExpressionHandle> A; if (!CheckType(EVexKit_TokenType::RIGHT_PAREN)) { do { FExpressionHandle Arg; if (!VariableAssignment(Arg)) return false; A.Add(Arg); } while (Match(EVexKit_TokenType::COMMA)); } if (!Consume(EVexKit_TokenType::RIGHT_PAREN, TEXT("expect ')' after arguments."))) return false; O = MakeExpr(new FExprData_Call(T, A)); ResolveChannelFunction(O); return true; } O = MakeExpr(new FExprData_Primary(T)); return true; }
	if (Match(EVexKit_TokenType::LEFT_BRACE)) { T = Previous();
		auto IsConstPrimary = [](const FExpressionHandle& E) { if (E->GetExprType() != EVexKit_ExprType::PRIMARY) return false; auto* P = E->Get<FExprData_Primary>(); auto& TT = P->Token.Type; return TT == EVexKit_TokenType::NUMBER || TT == EVexKit_TokenType::STRING || TT == EVexKit_TokenType::VOID; };
		auto P1D = [&](int32& C, FExpressionHandle& E) -> bool { TArray<FExpressionHandle> Es; if (Match(EVexKit_TokenType::RIGHT_BRACE)) { Es.Add(BuiltinEmptyExpr); C = Es.Num(); E = MakeExpr(new FExprData_Literal1D(T, Es)); return true; } do { FExpressionHandle Elem; if (!TernaryConditional(Elem)) return false; Es.Add(Elem); } while (Match(EVexKit_TokenType::COMMA)); if (!Consume(EVexKit_TokenType::RIGHT_BRACE, TEXT("expect '}' in literal construction."))) return false; C = Es.Num(); bool bAllConst = true; for (auto& SE : Es) if (!IsConstPrimary(SE)) { bAllConst = false; break; } if (bAllConst) { E = MakeExpr(new FExprData_Literal1D(T, Es)); } else { if (C < 2 || C > 4) { Reporter->LogError(T, TEXT("vector literal with variables must have 2-4 elements.")); return false; } FToken SetToken(EVexKit_TokenType::IDENTIFIER, TEXT("set"), T.Line, T.Col); E = MakeExpr(new FExprData_Call(SetToken, Es)); } return true; };
		if (CheckType(EVexKit_TokenType::LEFT_BRACE)) { TArray<FExpressionHandle> Es; int32 FC = -1; do { if (!Consume(EVexKit_TokenType::LEFT_BRACE, TEXT("expect '{' in literal construction."))) return false; int32 C; FExpressionHandle E; if (!P1D(C, E)) return false; Es.Add(E); if (C > 4) Reporter->LogError(Previous(), TEXT("expect literal member dimension <= 4.")); if (FC < 0) FC = C; else if (FC != C) Reporter->LogError(Previous(), TEXT("expect literal member with same dimension.")); } while (Match(EVexKit_TokenType::COMMA)); if (!Consume(EVexKit_TokenType::RIGHT_BRACE, TEXT("expect '}' in literal construction."))) return false; O = MakeExpr(new FExprData_Literal2D(T, Es)); return true; }
		int32 C; if (!P1D(C, O)) return false; return true;
	}
	if (Match(EVexKit_TokenType::LEFT_PAREN)) { FExpressionHandle E; if (!Expression(E)) return false; if (!Consume(EVexKit_TokenType::RIGHT_PAREN, TEXT("expect ')' after expression."))) return false; O = E; return true; }
	Reporter->ThrowError(FParserBase::Peek(), TEXT("expect expression.")); return false;
}
bool UVexKitScriptSubsystem::FParser::Index(FExpressionHandle& O) { FExpressionHandle L; if (!Primary(L)) return false; if (Match(EVexKit_TokenType::DOT)) { FToken Id; if (!Consume(EVexKit_TokenType::IDENTIFIER, TEXT("expect member identifier after '.' operator."), Id)) return false; O = MakeExpr(new FExprData_DotIndex(L, Id)); return true; } TArray<FExpressionHandle> E = {L}; while (Match(EVexKit_TokenType::LEFT_BRACKETS)) { FToken T = Previous(); FExpressionHandle I0 = BuiltinZeroExpr, I1 = BuiltinMinusOneExpr, I2 = BuiltinOneExpr; bool bS = false; if (Match(EVexKit_TokenType::COLON)) { bS = true; if (!Match(EVexKit_TokenType::COLON) && !Expression(I1)) return false; if (!CheckType(EVexKit_TokenType::RIGHT_BRACKETS) && !Expression(I2)) return false; } else { if (!Expression(I0)) return false; if (Match(EVexKit_TokenType::COLON)) { bS = true; if (!Match(EVexKit_TokenType::COLON) && !Expression(I1)) return false; if (!CheckType(EVexKit_TokenType::RIGHT_BRACKETS) && !Expression(I2)) return false; } } if (!Consume(EVexKit_TokenType::RIGHT_BRACKETS, TEXT("expect ']' after bracket index"))) return false; E.Add(bS ? MakeExpr(new FExprData_SliceIndex(T, I0, I1, I2)) : I0); } if (E.Num() > 1) { O = MakeExpr(new FExprData_BracketIndex(Previous(), E)); return true; } O = L; return true; }
bool UVexKitScriptSubsystem::FParser::Unary(FExpressionHandle& O) { if (Match(EVexKit_TokenType::BANG, EVexKit_TokenType::TILDE, EVexKit_TokenType::PLUS, EVexKit_TokenType::MINUS, EVexKit_TokenType::PLUS_PLUS, EVexKit_TokenType::MINUS_MINUS)) { FToken T = Previous(); FExpressionHandle R; if (!Unary(R)) return false; O = MakeExpr(new FExprData_Unary(T, R)); return true; } FExpressionHandle L; if (!Index(L)) return false; if (Match(EVexKit_TokenType::PLUS_PLUS, EVexKit_TokenType::MINUS_MINUS)) { FToken T = Previous(); T.Type = T.Type == EVexKit_TokenType::PLUS_PLUS ? EVexKit_TokenType::PLUS_PLUS_RIGHT : EVexKit_TokenType::MINUS_MINUS_RIGHT; O = MakeExpr(new FExprData_Unary(T, L)); return true; } O = L; return true; }
#define PARSE_BINARY(Name, Next, ...) bool UVexKitScriptSubsystem::FParser::Name(FExpressionHandle& O) { FExpressionHandle L; if (!Next(L)) return false; while (Match(__VA_ARGS__)) { FToken T = Previous(); FExpressionHandle R; if (!Next(R)) return false; L = MakeExpr(new FExprData_Binary(T, L, R)); } O = L; return true; }
PARSE_BINARY(Factor, Unary, EVexKit_TokenType::MOD, EVexKit_TokenType::SLASH, EVexKit_TokenType::STAR)
PARSE_BINARY(Term, Factor, EVexKit_TokenType::MINUS, EVexKit_TokenType::PLUS)
PARSE_BINARY(Comparison, Term, EVexKit_TokenType::GREATER_EQUAL, EVexKit_TokenType::LESS_EQUAL, EVexKit_TokenType::GREATER, EVexKit_TokenType::LESS)
PARSE_BINARY(Equality, Comparison, EVexKit_TokenType::TILDE_EQUAL, EVexKit_TokenType::BANG_EQUAL, EVexKit_TokenType::EQUAL_EQUAL)
PARSE_BINARY(BitwiseAnd, Equality, EVexKit_TokenType::BITWISE_AND)
PARSE_BINARY(BitwiseXOr, BitwiseAnd, EVexKit_TokenType::BITWISE_XOR)
PARSE_BINARY(BitwiseOr, BitwiseXOr, EVexKit_TokenType::BITWISE_OR)
#undef PARSE_BINARY
bool UVexKitScriptSubsystem::FParser::LogicalAnd(FExpressionHandle& O) { FExpressionHandle L; if (!BitwiseOr(L)) return false; TArray<FExpressionHandle> E = {L}; FToken T; while (Match(EVexKit_TokenType::LOGIC_AND)) { T = Previous(); FExpressionHandle R; if (!BitwiseOr(R)) return false; E.Add(R); } if (E.Num() > 1) { O = MakeExpr(new FExprData_LogicalAnd(T, E)); return true; } O = L; return true; }
bool UVexKitScriptSubsystem::FParser::LogicalOr(FExpressionHandle& O) { FExpressionHandle L; if (!LogicalAnd(L)) return false; TArray<FExpressionHandle> E = {L}; FToken T; while (Match(EVexKit_TokenType::LOGIC_OR)) { T = Previous(); FExpressionHandle R; if (!LogicalAnd(R)) return false; E.Add(R); } if (E.Num() > 1) { O = MakeExpr(new FExprData_LogicalOr(T, E)); return true; } O = L; return true; }
bool UVexKitScriptSubsystem::FParser::TernaryConditional(FExpressionHandle& O) { FExpressionHandle L; if (!LogicalOr(L)) return false; if (Match(EVexKit_TokenType::QUEST)) { FToken Q = Previous(); FExpressionHandle M; if (!TernaryConditional(M)) return false; if (Match(EVexKit_TokenType::COLON)) { FExpressionHandle R; if (!TernaryConditional(R)) return false; O = MakeExpr(new FExprData_Ternary(Q, L, M, R)); return true; } Reporter->ThrowError(Q, TEXT("invalid ternary token, expected ':'.")); return false; } O = L; return true; }
bool UVexKitScriptSubsystem::FParser::VariableAssignment(FExpressionHandle& O) { FExpressionHandle L; if (!TernaryConditional(L)) return false; if (Match(EVexKit_TokenType::EQUAL, EVexKit_TokenType::PLUS_EQUAL, EVexKit_TokenType::MINUS_EQUAL, EVexKit_TokenType::STAR_EQUAL, EVexKit_TokenType::SLASH_EQUAL, EVexKit_TokenType::MOD_EQUAL, EVexKit_TokenType::BITWISE_AND_EQUAL, EVexKit_TokenType::BITWISE_OR_EQUAL, EVexKit_TokenType::BITWISE_XOR_EQUAL)) { FToken T = Previous(); FExpressionHandle R; if (!VariableAssignment(R)) return false; O = MakeExpr(new FExprData_Binary(T, L, R)); return true; } O = L; return true; }
bool UVexKitScriptSubsystem::FParser::ArgumentSeparator(FExpressionHandle& O) { FExpressionHandle L; if (!VariableAssignment(L)) return false; if (Match(EVexKit_TokenType::COMMA)) { FToken T = Previous(); FExpressionHandle R; if (!ArgumentSeparator(R)) return false; O = MakeExpr(new FExprData_ArgumentSeparator(T, L, R)); return true; } O = L; return true; }

// Statements
bool UVexKitScriptSubsystem::FParser::ContinueStmt(FStatementHandle& O) { if (!Consume(EVexKit_TokenType::SEMICOLON, TEXT("expect ';' after continue statement."))) return false; O = MakeStmt(new FStmtData_Continue()); return true; }
bool UVexKitScriptSubsystem::FParser::BreakStmt(FStatementHandle& O) { if (!Consume(EVexKit_TokenType::SEMICOLON, TEXT("expect ';' after break statement."))) return false; O = MakeStmt(new FStmtData_Break()); return true; }
bool UVexKitScriptSubsystem::FParser::ReturnStmt(FStatementHandle& O) { FExpressionHandle E = BuiltinEmptyExpr; if (!CheckType(EVexKit_TokenType::SEMICOLON) && !Expression(E)) return false; if (!Consume(EVexKit_TokenType::SEMICOLON, TEXT("expect ';' after return statement."))) return false; O = MakeStmt(new FStmtData_Return(E)); return true; }
bool UVexKitScriptSubsystem::FParser::ForStmt(FStatementHandle& O) { if (!Consume(EVexKit_TokenType::LEFT_PAREN, TEXT("expect '(' after 'for'."))) return false; FStatementHandle Init; if (Match(EVexKit_TokenType::SEMICOLON)) Init = BuiltinEmptyStmt; else if (CheckType(EVexKit_TokenType::TYPE)) { if (!VarDeclStmt(Init)) return false; } else { if (!ExprStmt(Init)) return false; } FExpressionHandle Cond; if (CheckType(EVexKit_TokenType::SEMICOLON)) Cond = BuiltinTrueExpr; else if (!Expression(Cond)) return false; if (!Consume(EVexKit_TokenType::SEMICOLON, TEXT("expect ';' after loop condition."))) return false; FExpressionHandle Inc; if (!CheckType(EVexKit_TokenType::RIGHT_PAREN)) { if (!Expression(Inc)) return false; } else Inc = BuiltinTrueExpr; if (!Consume(EVexKit_TokenType::RIGHT_PAREN, TEXT("expect ')' after for clauses."))) return false; FStatementHandle Body; if (!Statement(Body)) return false; O = MakeStmt(new FStmtData_For(Init, Body, Cond, Inc)); return true; }
bool UVexKitScriptSubsystem::FParser::DoWhileStmt(FStatementHandle& O) { FStatementHandle Body; if (!Statement(Body)) return false; if (!Consume(EVexKit_TokenType::WHILE, TEXT("expect 'while' after 'do'."))) return false; if (!Consume(EVexKit_TokenType::LEFT_PAREN, TEXT("expect '(' after 'while'."))) return false; FExpressionHandle Cond; if (!Expression(Cond)) return false; if (!Consume(EVexKit_TokenType::RIGHT_PAREN, TEXT("expect ')' after 'while'."))) return false; if (!Consume(EVexKit_TokenType::SEMICOLON, TEXT("expect ';' after 'while'."))) return false; O = MakeStmt(new FStmtData_DoWhile(Body, Cond)); return true; }
bool UVexKitScriptSubsystem::FParser::WhileStmt(FStatementHandle& O) { if (!Consume(EVexKit_TokenType::LEFT_PAREN, TEXT("expect '(' after 'while'."))) return false; FExpressionHandle Cond; if (!Expression(Cond)) return false; if (!Consume(EVexKit_TokenType::RIGHT_PAREN, TEXT("expect ')' after 'while'."))) return false; FStatementHandle Body; if (!Statement(Body)) return false; O = MakeStmt(new FStmtData_While(Body, Cond)); return true; }
bool UVexKitScriptSubsystem::FParser::IfStmt(FStatementHandle& O) { if (!Consume(EVexKit_TokenType::LEFT_PAREN, TEXT("expect '(' after 'if'."))) return false; FExpressionHandle Cond; if (!Expression(Cond)) return false; if (!Consume(EVexKit_TokenType::RIGHT_PAREN, TEXT("expect ')' after 'if'."))) return false; FStatementHandle T; if (!Statement(T)) return false; FStatementHandle F = BuiltinEmptyStmt; if (Match(EVexKit_TokenType::ELSE) && !Statement(F)) return false; O = MakeStmt(new FStmtData_If(T, F, Cond)); return true; }
bool UVexKitScriptSubsystem::FParser::BlockStmt(FStatementHandle& O) { TArray<FStatementHandle> B; while (!CheckType(EVexKit_TokenType::RIGHT_BRACE) && !IsAtEnd()) { FStatementHandle S; if (!DeclStmt(S)) return false; if (S != BuiltinEmptyStmt) B.Add(S); } if (!Consume(EVexKit_TokenType::RIGHT_BRACE, TEXT("expect '}' after block."))) return false; if (B.IsEmpty()) B.Add(BuiltinEmptyStmt); O = MakeStmt(new FStmtData_Block(B)); return true; }
bool UVexKitScriptSubsystem::FParser::FuncDeclStmt(FStatementHandle& O) { FStmtDeclItem Ret; if (!Consume(EVexKit_TokenType::TYPE, TEXT("expect function return type."), Ret.Type)) return false; Ret.bArray = Match(EVexKit_TokenType::LEFT_BRACKETS) && Consume(EVexKit_TokenType::RIGHT_BRACKETS, TEXT("expect ']' after '['")); FToken FId; if (!Consume(EVexKit_TokenType::IDENTIFIER, TEXT("expect function identifier."), FId)) return false; if (!Consume(EVexKit_TokenType::LEFT_PAREN, TEXT("expect '(' after function identifier."))) return false; TArray<FStmtDeclItem> Params; if (!CheckType(EVexKit_TokenType::RIGHT_PAREN)) { do { FStmtDeclItem P; if (!Consume(EVexKit_TokenType::TYPE, TEXT("expect parameter type."), P.Type)) return false; do { if (CheckType(EVexKit_TokenType::CONST)) Advance(); if (CheckType(EVexKit_TokenType::EXPORT)) Advance(); if (!Consume(EVexKit_TokenType::IDENTIFIER, TEXT("expect variable identifier."), P.Identifier)) return false; P.bArray = Match(EVexKit_TokenType::LEFT_BRACKETS) && Consume(EVexKit_TokenType::RIGHT_BRACKETS, TEXT("expect ']' after '['")); Params.Add(P); } while (Match(EVexKit_TokenType::COMMA)); } while (Match(EVexKit_TokenType::SEMICOLON)); } if (!Consume(EVexKit_TokenType::RIGHT_PAREN, TEXT("expect ')' after function identifier."))) return false; if (!Consume(EVexKit_TokenType::LEFT_BRACE, TEXT("expect '{' before func body."))) return false; FStatementHandle Body; if (!BlockStmt(Body)) return false; O = MakeStmt(new FStmtData_FuncDecl(Ret, FId, Params, Body)); return true; }
bool UVexKitScriptSubsystem::FParser::VarDeclStmt(FStatementHandle& O) { TArray<FStmtDeclItem> Vars; FToken VT; if (!Consume(EVexKit_TokenType::TYPE, TEXT("expect variable type."), VT)) return false; do { FToken VI; if (!Consume(EVexKit_TokenType::IDENTIFIER, TEXT("expect variable identifier."), VI)) return false; bool bA = Match(EVexKit_TokenType::LEFT_BRACKETS) && Consume(EVexKit_TokenType::RIGHT_BRACKETS, TEXT("expect ']' after '['")); Vars.Add({VT, bA, VI}); } while (Match(EVexKit_TokenType::COMMA)); FExpressionHandle AE = BuiltinEmptyExpr; if (Match(EVexKit_TokenType::EQUAL) && !Expression(AE)) return false; if (!Consume(EVexKit_TokenType::SEMICOLON, TEXT("expect ';' after var decl."))) return false; O = MakeStmt(new FStmtData_VarDecl(Vars, AE)); return true; }
bool UVexKitScriptSubsystem::FParser::DeclStmt(FStatementHandle& O) { if (Match(EVexKit_TokenType::FUNCTION)) return FuncDeclStmt(O); int32 F = Current; if (MatchSeq(EVexKit_TokenType::TYPE, EVexKit_TokenType::IDENTIFIER)) { if (Match(EVexKit_TokenType::LEFT_PAREN)) { Current = F; return FuncDeclStmt(O); } Current = F; return VarDeclStmt(O); } if (MatchSeq(EVexKit_TokenType::TYPE, EVexKit_TokenType::LEFT_BRACKETS, EVexKit_TokenType::RIGHT_BRACKETS, EVexKit_TokenType::IDENTIFIER, EVexKit_TokenType::LEFT_PAREN)) { Current = F; return FuncDeclStmt(O); } return Statement(O); }
bool UVexKitScriptSubsystem::FParser::ExprStmt(FStatementHandle& O) { FExpressionHandle E = BuiltinEmptyExpr; if (!CheckType(EVexKit_TokenType::SEMICOLON) && !Expression(E)) return false; if (!Consume(EVexKit_TokenType::SEMICOLON, TEXT("expect ';' after value."))) return false; O = MakeStmt(new FStmtData_Expr(E)); return true; }
bool UVexKitScriptSubsystem::FParser::ForeachStmt(FStatementHandle& O) { TArray<FToken> T; if (!Consume(EVexKit_TokenType::LEFT_PAREN, TEXT("expect '(' after foreach."))) return false; if (Match(EVexKit_TokenType::TYPE)) { FToken T0 = Previous(); FToken I0; if (!Consume(EVexKit_TokenType::IDENTIFIER, TEXT("expect index identifier after foreach."), I0)) return false; T.Add(T0); T.Add(I0); if (!Consume(EVexKit_TokenType::SEMICOLON, TEXT("expect ';' after foreach."))) return false; if (Match(EVexKit_TokenType::TYPE)) { FToken T1 = Previous(); FToken I1; if (!Consume(EVexKit_TokenType::IDENTIFIER, TEXT("expect value identifier after foreach."), I1)) return false; T.Add(T1); T.Add(I1); if (!Consume(EVexKit_TokenType::SEMICOLON, TEXT("expect ';' after foreach."))) return false; } FToken AI; if (!Consume(EVexKit_TokenType::IDENTIFIER, TEXT("expect array identifier after foreach."), AI)) return false; T.Add(AI); } else if (Match(EVexKit_TokenType::IDENTIFIER)) { T.Add(Previous()); if (Match(EVexKit_TokenType::COMMA)) { FToken I1; if (!Consume(EVexKit_TokenType::IDENTIFIER, TEXT("expect value identifier after foreach."), I1)) return false; T.Add(I1); } if (!Consume(EVexKit_TokenType::SEMICOLON, TEXT("expect ';' after foreach."))) return false; FToken AI; if (!Consume(EVexKit_TokenType::IDENTIFIER, TEXT("expect array identifier after foreach."), AI)) return false; T.Add(AI); } if (!Consume(EVexKit_TokenType::RIGHT_PAREN, TEXT("expect ')' after foreach."))) return false; FStatementHandle Body; if (!Statement(Body)) return false; O = MakeStmt(new FStmtData_Foreach(T, Body)); return true; }
bool UVexKitScriptSubsystem::FParser::Statement(FStatementHandle& O) { if (Match(EVexKit_TokenType::FOR)) return ForStmt(O); if (Match(EVexKit_TokenType::FOREACH)) return ForeachStmt(O); if (Match(EVexKit_TokenType::IF)) return IfStmt(O); if (Match(EVexKit_TokenType::RETURN)) return ReturnStmt(O); if (Match(EVexKit_TokenType::BREAK)) return BreakStmt(O); if (Match(EVexKit_TokenType::CONTINUE)) return ContinueStmt(O); if (Match(EVexKit_TokenType::DO)) return DoWhileStmt(O); if (Match(EVexKit_TokenType::WHILE)) return WhileStmt(O); if (Match(EVexKit_TokenType::LEFT_BRACE)) return BlockStmt(O); return ExprStmt(O); }
void UVexKitScriptSubsystem::FParser::ResolveChannelFunction(FExpressionHandle& E) {
	if (E->GetExprType() != EVexKit_ExprType::CALL) return;
	auto* D = E->Get<FExprData_Call>();
	if (!VexKit_Static::ChannelFunctionMap.Contains(D->Token.Literal)) return;
	if (D->Args.Num() < 1 || D->Args.Num() > 2) return;
	auto& A0 = D->Args[0];
	if (A0->GetExprType() != EVexKit_ExprType::PRIMARY) return;
	auto* P0 = A0->Get<FExprData_Primary>();
	if (P0->Token.Type != EVexKit_TokenType::STRING) return;
	EVexKit_VarType VT = VexKit_Static::ChannelFunctionMap[D->Token.Literal];
	FVexKit_TypeTerm TT(P0->Token.Literal, VT, false);
	for (auto& V : ChannelVariables.Variables) if (V.TypeTerm == TT) return;
	// 解析默认值（2参数版本）
	void* DefaultPtr = nullptr;
	double DefaultF = 0; int64 DefaultI = 0; FString DefaultS; FVector2D DefaultU; FVector DefaultV; FVector4 DefaultP;
	if (D->Args.Num() == 2) {
		auto& A1 = D->Args[1];
		if (A1->GetExprType() == EVexKit_ExprType::PRIMARY) {
			auto* P1 = A1->Get<FExprData_Primary>();
			if (P1->Token.Type == EVexKit_TokenType::NUMBER) {
				if (VT == EVexKit_VarType::INT) { DefaultI = FCString::Atoi64(*P1->Token.Literal); DefaultPtr = &DefaultI; }
				else if (VT == EVexKit_VarType::FLOAT) { DefaultF = FCString::Atod(*P1->Token.Literal); DefaultPtr = &DefaultF; }
			} else if (P1->Token.Type == EVexKit_TokenType::STRING && VT == EVexKit_VarType::STRING) { DefaultS = P1->Token.Literal; DefaultPtr = &DefaultS; }
		} else if (A1->GetExprType() == EVexKit_ExprType::CALL) {
			auto* C1 = A1->Get<FExprData_Call>();
			if (C1->Token.Literal == TEXT("set") && VT == EVexKit_VarType::VEC3 && C1->Args.Num() == 3) {
				for (int32 I = 0; I < 3; ++I) { if (C1->Args[I]->GetExprType() == EVexKit_ExprType::PRIMARY) { auto* PA = C1->Args[I]->Get<FExprData_Primary>(); if (PA->Token.Type == EVexKit_TokenType::NUMBER) DefaultV[I] = FCString::Atod(*PA->Token.Literal); } }
				DefaultPtr = &DefaultV;
			} else if (C1->Token.Literal == TEXT("set") && VT == EVexKit_VarType::VEC2 && C1->Args.Num() == 2) {
				for (int32 I = 0; I < 2; ++I) { if (C1->Args[I]->GetExprType() == EVexKit_ExprType::PRIMARY) { auto* PA = C1->Args[I]->Get<FExprData_Primary>(); if (PA->Token.Type == EVexKit_TokenType::NUMBER) DefaultU[I] = FCString::Atod(*PA->Token.Literal); } }
				DefaultPtr = &DefaultU;
			} else if (C1->Token.Literal == TEXT("set") && VT == EVexKit_VarType::VEC4 && C1->Args.Num() == 4) {
				for (int32 I = 0; I < 4; ++I) { if (C1->Args[I]->GetExprType() == EVexKit_ExprType::PRIMARY) { auto* PA = C1->Args[I]->Get<FExprData_Primary>(); if (PA->Token.Type == EVexKit_TokenType::NUMBER) DefaultP[I] = FCString::Atod(*PA->Token.Literal); } }
				DefaultPtr = &DefaultP;
			}
		}
	}
	ChannelVariables.Variables.Add(FVexKit_Variable(TT, DefaultPtr));
}

// Resolver
UVexKitScriptSubsystem::FResolver::FResolver(TArray<FToken> T, TArray<FStatementHandle> S, FReporter* R, FVexKit_Assembly* A) : Tokens(T), Stmts(S), Reporter(R), Assembly(A) { ConstInitialize(); }
void UVexKitScriptSubsystem::FResolver::ConstInitialize() {
	int64 Idx[] = {0, 1, 2, 3}; for (int32 I = 0; I < 4; I++) BuiltinIndexConstHandleMap.Add(I, Assembly->Consts.Emplace(FVexKit_TypeTerm(EVexKit_VarType::INT, false), &Idx[I]));
	for (uint8 I = 0; I <= (uint8)EVexKit_VarType::VOID; I++) { BuiltinSingleDefaultConstHandleMap.Add((EVexKit_VarType)I, Assembly->Consts.Emplace(FVexKit_TypeTerm((EVexKit_VarType)I, false), nullptr)); BuiltinArrayDefaultConstHandleMap.Add((EVexKit_VarType)I, Assembly->Consts.Emplace(FVexKit_TypeTerm((EVexKit_VarType)I, true), nullptr)); }
#define REG_CONST(N, V) static double C_##N = V; BuiltinNamedConstHandleMap.Add(TEXT(#N), Assembly->Consts.Emplace(FVexKit_TypeTerm(EVexKit_VarType::FLOAT, false), &C_##N));
#define REG_ALIAS(N, A) BuiltinNamedConstHandleMap.Add(TEXT(#N), BuiltinNamedConstHandleMap[TEXT(#A)]);
	REG_CONST(M_E, 2.7182818) REG_CONST(M_LN10, 2.3025850) REG_CONST(M_LN2, 0.6931471) REG_CONST(M_LOG10E, 0.4342944) REG_CONST(M_LOG2E, 1.4426950) REG_CONST(M_PI, 3.1415926) REG_CONST(M_TWO_PI, 6.2831852) REG_CONST(M_PI_2, 1.5707963) REG_CONST(M_PI_4, 0.7853981) REG_CONST(M_SQRT1_2, 0.7071067) REG_CONST(M_SQRT2, 1.4142135) REG_CONST(M_TOLERANCE, 0.0001) REG_CONST(M_2SQRT6_3, 1.6329931618554518) REG_CONST(M_SQRT3, 1.7320508075688772) REG_CONST(M_1_SQRT3, 0.5773502691896257) REG_CONST(M_SQRT_2_3, 0.816496580927726)
	REG_ALIAS(LN10, M_LN10) REG_ALIAS(LN2, M_LN2) REG_ALIAS(LOG10E, M_LOG10E) REG_ALIAS(LOG2E, M_LOG2E) REG_ALIAS(PI, M_PI) REG_ALIAS(PI_2, M_PI_2) REG_ALIAS(PI_4, M_PI_4) REG_ALIAS(SQRT1_2, M_SQRT1_2) REG_ALIAS(SQRT2, M_SQRT2) REG_ALIAS(TOLERANCE, M_TOLERANCE)
#undef REG_CONST
#undef REG_ALIAS
}
void UVexKitScriptSubsystem::FResolver::GlobalVariableSlotInitialize() { for (int32 I = 0; I < Assembly->GlobalVariables.Num(); I++) { FVexKit_TypeTerm O; DeclareGlobalVariable(Assembly->GlobalVariables[I], I, O); } }
void UVexKitScriptSubsystem::FResolver::Resolve() { ResolveToken(); BeginScope(true); GlobalScopeHandle = CurrentScopeHandle; FVexKit_FunctionTypeTerm MF(TEXT("Main"), {FVexKit_TypeTerm(EVexKit_VarType::VOID, false)}); DeclareFunction(MF); GlobalVariableSlotInitialize(); for (auto& S : Stmts) Reporter->bHasCompileError |= !ResolveStmt(S); EndDeclareFunction(); EndScope(); }
bool UVexKitScriptSubsystem::FResolver::ResolveToken() { TSet<FString> US; TArray<FVexKit_TypeTerm> AT; for (auto& T : Tokens) { if (T.Type == EVexKit_TokenType::IDENTIFIER && IsAttributeIdentifier(T.Literal)) { auto TT = GetAttributeIdentifierTypeTerm(T.Literal); if (!US.Contains(TT.Identifier)) { US.Add(TT.Identifier); AT.Add(TT); } } } for (auto& A : AT) Assembly->GlobalVariables.Emplace(A); return true; }
FVexKit_TypeTerm UVexKitScriptSubsystem::FResolver::GetAttributeIdentifierTypeTerm(FString& Id) const { FVexKit_TypeTerm TT; FString TD, AN; Id.Split(TEXT("@"), &TD, &AN); TCHAR TP = TD.Len() ? TD[0] : 'f'; TT.Type = VexKit_Static::PrefixVarTypeMap[TP]; TT.Identifier = TEXT("@") + AN; TT.bArray = TD.Contains(TEXT("[]")); for (auto& B : VexKit_Static::GetBuiltinGlobalVariableNameArray()) if (B.Identifier == TT.Identifier) { TT = B; break; } return TT; }
void UVexKitScriptSubsystem::FResolver::BeginScope(bool bF) { FScopeHandle P = CurrentScopeHandle; int32 B = bF ? 0 : Scopes[P].GetVariableSlot(); CurrentScopeHandle = Scopes.Add(FScope(P, bF ? DeadScopeHandle : P, B)); if (P >= 0) Scopes[P].ChildScopeHandles.Add(CurrentScopeHandle); }
void UVexKitScriptSubsystem::FResolver::EndScope() { auto& S = Scopes[CurrentScopeHandle]; if (CurrentFunction) for (int32 I = 0; I < S.LocalVariableSlot; I++) CurrentFunction->CodeScript.WritePop(); CurrentScopeHandle = S.ParentScopeHandle; }
UVexKitScriptSubsystem::FFunctionHandle UVexKitScriptSubsystem::FResolver::DeclareFunction(FStmtData_FuncDecl* D) { FVexKit_TypeTerm RT(VexKit_Static::VarTypeMap[D->Ret.Type.Literal], D->Ret.bArray); TArray<FVexKit_TypeTerm> Args = {RT}; for (auto& P : D->Params) Args.Add(FVexKit_TypeTerm(P.Identifier.Literal, VexKit_Static::VarTypeMap[P.Type.Literal], P.bArray)); FVexKit_FunctionTypeTerm FT(D->FuncIdentifier.Literal, Args); return DeclareFunction(FT); }
UVexKitScriptSubsystem::FFunctionHandle UVexKitScriptSubsystem::FResolver::DeclareFunction(FVexKit_FunctionTypeTerm& FT) {
	auto& FI = FT.FunctionIdentifier; bool bE = false; FScopeHandle CS = CurrentScopeHandle;
	do { auto& S = Scopes[CS]; if (S.FunctionMap.Contains(FI)) { for (auto It = S.FunctionMap.CreateKeyIterator(FI); It; ++It) { if (FT.IsTypeMatchTo(Assembly->ScriptFunctions[It.Value()].FunctionTypeTerm, EVexKit_TypeMatchFlags::EXACTLY_MATCH)) { bE = true; break; } } } CS = S.VariableScopeHandle; } while (CS != DeadScopeHandle);
	if (!bE) { auto& NL = GetNativeFunctionLibrary(); if (NL.NameToIndex.Contains(FI)) { for (auto& I : NL.NameToIndex[FI]) { if (FT.IsTypeMatchTo(NL.Functions[I].FunctionTypeTerm, EVexKit_TypeMatchFlags::EXACTLY_MATCH)) { bE = true; break; } } } }
	if (bE) Reporter->ThrowError(FToken(EVexKit_TokenType::FUNCTION), FString::Format(TEXT("redefine the function {0}"), {FI}));
	auto& TS = Scopes[CurrentScopeHandle]; FFunctionHandle FH = Assembly->ScriptFunctions.Add({FT, {}}); TS.FunctionMap.Add(FI, FH); FunctionStack.Push(FH); CurrentFunction = &Assembly->ScriptFunctions[FunctionStack.Last()]; return FH;
}
void UVexKitScriptSubsystem::FResolver::EndDeclareFunction() { FVexKit_TypeTerm O; DeclareBuiltinConst(GetDefaultConstValueHandle(CurrentFunction->FunctionTypeTerm.GetReturnTypeTerm()), O); UseReturn(); FunctionStack.Pop(); CurrentFunction = FunctionStack.Num() ? &Assembly->ScriptFunctions[FunctionStack.Last()] : nullptr; }
bool UVexKitScriptSubsystem::FResolver::DeclareBuiltinConst(FValueHandle H, FVexKit_TypeTerm& O) { if (!Assembly->Consts.IsValidIndex(H)) return false; CurrentFunction->CodeScript.WriteOpGetConst(H); O = Assembly->Consts[H].TypeTerm; return true; }
bool UVexKitScriptSubsystem::FResolver::DeclareGlobalVariable(FVexKit_TypeTerm TT, int32 I, FVexKit_TypeTerm& O) { ensure(CurrentScopeHandle == GlobalScopeHandle); auto& S = Scopes[CurrentScopeHandle]; if (S.VariableMap.Contains(TT.Identifier)) { Reporter->ThrowError(FToken(), FString::Format(TEXT("redefine the variable {0}"), {TT.Identifier})); return false; } int32 VS = S.GetVariableSlot(); S.LocalVariableSlot++; FValueHandle VH = Assembly->VariableSlots.Emplace(TT, VS); S.VariableMap.Add(TT.Identifier, VH); CurrentFunction->CodeScript.WriteOpDeclareGlobal(I); O = TT; return true; }
bool UVexKitScriptSubsystem::FResolver::DeclareVariable(FToken Id, FToken T, bool bA, FVexKit_TypeTerm& O, bool bFA) { FString I = Id.Literal; if (IsAttributeIdentifier(I)) return UseVariable(Id, O); if (IsNamedConstIdentifier(I)) { Reporter->ThrowError(T, FString::Format(TEXT("redefine the named const {0}"), {I})); } bool bE = false; FScopeHandle CS = CurrentScopeHandle; do { auto& S = Scopes[CS]; if (S.VariableMap.Contains(I)) { bE = true; break; } CS = S.VariableScopeHandle; } while (CS != DeadScopeHandle); if (bE) Reporter->ThrowError(T, FString::Format(TEXT("redefine the variable {0}"), {I})); FVexKit_TypeTerm TT(I, VexKit_Static::VarTypeMap[T.Literal], bA); auto& S = Scopes[CurrentScopeHandle]; int32 VS = S.GetVariableSlot(); S.LocalVariableSlot++; FValueHandle VH = Assembly->VariableSlots.Emplace(TT, VS); S.VariableMap.Add(I, VH); if (!bFA) CurrentFunction->CodeScript.WriteOpDeclareVar(VH); O = Assembly->VariableSlots[VH].TypeTerm; return true; }
bool UVexKitScriptSubsystem::FResolver::UseNamedConst(FToken Id, FVexKit_TypeTerm& O) { FValueHandle VH = BuiltinNamedConstHandleMap[Id.Literal]; CurrentFunction->CodeScript.WriteOpGetConst(VH); O = Assembly->Consts[VH].TypeTerm; return true; }
bool UVexKitScriptSubsystem::FResolver::UseVariable(FToken Id, FVexKit_TypeTerm& O) { FString I = Id.Literal; if (IsNamedConstIdentifier(I)) return UseNamedConst(Id, O); if (IsAttributeIdentifier(I)) { auto TT = GetAttributeIdentifierTypeTerm(I); I = TT.Identifier; } FScopeHandle CS = CurrentScopeHandle; FValueHandle VH = -1; do { auto& S = Scopes[CS]; if (S.VariableMap.Contains(I)) { VH = S.VariableMap[I]; break; } CS = S.VariableScopeHandle; } while (CS != DeadScopeHandle); if (VH == -1) { Reporter->ThrowError(Id, FString::Format(TEXT("cannot find the variable {0}"), {I})); return false; } CurrentFunction->CodeScript.WriteOpGetVar(Assembly->VariableSlots[VH].Slot); O = Assembly->VariableSlots[VH].TypeTerm; return true; }
void UVexKitScriptSubsystem::FResolver::UseBreak() { auto& J = JumpStack.Last(); J.BreakJumpAddresses.Add(CurrentFunction->CodeScript.BeginWriteOpJump()); }
void UVexKitScriptSubsystem::FResolver::UseContinue() { CurrentFunction->CodeScript.WriteOpLoop(JumpStack.Last().LoopStart); }
void UVexKitScriptSubsystem::FResolver::UseReturn() { CurrentFunction->CodeScript.WriteOpReturn(); }
void UVexKitScriptSubsystem::FResolver::ResolveBreak() { if (JumpStack.Num()) { for (auto A : JumpStack.Last().BreakJumpAddresses) PatchJump(A); JumpStack.Pop(); } else check(0); }
bool UVexKitScriptSubsystem::FResolver::UseOperator(FToken Op, TArray<FVexKit_TypeTerm> Args, FVexKit_FunctionTypeTerm& O) { Args.Insert(VexKit_Static::TypeTermBase::Void0, 0); return UseFunction(FToken(EVexKit_TokenType::IDENTIFIER, FString::Format(TEXT("OP_{0}"), {VCEnumToString(Op.Type)}), -1, -1), Args, {true, -1, true, false}, O); }
bool UVexKitScriptSubsystem::FResolver::UseCast(FVexKit_TypeTerm F, FVexKit_TypeTerm T, int32 O, FVexKit_FunctionTypeTerm& Out) { return UseFunction(FToken(EVexKit_TokenType::IDENTIFIER, TEXT("CONV"), -1, -1), {T, F}, {false, O, false, false}, Out); }
bool UVexKitScriptSubsystem::FResolver::UseSliceIndex(FVexKit_TypeTerm C, FVexKit_FunctionTypeTerm& O) { FVexKit_TypeTerm IT(EVexKit_VarType::INT, false); return UseFunction(FToken(EVexKit_TokenType::IDENTIFIER, TEXT("Slice"), -1, -1), {FVexKit_TypeTerm(), C, IT, IT, IT}, {true, -1, false, false}, O); }
bool UVexKitScriptSubsystem::FResolver::UseIndex(FVexKit_TypeTerm C, FVexKit_TypeTerm I, FVexKit_FunctionTypeTerm& O) { if (!I.IsInt()) return false; return UseFunction(FToken(EVexKit_TokenType::IDENTIFIER, TEXT("Index"), -1, -1), {FVexKit_TypeTerm(), C, I}, {true, -1, false, true}, O); }
bool UVexKitScriptSubsystem::FResolver::UseSwizzle(FVexKit_TypeTerm C, int32 N, FVexKit_FunctionTypeTerm& O) { FVexKit_TypeTerm IT(EVexKit_VarType::INT, false); TArray<FVexKit_TypeTerm> A = {FVexKit_TypeTerm(), C}; if (N < 1 || N > 4) return false; for (int32 I = 0; I < N; I++) A.Add(IT); return UseFunction(FToken(EVexKit_TokenType::IDENTIFIER, TEXT("Swizzle"), -1, -1), A, {true, -1, false, false}, O); }
void UVexKitScriptSubsystem::FResolver::UsePop() { CurrentFunction->CodeScript.WritePop(); }
UE_DISABLE_OPTIMIZATION

bool UVexKitScriptSubsystem::FResolver::UseFunction(FToken FId, TArray<FVexKit_TypeTerm> Args, FUseFunctionContext Ctx,
                                                    FVexKit_FunctionTypeTerm& Out)
{
	FString FI = FId.Literal;
	FVexKit_FunctionTypeTerm IFT(FI, Args);
	bool bN = false, bR = false;
	FFunctionHandle RFH = -1;
	TArray<FFunctionHandle> EM, UM, UMRE, CM, CMRE;
	auto Match = [&](auto& Funcs, auto GetFT)
	{
		EM.Reset();
		UM.Reset();
		UMRE.Reset();
		CM.Reset();
		CMRE.Reset();
		for (auto& F : Funcs)
		{
			auto& EFT = GetFT(F);
			if (IFT.IsTypeMatchTo(EFT, EVexKit_TypeMatchFlags::EXACTLY_MATCH, Ctx.bSkipRetTypeTerm, Ctx.bUseOp))
				EM.
					Add(F);
			if (Ctx.CastOffset >= 0) continue;
			if (IFT.IsTypeMatchTo(EFT, EVexKit_TypeMatchFlags::UPGRADE_MATCH, Ctx.bSkipRetTypeTerm, Ctx.bUseOp))
			{
				if (IFT.GetReturnTypeTerm().IsTypeMatchTo(EFT.GetReturnTypeTerm(),
				                                          EVexKit_TypeMatchFlags::EXACTLY_MATCH))
					UMRE.Add(F);
				UM.Add(F);
			}
			if (IFT.IsTypeMatchTo(EFT, EVexKit_TypeMatchFlags::CAST_MATCH, Ctx.bSkipRetTypeTerm, Ctx.bUseOp))
			{
				if (IFT.GetReturnTypeTerm().IsTypeMatchTo(EFT.GetReturnTypeTerm(),
				                                          EVexKit_TypeMatchFlags::EXACTLY_MATCH))
					CMRE.Add(F);
				CM.Add(F);
			}
		}
		if (EM.Num() == 1) return EM[0];
		if (UMRE.Num() == 1) return UMRE[0];
		if (UM.Num() == 1) return UM[0];
		if (CMRE.Num() == 1) return CMRE[0];
		if (CM.Num() == 1) return CM[0];
		return (FFunctionHandle)-1;
	};
	if (!Ctx.bUseOp && Ctx.CastOffset < 0 && !Ctx.bUseIndex)
	{
		FScopeHandle CS = CurrentScopeHandle;
		do
		{
			auto& S = Scopes[CS];
			if (S.FunctionMap.Contains(FI))
			{
				TArray<FFunctionHandle> FL;
				for (auto It = S.FunctionMap.CreateKeyIterator(FI); It; ++It) FL.Add(It.Value());
				RFH = Match(FL, [&](FFunctionHandle H) -> FVexKit_FunctionTypeTerm& {
					return Assembly->ScriptFunctions[H].FunctionTypeTerm;
				});
				if (RFH != -1) break;
			}
			CS = S.VariableScopeHandle;
		}
		while (CS != DeadScopeHandle);
	}
	// 根据 CVar 决定使用新旧函数注册表
	bool bUseNewRegistry = CVarVexKitUseNewFuncRegistry.GetValueOnAnyThread() > 0;
	auto& NL = GetNativeFunctionLibrary();
	auto& FR = FVexFuncRegistry::Get();
	if (RFH == -1 && bUseNewRegistry && FR.IsInitialized())
	{
		// 优先从新注册表查找
		auto& NTI = FR.GetNameToIndex();
		if (NTI.Contains(FI))
		{
			TArray<FFunctionHandle> FL;
			FL.Append(NTI[FI]);
			RFH = Match(FL, [&](FFunctionHandle H) -> FVexKit_FunctionTypeTerm& {
				return const_cast<FVexKit_FunctionTypeTerm&>(FR.GetAll()[H].FuncTerm);
			});
			if (RFH != -1) bR = true;
		}
	}
	if (RFH == -1)
	{
		bN = true;
		if (NL.NameToIndex.Contains(FI))
		{
			TArray<FFunctionHandle> FL;
			for (auto& I : NL.NameToIndex[FI]) FL.Add(I);
			RFH = Match(FL, [&](FFunctionHandle H) -> FVexKit_FunctionTypeTerm& {
				return NL.Functions[H].FunctionTypeTerm;
			});
		}
	}
	if (RFH == -1)
	{
		Reporter->ThrowError(FId, FString::Format(TEXT("cannot find the function match {0}"), {FI}));
		return false;
	}
	FVexKit_FunctionTypeTerm OFT;
	if (Ctx.CastOffset != -1)
	{
		if (bR)
		{
			CurrentFunction->CodeScript.WriteOpCastRegistry(RFH, Ctx.CastOffset);
			OFT = FR.GetAll()[RFH].FuncTerm;
		}
		else
		{
			CurrentFunction->CodeScript.WriteOpCast(RFH, Ctx.CastOffset);
			OFT = NL.Functions[RFH].FunctionTypeTerm;
		}
	}
	else
	{
		OFT = bR
			      ? FR.GetAll()[RFH].FuncTerm
			      : (bN ? NL.Functions[RFH].FunctionTypeTerm : Assembly->ScriptFunctions[RFH].FunctionTypeTerm);
		int32 AC = OFT.ArgTypeTerms.Num();
		for (int32 I = 1; I < AC; I++)
		{
			auto F = IFT.ArgTypeTerms[I], T = OFT.ArgTypeTerms[I];
			if (!F.IsTypeMatchTo(T, EVexKit_TypeMatchFlags::EXACTLY_MATCH))
			{
				FVexKit_FunctionTypeTerm CF;
				if (!UseCast(F, T, AC - I - 1, CF)) return false;
			}
		}
		if (bR) CurrentFunction->CodeScript.WriteOpCallRegistry(RFH);
		else if (bN) CurrentFunction->CodeScript.WriteOpCallNative(RFH);
		else CurrentFunction->CodeScript.WriteOpCallScript(RFH);
	}
	Out = OFT;
	DebugUsedFunctions.Add(Out);
	return true;
}
UE_ENABLE_OPTIMIZATION
bool UVexKitScriptSubsystem::FResolver::DeclareConst(FExpressionHandle E, FVexKit_TypeTerm& O) {
	if (E->GetExprType() == EVexKit_ExprType::PRIMARY) { auto* D = E->Get<FExprData_Primary>(); auto& TT = D->Token.Type; FValueHandle CH;
		if (TT == EVexKit_TokenType::BOOL_YES) { CurrentFunction->CodeScript.WriteOpGetConst(BuiltinIndexConstHandleMap[1]); O = Assembly->Consts[BuiltinIndexConstHandleMap[1]].TypeTerm; return true; }
		if (TT == EVexKit_TokenType::BOOL_NO) { CurrentFunction->CodeScript.WriteOpGetConst(BuiltinIndexConstHandleMap[0]); O = Assembly->Consts[BuiltinIndexConstHandleMap[0]].TypeTerm; return true; }
		if (TT == EVexKit_TokenType::NUMBER) { if (D->Token.Literal.Contains(TEXT("."))) { double V = FCString::Atod(*D->Token.Literal); CH = FloatConstHandle.Contains(V) ? FloatConstHandle[V] : (FloatConstHandle.Add(V, Assembly->Consts.Emplace(FVexKit_TypeTerm(EVexKit_VarType::FLOAT, false), &V)), FloatConstHandle[V]); } else { int64 V = FCString::Atoi64(*D->Token.Literal); CH = IntConstHandle.Contains(V) ? IntConstHandle[V] : (IntConstHandle.Add(V, Assembly->Consts.Emplace(FVexKit_TypeTerm(EVexKit_VarType::INT, false), &V)), IntConstHandle[V]); } CurrentFunction->CodeScript.WriteOpGetConst(CH); O = Assembly->Consts[CH].TypeTerm; return true; }
		if (TT == EVexKit_TokenType::STRING) { FString& V = D->Token.Literal; CH = StringConstHandle.Contains(V) ? StringConstHandle[V] : (StringConstHandle.Add(V, Assembly->Consts.Emplace(FVexKit_TypeTerm(EVexKit_VarType::STRING, false), &V)), StringConstHandle[V]); CurrentFunction->CodeScript.WriteOpGetConst(CH); O = Assembly->Consts[CH].TypeTerm; return true; }
		if (TT == EVexKit_TokenType::VOID) { CH = BuiltinSingleDefaultConstHandleMap[EVexKit_VarType::VOID]; CurrentFunction->CodeScript.WriteOpGetConst(CH); O = Assembly->Consts[CH].TypeTerm; return true; }
	}
	if (E->GetExprType() == EVexKit_ExprType::LITERAL_1D) { auto* D = E->Get<FExprData_Literal1D>(); TArray<FString> SA; TArray<int64> IA; TArray<double> FA; TArray<FVexKit_Void> VA; bool bF = false; for (auto& SE : D->Args) { auto* SP = SE->Get<FExprData_Primary>(); auto& ST = SP->Token.Type; if (ST == EVexKit_TokenType::NUMBER) { if (SP->Token.Literal.Contains(TEXT("."))) { bF = true; FA.Add(FCString::Atod(*SP->Token.Literal)); IA.Add(FA.Last()); } else { IA.Add(FCString::Atoi64(*SP->Token.Literal)); FA.Add(IA.Last()); } } else if (ST == EVexKit_TokenType::STRING) SA.Add(SP->Token.Literal); else if (ST == EVexKit_TokenType::VOID) VA.Add({}); } FValueHandle CH = -1; if (bF && FA.Num()) CH = Assembly->Consts.Emplace(FVexKit_TypeTerm(EVexKit_VarType::FLOAT, true), &FA); else if (IA.Num()) CH = Assembly->Consts.Emplace(FVexKit_TypeTerm(EVexKit_VarType::INT, true), &IA); else if (SA.Num()) CH = Assembly->Consts.Emplace(FVexKit_TypeTerm(EVexKit_VarType::STRING, true), &SA); else if (VA.Num()) CH = Assembly->Consts.Emplace(FVexKit_TypeTerm(EVexKit_VarType::VOID, true), &VA); else check(0); CurrentFunction->CodeScript.WriteOpGetConst(CH); O = Assembly->Consts[CH].TypeTerm; return true; }
	if (E->GetExprType() == EVexKit_ExprType::LITERAL_2D) { auto* D = E->Get<FExprData_Literal2D>(); TArray<FVector2D> V2A; TArray<FVector> V3A; TArray<FVector4> V4A; for (auto& SE : D->Args) { auto* SP = SE->Get<FExprData_Literal1D>(); TArray<double> FA; for (auto& IE : SP->Args) FA.Add(FCString::Atod(*IE->Get<FExprData_Primary>()->Token.Literal)); if (FA.Num() == 2) V2A.Add(FVector2D(FA[0], FA[1])); else if (FA.Num() == 3) V3A.Add(FVector(FA[0], FA[1], FA[2])); else if (FA.Num() == 4) V4A.Add(FVector4(FA[0], FA[1], FA[2], FA[3])); else check(0); } FValueHandle CH = -1; if (V2A.Num()) CH = Assembly->Consts.Emplace(FVexKit_TypeTerm(EVexKit_VarType::VEC2, true), &V2A); else if (V3A.Num()) CH = Assembly->Consts.Emplace(FVexKit_TypeTerm(EVexKit_VarType::VEC3, true), &V3A); else if (V4A.Num()) CH = Assembly->Consts.Emplace(FVexKit_TypeTerm(EVexKit_VarType::VEC4, true), &V4A); else check(0); CurrentFunction->CodeScript.WriteOpGetConst(CH); O = Assembly->Consts[CH].TypeTerm; return true; }
	check(0); return false;
}

// 从表达式中提取 Token（静态方法，无副作用）
UVexKitScriptSubsystem::FToken UVexKitScriptSubsystem::FResolver::ExtractToken(const FExpressionHandle& E) {
	switch (E->GetExprType()) {
	case EVexKit_ExprType::TYPE_CAST: return E->Get<FExprData_TypeCase>()->Token;
	case EVexKit_ExprType::PRIMARY: return E->Get<FExprData_Primary>()->Token;
	case EVexKit_ExprType::LITERAL_1D: return E->Get<FExprData_Literal1D>()->Token;
	case EVexKit_ExprType::LITERAL_2D: return E->Get<FExprData_Literal2D>()->Token;
	case EVexKit_ExprType::CALL: return E->Get<FExprData_Call>()->Token;
	case EVexKit_ExprType::BINARY: return E->Get<FExprData_Binary>()->Token;
	case EVexKit_ExprType::UNARY: return E->Get<FExprData_Unary>()->Token;
	case EVexKit_ExprType::TERNARY: return E->Get<FExprData_Ternary>()->Token;
	case EVexKit_ExprType::DOT_INDEX: return E->Get<FExprData_DotIndex>()->Token;
	case EVexKit_ExprType::BRACKET_INDEX: return E->Get<FExprData_BracketIndex>()->Token;
	case EVexKit_ExprType::SLICE_INDEX: return E->Get<FExprData_SliceIndex>()->Token;
	case EVexKit_ExprType::LOGICAL_AND: return E->Get<FExprData_LogicalAnd>()->Token;
	case EVexKit_ExprType::LOGICAL_OR: return E->Get<FExprData_LogicalOr>()->Token;
	case EVexKit_ExprType::ARGUMENT_SEPARATOR: return E->Get<FExprData_ArgumentSeparator>()->Token;
	default: return FToken();
	}
}

bool UVexKitScriptSubsystem::FResolver::ResolveExpr(const FVexKit_TypeTerm& Exp, const FExpressionHandle& E, FVexKit_TypeTerm& O) {
	// 在生成字节码前记录调试信息
	EmitDebugLine(ExtractToken(E));

	static TArray<TCHAR> XYZW = {'x','y','z','w'}, RGBA = {'r','g','b','a'}, UV = {'u','v'};
	auto Swz = [&](int32 N, FVexKit_TypeTerm &LT, const FString &Id, const FString &Pat)
	{
		FRegexPattern P(Pat, ERegexPatternFlags::CaseInsensitive); FRegexMatcher M(P, Id);
		if (!M.FindNext()) return false;
		if (Id.Len() == 1) {
			int32 I = XYZW.IndexOfByKey(Id[0]);
			if (I == VexKit_INDEX_NONE_64) I = RGBA.IndexOfByKey(Id[0]);
			if (I == VexKit_INDEX_NONE_64) I = UV.IndexOfByKey(Id[0]);
			FVexKit_TypeTerm IT;
			if (!DeclareBuiltinConst(BuiltinIndexConstHandleMap[I], IT)) return false;
			FVexKit_FunctionTypeTerm FT;
			if (!UseIndex(LT, IT, FT)) return false;
			O = FT.GetReturnTypeTerm(); return true;
		} if (Id.Len() == N) {
			for (int32 I = 0; I < N; I++) {
				int32 Idx = XYZW.IndexOfByKey(Id[I]);
				if (Idx == VexKit_INDEX_NONE_64) Idx = RGBA.IndexOfByKey(Id[I]);
				if (Idx == VexKit_INDEX_NONE_64) Idx = UV.IndexOfByKey(Id[I]);
				FVexKit_TypeTerm IT;
				if (!DeclareBuiltinConst(BuiltinIndexConstHandleMap[Idx], IT)) return false;
			}
			FVexKit_FunctionTypeTerm FT;
			if (!UseSwizzle(LT, N, FT)) return false;
			O = FT.GetReturnTypeTerm();
			return true;
		}
		return false;
	};
	switch (E->GetExprType()) {
	case EVexKit_ExprType::TYPE_CAST: { auto* D = E->Get<FExprData_TypeCase>(); FVexKit_TypeTerm LT(VexKit_Static::VarTypeMap[D->Token.Literal], D->bArray), RT; if (!ResolveExpr(LT, D->RightExpr, RT)) return false; if (!RT.IsTypeMatchTo(LT, EVexKit_TypeMatchFlags::EXACTLY_MATCH)) { FVexKit_FunctionTypeTerm FT; if (!UseCast(RT, LT, 0, FT)) return false; O = FT.GetReturnTypeTerm(); return true; } O = LT; return true; }
	case EVexKit_ExprType::LITERAL_2D: { auto* D = E->Get<FExprData_Literal2D>(); FVexKit_TypeTerm IT; if (!ResolveExpr(VexKit_Static::TypeTermBase::Float0, D->Args[0], IT)) return false; if (IT.Type != EVexKit_VarType::FLOAT) { Reporter->ThrowError(D->Token, TEXT("expect number in literal 2d construction.")); return false; } auto* L = D->Args[0]->Get<FExprData_Literal1D>(); if (L->Args.Num() < 2 || L->Args.Num() > 4) { Reporter->ThrowError(L->Token, TEXT("expect vector2,vector or vector4.")); return false; } return DeclareConst(E, O); }
	case EVexKit_ExprType::LITERAL_1D: return DeclareConst(E, O);
	case EVexKit_ExprType::DOT_INDEX:
	{
		auto *D = E->Get<FExprData_DotIndex>();
		FVexKit_TypeTerm LT;
		if (!ResolveExpr(VexKit_Static::TypeTermBase::Void0, D->Left, LT))
			return false;
		if (D->Token.Type != EVexKit_TokenType::IDENTIFIER)
			Reporter->ThrowError(D->Token, TEXT("expect identifier after dot operator."));
		FString Id = D->Token.Literal;
		if (LT.Type == EVexKit_VarType::FLOAT && Swz(1, LT, Id, TEXT(R"(^(x|r)$)")))
			return true;
		if (LT.Type == EVexKit_VarType::VEC2 && Swz(2, LT, Id, TEXT(R"(^((x|y|u|v){1}|(x|y|u|v){2})$)")))
			return true;
		if (LT.Type == EVexKit_VarType::VEC3 && Swz(3, LT, Id, TEXT(R"(^((x|y|z|r|g|b){1}|(x|y|z|r|g|b){3})$)")))
			return true;
		if (LT.Type == EVexKit_VarType::VEC4 && Swz(4, LT, Id, TEXT(R"(^((x|y|z|w|r|g|b|a){1}|(x|y|z|w|r|g|b|a){4})$)")))
			return true;
		check(0);
	}
	case EVexKit_ExprType::SLICE_INDEX: check(0); return false;
	case EVexKit_ExprType::BRACKET_INDEX: { auto* D = E->Get<FExprData_BracketIndex>(); FVexKit_TypeTerm TT; if (!ResolveExpr(VexKit_Static::TypeTermBase::Void0, D->Exprs[0], TT)) return false; if (!TT.IsIndexable()) { Reporter->ThrowError(D->Token, TEXT("expect indexable type.")); return false; } for (int32 I = 1; I < D->Exprs.Num(); I++) { auto& IE = D->Exprs[I]; if (IE->GetExprType() == EVexKit_ExprType::SLICE_INDEX) { auto* SI = IE->Get<FExprData_SliceIndex>(); if (!TT.IsSliceIndexable()) { Reporter->ThrowError(SI->Token, TEXT("expect slice indexable type.")); return false; } FVexKit_TypeTerm T0, T1, T2; if (!ResolveExpr(VexKit_Static::TypeTermBase::Int0, SI->Left, T0) || !ResolveExpr(VexKit_Static::TypeTermBase::Int0, SI->Mid, T1) || !ResolveExpr(VexKit_Static::TypeTermBase::Int0, SI->Right, T2)) return false; if (T0.Type != EVexKit_VarType::INT || T1.Type != EVexKit_VarType::INT || T2.Type != EVexKit_VarType::INT) { Reporter->ThrowError(SI->Token, TEXT("expect int of slice index.")); return false; } FVexKit_FunctionTypeTerm FT; if (!UseSliceIndex(TT, FT)) return false; TT = FT.GetReturnTypeTerm(); } else { FVexKit_TypeTerm IT; if (!ResolveExpr(VexKit_Static::TypeTermBase::Void0, IE, IT)) return false; if (IT.Type == EVexKit_VarType::INT) { if (!TT.IsIntIndexable()) Reporter->ThrowError(D->Token, TEXT("expect int indexable type.")); FVexKit_FunctionTypeTerm FT; if (!UseIndex(TT, IT, FT)) return false; TT = FT.GetReturnTypeTerm(); } else if (IT.Type == EVexKit_VarType::STRING) { if (!TT.IsStringIndexable()) Reporter->ThrowError(D->Token, TEXT("expect string indexable type.")); FVexKit_FunctionTypeTerm FT; if (!UseIndex(TT, IT, FT)) return false; TT = FT.GetReturnTypeTerm(); } } } O = TT; return true; }
	case EVexKit_ExprType::CALL: {
		auto* D = E->Get<FExprData_Call>();
		// printf 特殊处理
		if (D->Token.Literal == TEXT("printf") && D->Args.Num() >= 1) {
			// 第一个参数必须是字符串常量
			if (D->Args[0]->GetExprType() == EVexKit_ExprType::PRIMARY) {
				auto* P = D->Args[0]->Get<FExprData_Primary>();
				if (P->Token.Type == EVexKit_TokenType::STRING) {
					// 解析格式串
					TArray<EVexKit_VarType> Types = TVexPrint::ParseFormatString(P->Token.Literal);
					// 检查参数数量
					if (Types.Num() != D->Args.Num() - 1) {
						Reporter->ThrowError(D->Token, FString::Printf(TEXT("printf: format expects %d args, got %d"), Types.Num(), D->Args.Num() - 1));
						return false;
					}
					// 先解析格式串常量
					FVexKit_TypeTerm FmtType;
					if (!DeclareConst(D->Args[0], FmtType)) return false;
					// 按类型解析后续参数
					for (int32 I = 0; I < Types.Num(); I++) {
						FVexKit_TypeTerm ExpType(Types[I], false);
						FVexKit_TypeTerm ArgType;
						if (!ResolveExpr(ExpType, D->Args[I + 1], ArgType)) return false;
						// 如果类型不匹配，插入转换
						if (!ArgType.IsTypeMatchTo(ExpType, EVexKit_TypeMatchFlags::EXACTLY_MATCH)) {
							FVexKit_FunctionTypeTerm FT;
							if (!UseCast(ArgType, ExpType, Types.Num() - I - 1, FT)) return false;
						}
					}
					// 生成 OP_PRINTF 指令
					CurrentFunction->CodeScript.WriteOpPrintf(Types);
					O = VexKit_Static::TypeTermBase::Void0;
					return true;
				}
			}
		}
		// 普通函数调用
		bool bS = VexKit_Static::TypeTermBase::Void0 == static_cast<const FVexKit_TypeTermBase&>(Exp);
		TArray<FVexKit_TypeTerm> Args = {Exp};
		for (auto& A : D->Args) { FVexKit_TypeTerm AT; if (!ResolveExpr(VexKit_Static::TypeTermBase::Void0, A, AT)) return false; Args.Add(AT); }
		FVexKit_FunctionTypeTerm RF;
		if (!UseFunction(D->Token, Args, {bS, -1, false}, RF)) return false;
		if (!bS) { auto F = RF.GetReturnTypeTerm(), T = Exp; if (!F.IsTypeMatchTo(T, EVexKit_TypeMatchFlags::EXACTLY_MATCH)) { FVexKit_FunctionTypeTerm FT; if (!UseCast(F, T, 0, FT)) return false; } O = T; return true; }
		O = RF.GetReturnTypeTerm();
		return true;
	}
	case EVexKit_ExprType::PRIMARY: { auto* D = E->Get<FExprData_Primary>(); if (D->Token.Type == EVexKit_TokenType::IDENTIFIER) return UseVariable(D->Token, O); return DeclareConst(E, O); }
	case EVexKit_ExprType::UNARY: { auto* D = E->Get<FExprData_Unary>(); FVexKit_TypeTerm TT; if (!ResolveExpr(Exp, D->Expr, TT)) return false; FVexKit_FunctionTypeTerm FT; if (!UseOperator(D->Token, {TT}, FT)) return false; O = FT.GetReturnTypeTerm(); return true; }
	case EVexKit_ExprType::BINARY: { auto* D = E->Get<FExprData_Binary>(); FVexKit_TypeTerm LT, RT; if (!ResolveExpr(VexKit_Static::TypeTermBase::Void0, D->Left, LT) || !ResolveExpr(VexKit_Static::TypeTermBase::Void0, D->Right, RT)) return false; FVexKit_FunctionTypeTerm FT; if (!UseOperator(D->Token, {LT, RT}, FT)) return false; O = FT.GetReturnTypeTerm(); return true; }
	case EVexKit_ExprType::LOGICAL_AND: { auto* D = E->Get<FExprData_LogicalAnd>(); TArray<int32> JA; for (int32 I = 0; I < D->Exprs.Num() - 1; I++) { FVexKit_TypeTerm LT; if (!ResolveExpr(VexKit_Static::TypeTermBase::Int0, D->Exprs[I], LT)) return false; if (!LT.IsInt()) { FVexKit_FunctionTypeTerm FT; if (!UseCast(LT, VexKit_Static::TypeTermBase::Int0, 0, FT)) return false; } JA.Add(UseJumpIfFalse()); UsePop(); } FVexKit_TypeTerm RT; if (!ResolveExpr(VexKit_Static::TypeTermBase::Int0, D->Exprs.Last(), RT)) return false; if (!RT.IsInt()) { FVexKit_FunctionTypeTerm FT; if (!UseCast(RT, VexKit_Static::TypeTermBase::Int0, 0, FT)) return false; } for (auto A : JA) PatchJump(A); O = VexKit_Static::TypeTermBase::Int0; return true; }
	case EVexKit_ExprType::LOGICAL_OR: { auto* D = E->Get<FExprData_LogicalOr>(); TArray<int32> JA; for (int32 I = 0; I < D->Exprs.Num() - 1; I++) { FVexKit_TypeTerm LT; if (!ResolveExpr(VexKit_Static::TypeTermBase::Int0, D->Exprs[I], LT)) return false; if (!LT.IsInt()) { FVexKit_FunctionTypeTerm FT; if (!UseCast(LT, VexKit_Static::TypeTermBase::Int0, 0, FT)) return false; } int32 FJ = UseJumpIfFalse(); JA.Add(UseJump()); PatchJump(FJ); UsePop(); } FVexKit_TypeTerm RT; if (!ResolveExpr(VexKit_Static::TypeTermBase::Int0, D->Exprs.Last(), RT)) return false; if (!RT.IsInt()) { FVexKit_FunctionTypeTerm FT; if (!UseCast(RT, VexKit_Static::TypeTermBase::Int0, 0, FT)) return false; } for (auto A : JA) PatchJump(A); O = VexKit_Static::TypeTermBase::Int0; return true; }
	case EVexKit_ExprType::TERNARY: { auto* D = E->Get<FExprData_Ternary>(); FVexKit_TypeTerm LT; if (!ResolveExpr(VexKit_Static::TypeTermBase::Int0, D->Left, LT)) return false; if (!LT.IsInt()) { FVexKit_FunctionTypeTerm FT; if (!UseCast(LT, FVexKit_TypeTerm(EVexKit_VarType::INT, false), 0, FT)) return false; } int32 FJ = UseJumpIfFalse(); UsePop(); FVexKit_TypeTerm MT; if (!ResolveExpr(VexKit_Static::TypeTermBase::Void0, D->Mid, MT)) return false; int32 EJ = UseJump(); PatchJump(FJ); UsePop(); FVexKit_TypeTerm RT; if (!ResolveExpr(VexKit_Static::TypeTermBase::Void0, D->Right, RT)) return false; PatchJump(EJ); if (MT.IsTypeMatchTo(RT, EVexKit_TypeMatchFlags::EXACTLY_MATCH)) { O = RT; return true; } if (MT.IsTypeMatchTo(RT, EVexKit_TypeMatchFlags::UPGRADE_MATCH)) { FVexKit_FunctionTypeTerm FT; if (!UseCast(MT, RT, 1, FT)) return false; O = RT; return true; } if (RT.IsTypeMatchTo(MT, EVexKit_TypeMatchFlags::UPGRADE_MATCH)) { FVexKit_FunctionTypeTerm FT; if (!UseCast(RT, MT, 0, FT)) return false; O = MT; return true; } } break;
	case EVexKit_ExprType::ARGUMENT_SEPARATOR: { auto* D = E->Get<FExprData_ArgumentSeparator>(); FVexKit_TypeTerm LT; if (!ResolveExpr(VexKit_Static::TypeTermBase::Void0, D->Left, LT)) return false; UsePop(); FVexKit_TypeTerm RT; if (!ResolveExpr(VexKit_Static::TypeTermBase::Void0, D->Right, RT)) return false; O = RT; return true; }
	default: break; } return false;
}

bool UVexKitScriptSubsystem::FResolver::ResolveStmt(const FStatementHandle& S) {
	// 在处理语句前，尝试记录调试信息
	switch (S->GetStmtType()) {
	case EVexKit_StmtType::IF: { auto* D = S->Get<FStmtData_If>(); EmitDebugLine(ExtractToken(D->ConditionExpr)); } break;
	case EVexKit_StmtType::FOR: { auto* D = S->Get<FStmtData_For>(); EmitDebugLine(ExtractToken(D->ConditionExpr)); } break;
	case EVexKit_StmtType::WHILE: { auto* D = S->Get<FStmtData_While>(); EmitDebugLine(ExtractToken(D->ConditionExpr)); } break;
	case EVexKit_StmtType::DO_WHILE: { auto* D = S->Get<FStmtData_DoWhile>(); EmitDebugLine(ExtractToken(D->ConditionExpr)); } break;
	case EVexKit_StmtType::EXPRESSION: { auto* D = S->Get<FStmtData_Expr>(); EmitDebugLine(ExtractToken(D->Expr)); } break;
	case EVexKit_StmtType::VARIABLE_DECLARATION: { auto* D = S->Get<FStmtData_VarDecl>(); if (!D->Vars.IsEmpty()) EmitDebugLine(D->Vars[0].Identifier); } break;
	case EVexKit_StmtType::RETURN: { auto* D = S->Get<FStmtData_Return>(); EmitDebugLine(ExtractToken(D->Expr)); } break;
	default: break;
	}

	switch (S->GetStmtType()) {
	case EVexKit_StmtType::CONTINUE: UseContinue(); return true;
	case EVexKit_StmtType::BREAK: UseBreak(); return true;
	case EVexKit_StmtType::RETURN: { auto* D = S->Get<FStmtData_Return>(); if (D->Expr->IsPrimaryEmpty()) { FVexKit_TypeTerm O; if (!DeclareBuiltinConst(GetDefaultConstValueHandle(CurrentFunction->FunctionTypeTerm.GetReturnTypeTerm()), O)) return false; } else { FVexKit_TypeTerm O; if (!ResolveExpr(VexKit_Static::TypeTermBase::Void0, D->Expr, O)) return false; } UseReturn(); return true; }
	case EVexKit_StmtType::FUNCTION_DECLARATION: { auto* D = S->Get<FStmtData_FuncDecl>(); DeclareFunction(D); BeginScope(true); for (auto& P : D->Params) { FVexKit_TypeTerm O; if (!DeclareVariable(P.Identifier, P.Type, P.bArray, O, true)) return false; } ResolveStmt(D->Body); EndScope(); EndDeclareFunction(); return true; }
	case EVexKit_StmtType::FOR: { auto* D = S->Get<FStmtData_For>(); BeginScope(); ResolveStmt(D->InitStmt); int32 CS = GetCurrentAddress(); FVexKit_TypeTerm CT; if (!ResolveExpr(VexKit_Static::TypeTermBase::Int0, D->ConditionExpr, CT)) return false; if (!CT.IsInt()) { FVexKit_FunctionTypeTerm FT; if (!UseCast(CT, VexKit_Static::TypeTermBase::Int0, 0, FT)) return false; } int32 EJ = UseJumpIfFalse(); UsePop(); int32 BJ = UseJump(); int32 IS = GetCurrentAddress(); JumpStack.Push({IS}); FVexKit_TypeTerm IT; if (!ResolveExpr(VexKit_Static::TypeTermBase::Void0, D->IncrementExpr, IT)) return false; UsePop(); UseLoop(CS); PatchJump(BJ); ResolveStmt(D->BodyStmt); UseLoop(IS); PatchJump(EJ); UsePop(); ResolveBreak(); EndScope(); return true; }
	case EVexKit_StmtType::FOREACH: { auto* D = S->Get<FStmtData_Foreach>(); BeginScope(); FToken VI, II, AI; FVexKit_TypeTerm VT, IT, AT; int32 TC = D->Tokens.Num(); if (TC == 5) { auto& T = D->Tokens; if (VexKit_Static::VarTypeMap[T[0].Literal] != EVexKit_VarType::INT) Reporter->ThrowError(T[0], TEXT("expect int type.")); if (!DeclareVariable(T[1], T[0], false, IT) || !DeclareVariable(T[3], T[2], false, VT)) return false; II = T[1]; VI = T[3]; AI = T[4]; if (!UseVariable(AI, AT)) return false; if (!AT.bArray || VexKit_Static::VarTypeMap[T[2].Literal] != AT.Type) { Reporter->ThrowError(T[4], TEXT("expect array identifier.")); return false; } } else if (TC == 3) { if (D->Tokens[0].Type == EVexKit_TokenType::TYPE) { FToken IT0(EVexKit_TokenType::TYPE, TEXT("int"), -1, -1); II = FToken(EVexKit_TokenType::IDENTIFIER, IdentifierGenerator.Generate(), -1, -1); if (!DeclareVariable(II, IT0, false, IT) || !DeclareVariable(D->Tokens[1], D->Tokens[0], false, VT)) return false; VI = D->Tokens[1]; AI = D->Tokens[2]; if (!UseVariable(AI, AT)) return false; if (!AT.bArray || VexKit_Static::VarTypeMap[D->Tokens[0].Literal] != AT.Type) { Reporter->ThrowError(AI, TEXT("expect value type same as array")); return false; } } else { II = D->Tokens[0]; VI = D->Tokens[1]; AI = D->Tokens[2]; if (!UseVariable(II, IT) || !UseVariable(VI, VT)) return false; if (IT.Type != EVexKit_VarType::INT) { Reporter->ThrowError(II, TEXT("expect int type.")); return false; } if (!UseVariable(AI, AT)) return false; if (!AT.bArray || VT.Type != AT.Type) { Reporter->ThrowError(VI, TEXT("expect value type same as array")); return false; } } } else if (TC == 2) { VI = D->Tokens[0]; AI = D->Tokens[1]; FToken IT0(EVexKit_TokenType::TYPE, TEXT("int"), -1, -1); II = FToken(EVexKit_TokenType::IDENTIFIER, IdentifierGenerator.Generate(), -1, -1); if (!DeclareVariable(II, IT0, false, IT) || !UseVariable(VI, VT)) return false; if (!UseVariable(AI, AT)) return false; if (!AT.bArray || VT.Type != AT.Type) { Reporter->ThrowError(VI, TEXT("expect value type same as array")); return false; } } else check(0); int32 CS = GetCurrentAddress(); { FVexKit_TypeTerm CIT, CAT; if (!UseVariable(II, CIT)) return false; FVexKit_FunctionTypeTerm FT; if (!UseVariable(AI, CAT) || !UseFunction(FToken(EVexKit_TokenType::IDENTIFIER, TEXT("len"), -1, -1), {FVexKit_TypeTerm(), AT}, {true, -1, false}, FT)) return false; FVexKit_FunctionTypeTerm OT; if (!UseOperator(FToken(EVexKit_TokenType::LESS), {IT, IT}, OT)) return false; } int32 EJ = UseJumpIfFalse(); UsePop(); int32 BJ = UseJump(); int32 IS = GetCurrentAddress(); JumpStack.Push({IS}); { FVexKit_TypeTerm IIT; if (!UseVariable(II, IIT)) return false; FVexKit_FunctionTypeTerm OT; if (!UseOperator(FToken(EVexKit_TokenType::PLUS_PLUS), {IT}, OT)) return false; UsePop(); } UseLoop(CS); PatchJump(BJ); { FVexKit_TypeTerm AVT, AAT, AIT; if (!UseVariable(VI, AVT) || !UseVariable(AI, AAT) || !UseVariable(II, AIT)) return false; FVexKit_FunctionTypeTerm OIT; if (!UseIndex(AT, IT, OIT)) return false; FVexKit_FunctionTypeTerm OT; if (!UseOperator(FToken(EVexKit_TokenType::EQUAL), {VT, VT}, OT)) return false; UsePop(); } ResolveStmt(D->BodyStmt); UseLoop(IS); PatchJump(EJ); UsePop(); ResolveBreak(); UsePop(); UsePop(); UsePop(); EndScope(); return true; }
	case EVexKit_StmtType::DO_WHILE: { auto* D = S->Get<FStmtData_DoWhile>(); int32 BS = GetCurrentAddress(); JumpStack.Push({BS}); ResolveStmt(D->BodyStmt); FVexKit_TypeTerm CT; if (!ResolveExpr(VexKit_Static::TypeTermBase::Int0, D->ConditionExpr, CT)) return false; if (!CT.IsInt()) { FVexKit_FunctionTypeTerm FT; if (!UseCast(CT, VexKit_Static::TypeTermBase::Int0, 0, FT)) return false; } int32 EJ = UseJumpIfFalse(); UsePop(); UseLoop(BS); PatchJump(EJ); UsePop(); ResolveBreak(); return true; }
	case EVexKit_StmtType::WHILE: { auto* D = S->Get<FStmtData_While>(); int32 CS = GetCurrentAddress(); JumpStack.Push({CS}); FVexKit_TypeTerm CT; if (!ResolveExpr(VexKit_Static::TypeTermBase::Int0, D->ConditionExpr, CT)) return false; if (!CT.IsInt()) { FVexKit_FunctionTypeTerm FT; if (!UseCast(CT, VexKit_Static::TypeTermBase::Int0, 0, FT)) return false; } int32 EJ = UseJumpIfFalse(); UsePop(); ResolveStmt(D->BodyStmt); UseLoop(CS); PatchJump(EJ); UsePop(); ResolveBreak(); return true; }
	case EVexKit_StmtType::IF: { auto* D = S->Get<FStmtData_If>(); FVexKit_TypeTerm CT; if (!ResolveExpr(VexKit_Static::TypeTermBase::Int0, D->ConditionExpr, CT)) return false; if (!CT.IsInt()) { FVexKit_FunctionTypeTerm FT; if (!UseCast(CT, VexKit_Static::TypeTermBase::Int0, 0, FT)) return false; } int32 FJ = UseJumpIfFalse(); UsePop(); ResolveStmt(D->TrueStmt); int32 EJ = UseJump(); PatchJump(FJ); UsePop(); ResolveStmt(D->FalseStmt); PatchJump(EJ); return true; }
	case EVexKit_StmtType::BLOCK: { auto* D = S->Get<FStmtData_Block>(); BeginScope(); for (auto& SS : D->BodyStmts) ResolveStmt(SS); EndScope(); return true; }
	case EVexKit_StmtType::VARIABLE_DECLARATION: { auto* D = S->Get<FStmtData_VarDecl>(); FVexKit_TypeTerm VT; for (auto& V : D->Vars) { if (!DeclareVariable(V.Identifier, V.Type, V.bArray, VT)) return false; } if (!D->AssignExpr->IsPrimaryEmpty()) { FVexKit_TypeTerm AT; if (!ResolveExpr(VT, D->AssignExpr, AT)) return false; FVexKit_FunctionTypeTerm OT; if (!UseOperator(FToken(EVexKit_TokenType::EQUAL), {VT, AT}, OT)) return false; } return true; }
	case EVexKit_StmtType::EXPRESSION: { auto* D = S->Get<FStmtData_Expr>(); FVexKit_TypeTerm ET; if (!ResolveExpr(VexKit_Static::TypeTermBase::Void0, D->Expr, ET)) return false; UsePop(); return true; }
	case EVexKit_StmtType::EMPTY: break;
	} return true;
}

// Interpreter
void UVexKitScriptSubsystem::FInterpreter::Run() {
	FEditorScriptExecutionGuard EG;
	struct FVCFrame {
		FVexKit_ScriptFunction* F;
		FMemoryReader R;
		int32 B;
		int32 LineIndex = 0;  // 用于带状态的行号查询
		FVCFrame(FVexKit_ScriptFunction* Fn, int32 Bs) : F(Fn), R(Fn->CodeScript.Code, true), B(Bs) {}
	};
	if (!Assembly->ScriptFunctions.Num() || !Assembly->ScriptFunctions[0].CodeScript.Code.Num() || Assembly->GlobalVariables.Num() != VexContext->GeoCommandQueue.LocalVars.Num()) return;
	TArray<FVCFrame> FS = {{&Assembly->ScriptFunctions[0], 0}}; FS.Reserve(512); auto& NL = GetNativeFunctionLibrary(); auto& FR = FVexFuncRegistry::Get(); auto* Fr = &FS.Last(); TArray<FVexKit_Variable> DS; DS.Reserve(512); bool bR = true;

	// 调试状态
	int32 LastLine = -1;

	while (bR) {
		// 调试检查：在读取指令前检查断点
		if (DebugState && DebugState->bEnabled.load() && DebugNodeGuid.IsValid())
		{
			int32 PC = Fr->R.Tell();
			int32 CurrentLine = Fr->F->DebugInfo.GetLineNumber(PC, Fr->LineIndex);

			// 只在行号变化时检查断点（避免同一行多次触发）
			if (CurrentLine > 0 && CurrentLine != LastLine)
			{
				LastLine = CurrentLine;
				if (DebugState->ShouldBreak(DebugNodeGuid, CurrentLine, DebugElement))
				{
					// 暂停执行
					if (!DebugState->Pause(DebugNodeGuid, CurrentLine, DebugElement, DebugTotalElements, DS, Assembly->VariableSlots))
					{
						// 用户选择中止
						return;
					}
				}
			}
		}

		EVexKit_OpCode Op; Fr->R << Op;
		switch (Op) {
		case EVexKit_OpCode::OP_CAST:
			{
				int32 I, O;
				Fr->R << I << O;
				auto& F = NL.Functions[I];
				int32 SI = DS.Num() - 1 - O;
				auto& Fm = DS[SI];
				FVexKit_Variable To(F.FunctionTypeTerm.GetReturnTypeTerm());
				auto& CN = F.CodeNative;
				uint8* P = (uint8*)FMemory_Alloca_Aligned(CN->ParmsSize, CN->GetMinAlignment());
				FMemory::Memcpy(P + F.CodeNativeParamOffsets[0], To.Mem(), F.CodeNativeParamSizes[0]);
				FMemory::Memcpy(P + F.CodeNativeParamOffsets[1], Fm.Mem(), F.CodeNativeParamSizes[1]);
				FMemory::Memcpy(P + F.VexContextOffset, VexContext, sizeof(FVexKit_VexContextInstance));
				CN->ProcessEvent(CN, P);
				FMemory::Memcpy(VexContext, P + F.VexContextOffset, sizeof(FVexKit_VexContextInstance));
				FMemory::Memcpy(To.Mem(), P + F.CodeNativeParamOffsets[0], F.CodeNativeParamSizes[0]);
				DS[SI] = MoveTemp(To);
			}
			break;
		case EVexKit_OpCode::OP_CAST_REGISTRY:
			{
				int32 I, O;
				Fr->R << I << O;
				auto& M = FR.GetAll()[I];
				int32 SI = DS.Num() - 1 - O;
				auto& Fm = DS[SI];
				FVexKit_Variable To(M.FuncTerm.GetReturnTypeTerm());
				TArray<void*> Args;
				Args.Add(To.Mem());
				Args.Add(Fm.Mem());
				Args.Add(VexContext);
				M.Func(Args);
				DS[SI] = MoveTemp(To);
			}
			break;
		case EVexKit_OpCode::OP_CALL_NATIVE:
			{
				int32 I;
				Fr->R << I;
				auto& F = NL.Functions[I];
				bool bOR = F.FunctionTypeTerm.IsOperatorWithRef(), bI = F.FunctionTypeTerm.IsIndex(), bN = !bOR && !bI;
				auto& CN = F.CodeNative;
				auto& PO = F.CodeNativeParamOffsets;
				auto& PS = F.CodeNativeParamSizes;
				uint8* P = (uint8*)FMemory_Alloca_Aligned(CN->ParmsSize, CN->GetMinAlignment());
				int32 TS = DS.Num() - 1, AC = PO.Num();
				for (int32 J = 1; J < AC; J++)
				{
					if (J == 1 && bI)
					{
						int64 CA = reinterpret_cast<int64>(DS[TS - (AC - 1 - J)].Mem());
						FMemory::Memcpy(P + PO[J], &CA, sizeof(CA));
					}
					else FMemory::Memcpy(P + PO[J], DS[TS - (AC - 1 - J)].Mem(), PS[J]);
				}
				FVexKit_Variable Rs;
				if (bN)
				{
					Rs = FVexKit_Variable(F.FunctionTypeTerm.GetReturnTypeTerm(), nullptr);
					FMemory::Memcpy(P + PO[0], Rs.Mem(), PS[0]);
				}
				FMemory::Memcpy(P + F.VexContextOffset, VexContext, sizeof(FVexKit_VexContextInstance));
				CN->ProcessEvent(CN, P);
				FMemory::Memcpy(VexContext, P + F.VexContextOffset, sizeof(FVexKit_VexContextInstance));
				for (int32 J = 1; J < AC; J++)
				{
					if (J == 1 && bI)
					{
						int64 IA = 0;
						FMemory::Memcpy(&IA, P + PO[0], PS[0]);
						Rs = FVexKit_Variable(F.FunctionTypeTerm.GetReturnTypeTerm(), reinterpret_cast<void*>(IA),
						                      true);
					}
					else FMemory::Memcpy(DS[TS - (AC - 1 - J)].Mem(), P + PO[J], PS[J]);
				}
				if (bOR) { for (int32 J = 2; J < AC; J++) DS.Pop(); }
				if (bI)
				{
					for (int32 J = 1; J < AC; J++) DS.Pop();
					DS.Push(MoveTemp(Rs));
				}
				if (bN)
				{
					for (int32 J = 1; J < AC; J++) DS.Pop();
					FMemory::Memcpy(Rs.Mem(), P + PO[0], PS[0]);
					DS.Push(MoveTemp(Rs));
				}
			}
			break;
		case EVexKit_OpCode::OP_CALL_REGISTRY:
			{
				{
					int32 I;
					Fr->R << I;
					auto& M = FR.GetAll()[I];

					int32 TS = DS.Num() - 1;
					int32 AC = M.ParamSizes.Num();
					TArray<void*> Args;
					Args.Reserve(AC + (M.bNeedVCI ? 1 : 0));

					FVexKit_Variable Rs;
					int64 IA = 0;

					// pre call.
					switch (M.FuncTerm.NativeFunctionFlags)
					{
					case EVexKit_NativeFunctionFlags::OPERATOR_REF:
						{
							Args.Add(Rs.Mem());
							break;
						}
					case EVexKit_NativeFunctionFlags::INDEX:
						{
							Args.Add(&IA);
							break;
						}
					default: /** Normal */
						{
							Rs = FVexKit_Variable(M.FuncTerm.GetReturnTypeTerm());
							Args.Add(Rs.Mem());
						}
					}

					// call.
					{
						for (int32 J = 1; J < AC; J++) Args.Add(DS[TS - (AC - 1 - J)].Mem());
						if (M.bNeedVCI) Args.Add(VexContext);
						M.Func(Args);
					}

					// post call.
					switch (M.FuncTerm.NativeFunctionFlags)
					{
					case EVexKit_NativeFunctionFlags::OPERATOR_REF:
						{
							for (int32 J = 2; J < AC; J++) DS.Pop();
							break;
						}
					case EVexKit_NativeFunctionFlags::INDEX:
						{
							for (int32 J = 1; J < AC; J++) DS.Pop();
							Rs = FVexKit_Variable(M.FuncTerm.GetReturnTypeTerm(), reinterpret_cast<void*>(IA),true);
							DS.Push(MoveTemp(Rs));
							break;
						}
					default: /** Normal */
						{
							for (int32 J = 1; J < AC; J++) DS.Pop();
							DS.Push(MoveTemp(Rs));
						}
					}
				}
			}
			break;
		case EVexKit_OpCode::OP_PRINTF:
			{
				// 读取参数类型数组
				int32 N;
				Fr->R << N;
				TArray<EVexKit_VarType> Types;
				Types.SetNum(N);
				for (int32 I = 0; I < N; I++) Fr->R << Types[I];

				// 构建参数数组: [void*, format_string, arg0, arg1, ..., VCI]
				// 栈上有: format_string, arg0, arg1, ... (从底到顶)
				int32 TS = DS.Num() - 1;
				int32 AC = N + 1; // format + N args
				TArray<void*> Args;
				Args.Reserve(AC + 2); // void* + format + args + VCI

				FVexKit_Void Ret;
				Args.Add(&Ret); // Args[0] = void 返回值
				for (int32 J = 0; J < AC; J++) Args.Add(DS[TS - (AC - 1 - J)].Mem());
				Args.Add(VexContext); // VCI

				// 调用通用 printf
				TVexPrint::PrintfGeneric(Args, Types);

				// 弹出所有参数，push void 返回值（保持栈平衡，因为表达式语句后会 pop）
				for (int32 J = 0; J < AC; J++) DS.Pop();
				DS.Push(FVexKit_Variable(VexKit_Static::TypeTermBase::Void0));
			}
			break;
		case EVexKit_OpCode::OP_CALL_SCRIPT: { int32 I; Fr->R << I; auto& F = Assembly->ScriptFunctions[I]; int32 AC = F.FunctionTypeTerm.ArgTypeTerms.Num() - 1, BS = DS.Num() - AC; FS.Push(FVCFrame(&F, BS)); Fr = &FS.Last(); } break;
		case EVexKit_OpCode::OP_LOOP: { int32 T = Fr->R.Tell(), I; Fr->R << I; Fr->R.Seek(T - I); } break;
		case EVexKit_OpCode::OP_JUMP: { int32 T = Fr->R.Tell(), I; Fr->R << I; Fr->R.Seek(T + I); } break;
		case EVexKit_OpCode::OP_JUMP_IF_FALSE: { int32 T = Fr->R.Tell(), I; Fr->R << I; if (0 == *reinterpret_cast<const int32*>(DS.Last().Mem())) Fr->R.Seek(T + I); } break;
		case EVexKit_OpCode::OP_GET_VAR: { int32 I; Fr->R << I; DS.Push(DS[Fr->B + I].Ref()); } break;
		case EVexKit_OpCode::OP_DECLARE_GLOBAL: { int32 I; Fr->R << I; DS.Push(FVexKit_Variable(Assembly->GlobalVariables[I], VexContext->GeoCommandQueue.LocalVars[I].Value.GetMutableMemory(), true).Ref()); } break;
		case EVexKit_OpCode::OP_DECLARE_VAR: { int32 I; Fr->R << I; DS.Push(FVexKit_Variable(Assembly->VariableSlots[I].TypeTerm)); } break;
		case EVexKit_OpCode::OP_GET_CONST: { int32 I; Fr->R << I; DS.Push(Assembly->Consts[I].Copy()); } break;
		case EVexKit_OpCode::OP_RETURN: { int32 AC = Fr->F->FunctionTypeTerm.ArgTypeTerms.Num(); DS.SwapMemory(Fr->B, DS.Num() - 1); for (int32 J = 1; J < AC; J++) DS.Pop(); FS.Pop(); if (!FS.Num()) bR = false; else Fr = &FS.Last(); } break;
		case EVexKit_OpCode::OP_POP: DS.Pop(); break;
		}
	}
}

UE_ENABLE_OPTIMIZATION
