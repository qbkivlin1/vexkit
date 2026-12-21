// Copyright VexKit. All Rights Reserved.
#pragma once

#include "VexKitFunctionTypes.h"
#include "Internationalization/Regex.h"

// ============================================================================
// 字符串函数
// ============================================================================

struct TVexString {
	static void Len(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Str = *static_cast<FString*>(Args[1]);
		Ret = static_cast<int64>(Str.Len());
	}
	
	static void Concat(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& A = *static_cast<FString*>(Args[1]);
		const auto& B = *static_cast<FString*>(Args[2]);
		Ret = A + B;
	}
	
	static void Find(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Str = *static_cast<FString*>(Args[1]);
		const auto& Sub = *static_cast<FString*>(Args[2]);
		Ret = static_cast<int64>(Str.Find(Sub));
	}
	
	static void Replace(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Str = *static_cast<FString*>(Args[1]);
		const auto& From = *static_cast<FString*>(Args[2]);
		const auto& To = *static_cast<FString*>(Args[3]);
		Ret = Str.Replace(*From, *To);
	}
	
	static void ToUpper(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Str = *static_cast<FString*>(Args[1]);
		Ret = Str.ToUpper();
	}
	
	static void ToLower(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Str = *static_cast<FString*>(Args[1]);
		Ret = Str.ToLower();
	}
	
	static void StartsWith(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Str = *static_cast<FString*>(Args[1]);
		const auto& Prefix = *static_cast<FString*>(Args[2]);
		Ret = Str.StartsWith(Prefix) ? 1 : 0;
	}
	
	static void EndsWith(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Str = *static_cast<FString*>(Args[1]);
		const auto& Suffix = *static_cast<FString*>(Args[2]);
		Ret = Str.EndsWith(Suffix) ? 1 : 0;
	}
	
	static void Substr(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Str = *static_cast<FString*>(Args[1]);
		const auto& Start = *static_cast<int64*>(Args[2]);
		const auto& Len = *static_cast<int64*>(Args[3]);
		Ret = Str.Mid(static_cast<int32>(Start), static_cast<int32>(Len));
	}
	
	static void Itoa(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Val = *static_cast<int64*>(Args[1]);
		Ret = FString::Printf(TEXT("%lld"), Val);
	}
	
	static void Ftoa(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Val = *static_cast<double*>(Args[1]);
		Ret = FString::Printf(TEXT("%g"), Val);
	}
	
	static void Atoi(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Str = *static_cast<FString*>(Args[1]);
		Ret = FCString::Atoi64(*Str);
	}
	
	static void Atof(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& Str = *static_cast<FString*>(Args[1]);
		Ret = FCString::Atod(*Str);
	}
	
	static void Split(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<FString>*>(Args[0]);
		const auto& Str = *static_cast<FString*>(Args[1]);
		const auto& Delim = *static_cast<FString*>(Args[2]);
		Str.ParseIntoArray(Ret, *Delim, true);
	}
	
	static void Join(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Arr = *static_cast<TArray<FString>*>(Args[1]);
		const auto& Delim = *static_cast<FString*>(Args[2]);
		Ret = FString::Join(Arr, *Delim);
	}
	
	static void Strip(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Str = *static_cast<FString*>(Args[1]);
		Ret = Str.TrimStartAndEnd();
	}
	
	static void LStrip(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Str = *static_cast<FString*>(Args[1]);
		Ret = Str.TrimStart();
	}
	
	static void RStrip(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Str = *static_cast<FString*>(Args[1]);
		Ret = Str.TrimEnd();
	}
	
	static void Chr(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Code = *static_cast<int64*>(Args[1]);
		Ret = FString::Chr(static_cast<TCHAR>(Code));
	}
	
	static void Ord(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Str = *static_cast<FString*>(Args[1]);
		Ret = (Str.Len() > 0) ? static_cast<int64>(Str[0]) : 0;
	}
	
	static void Match(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Pattern = *static_cast<FString*>(Args[1]);
		const auto& Str = *static_cast<FString*>(Args[2]);
		Ret = Str.MatchesWildcard(Pattern) ? 1 : 0;
	}
	
	static void IsAlpha(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Str = *static_cast<FString*>(Args[1]);
		Ret = 1;
		for (TCHAR C : Str) { if (!FChar::IsAlpha(C)) { Ret = 0; break; } }
	}
	
	static void IsDigit(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Str = *static_cast<FString*>(Args[1]);
		Ret = 1;
		for (TCHAR C : Str) { if (!FChar::IsDigit(C)) { Ret = 0; break; } }
	}
	
	static void ReFind(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Pattern = *static_cast<FString*>(Args[1]);
		const auto& Str = *static_cast<FString*>(Args[2]);
		FRegexPattern RegexPattern(*Pattern);
		FRegexMatcher Matcher(RegexPattern, *Str);
		Ret = Matcher.FindNext() ? static_cast<int64>(Matcher.GetMatchBeginning()) : -1;
	}
	
	static void ReFindAll(TArray<void*>& Args) {
		auto& Ret = *static_cast<TArray<FString>*>(Args[0]);
		const auto& Pattern = *static_cast<FString*>(Args[1]);
		const auto& Str = *static_cast<FString*>(Args[2]);
		Ret.Empty();
		FRegexPattern RegexPattern(*Pattern);
		FRegexMatcher Matcher(RegexPattern, *Str);
		while (Matcher.FindNext()) {
			Ret.Add(Matcher.GetCaptureGroup(0));
		}
	}
	
	static void ReMatch(TArray<void*>& Args) {
		auto& Ret = *static_cast<int64*>(Args[0]);
		const auto& Pattern = *static_cast<FString*>(Args[1]);
		const auto& Str = *static_cast<FString*>(Args[2]);
		FString FullPattern = FString::Printf(TEXT("^%s$"), *Pattern);
		FRegexPattern RegexPattern(*FullPattern);
		FRegexMatcher Matcher(RegexPattern, *Str);
		Ret = Matcher.FindNext() ? 1 : 0;
	}
	
	static void ReReplace(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Pattern = *static_cast<FString*>(Args[1]);
		const auto& Str = *static_cast<FString*>(Args[2]);
		const auto& Replacement = *static_cast<FString*>(Args[3]);
		FRegexPattern RegexPattern(*Pattern);
		FRegexMatcher Matcher(RegexPattern, *Str);
		Ret = Str;
		TArray<TPair<int32, int32>> Matches;
		while (Matcher.FindNext()) {
			Matches.Add({Matcher.GetMatchBeginning(), Matcher.GetMatchEnding()});
		}
		for (int32 I = Matches.Num() - 1; I >= 0; --I) {
			Ret = Ret.Left(Matches[I].Key) + Replacement + Ret.Mid(Matches[I].Value);
		}
	}
};

// 打印函数
struct TVexPrint {
	static void Printf1(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Str = *static_cast<FString*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[2]);
		VCI.GeoCommandQueue.Log.Add({.LogLevel=EVexKit_LogLevel::VERBOSE, .Message=Str});
	}
	
	static void Printf2(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Fmt = *static_cast<FString*>(Args[1]);
		const auto& Arg = *static_cast<FString*>(Args[2]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[3]);
		FString Result = Fmt.Replace(TEXT("%s"), *Arg);
		VCI.GeoCommandQueue.Log.Add({.LogLevel=EVexKit_LogLevel::VERBOSE, .Message=Result});
	}
	
	static void SprintfI(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Fmt = *static_cast<FString*>(Args[1]);
		const auto& Val = *static_cast<int64*>(Args[2]);
		Ret = Fmt.Replace(TEXT("%d"), *FString::FromInt(Val)).Replace(TEXT("%i"), *FString::FromInt(Val));
	}
	
	static void SprintfF(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Fmt = *static_cast<FString*>(Args[1]);
		const auto& Val = *static_cast<double*>(Args[2]);
		Ret = Fmt.Replace(TEXT("%f"), *FString::SanitizeFloat(Val)).Replace(TEXT("%g"), *FString::SanitizeFloat(Val));
	}
	
	static void SprintfS(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Fmt = *static_cast<FString*>(Args[1]);
		const auto& Val = *static_cast<FString*>(Args[2]);
		Ret = Fmt.Replace(TEXT("%s"), *Val);
	}
	
	static void SprintfV(TArray<void*>& Args) {
		auto& Ret = *static_cast<FString*>(Args[0]);
		const auto& Fmt = *static_cast<FString*>(Args[1]);
		const auto& Val = *static_cast<FVector*>(Args[2]);
		Ret = Fmt.Replace(TEXT("%v"), *Val.ToString());
	}

	// 解析格式串，返回参数类型列表
	// %d, %i -> INT, %f, %g -> FLOAT, %s -> STRING, %v -> VEC3, %u -> VEC2, %p -> VEC4
	static TArray<EVexKit_VarType> ParseFormatString(const FString& Fmt) {
		TArray<EVexKit_VarType> Types;
		int32 Pos = 0;
		while (Pos < Fmt.Len()) {
			int32 Found = Fmt.Find(TEXT("%"), ESearchCase::CaseSensitive, ESearchDir::FromStart, Pos);
			if (Found == INDEX_NONE) break;
			if (Found + 1 >= Fmt.Len()) break;
			TCHAR Spec = Fmt[Found + 1];
			switch (Spec) {
				case 'd': case 'i': Types.Add(EVexKit_VarType::INT); break;
				case 'f': case 'g': Types.Add(EVexKit_VarType::FLOAT); break;
				case 's': Types.Add(EVexKit_VarType::STRING); break;
				case 'v': Types.Add(EVexKit_VarType::VEC3); break;
				case 'u': Types.Add(EVexKit_VarType::VEC2); break;
				case 'p': Types.Add(EVexKit_VarType::VEC4); break;
				case '%': break; // %% 转义
				default: break;
			}
			Pos = Found + 2;
		}
		return Types;
	}

	// 通用 printf 实现，根据类型数组格式化参数
	// Args[0] = void (返回值), Args[1] = format string, Args[2..N] = 参数, Args[N+1] = VCI
	static void PrintfGeneric(TArray<void*>& Args, const TArray<EVexKit_VarType>& Types) {
		const auto& Fmt = *static_cast<FString*>(Args[1]);
		auto& VCI = *static_cast<FVexKit_VexContextInstance*>(Args[Args.Num() - 1]);

		// 替换第一个匹配的格式符
		auto ReplaceFirst = [](FString& Str, const TCHAR* Pattern, const FString& Replacement) -> bool {
			int32 Pos = Str.Find(Pattern, ESearchCase::CaseSensitive);
			if (Pos != INDEX_NONE) {
				Str = Str.Left(Pos) + Replacement + Str.Mid(Pos + FCString::Strlen(Pattern));
				return true;
			}
			return false;
		};

		FString Result = Fmt;
		for (int32 I = 0; I < Types.Num(); I++) {
			FString Replacement;
			switch (Types[I]) {
				case EVexKit_VarType::INT:
					Replacement = FString::FromInt(*static_cast<int64*>(Args[I + 2]));
					if (!ReplaceFirst(Result, TEXT("%d"), Replacement)) ReplaceFirst(Result, TEXT("%i"), Replacement);
					break;
				case EVexKit_VarType::FLOAT:
					Replacement = FString::SanitizeFloat(*static_cast<double*>(Args[I + 2]));
					if (!ReplaceFirst(Result, TEXT("%f"), Replacement)) ReplaceFirst(Result, TEXT("%g"), Replacement);
					break;
				case EVexKit_VarType::STRING:
					Replacement = *static_cast<FString*>(Args[I + 2]);
					ReplaceFirst(Result, TEXT("%s"), Replacement);
					break;
				case EVexKit_VarType::VEC3:
					Replacement = static_cast<FVector*>(Args[I + 2])->ToString();
					ReplaceFirst(Result, TEXT("%v"), Replacement);
					break;
				case EVexKit_VarType::VEC2:
					Replacement = static_cast<FVector2D*>(Args[I + 2])->ToString();
					ReplaceFirst(Result, TEXT("%u"), Replacement);
					break;
				case EVexKit_VarType::VEC4:
					Replacement = static_cast<FVector4*>(Args[I + 2])->ToString();
					ReplaceFirst(Result, TEXT("%p"), Replacement);
					break;
				default: break;
			}
		}
		VCI.GeoCommandQueue.Log.Add({.LogLevel=EVexKit_LogLevel::VERBOSE, .Message=Result});
	}
};
