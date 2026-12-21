// Tool: vexkit_get_crash_stack, vexkit_analyze_minidump
#include "MCPToolCommon.h"
#include "HAL/PlatformFileManager.h"
#include "Misc/FileHelper.h"

static TArray<TPair<FDateTime, FString>> GetCrashDirs()
{
    TArray<TPair<FDateTime, FString>> Result;
    FString CrashesDir = FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()) / TEXT("Crashes");
    auto& PF = FPlatformFileManager::Get().GetPlatformFile();
    
    PF.IterateDirectory(*CrashesDir, [&](const TCHAR* Path, bool bIsDir) -> bool {
        if (bIsDir) {
            FString CtxPath = FString(Path) / TEXT("CrashContext.runtime-xml");
            if (PF.FileExists(*CtxPath)) Result.Add({PF.GetTimeStamp(*CtxPath), Path});
        }
        return true;
    });
    Result.Sort([](const auto& A, const auto& B) { return A.Key > B.Key; });
    return Result;
}

static FString ExtractXmlTag(const FString& Xml, const FString& Tag)
{
    FString Start = FString::Printf(TEXT("<%s>"), *Tag), End = FString::Printf(TEXT("</%s>"), *Tag);
    int32 S = Xml.Find(Start); if (S == INDEX_NONE) return TEXT("");
    S += Start.Len(); int32 E = Xml.Find(End, ESearchCase::IgnoreCase, ESearchDir::FromStart, S);
    return E == INDEX_NONE ? TEXT("") : Xml.Mid(S, E - S).TrimStartAndEnd();
}

FVexKitMCP_CrashStackResponse Handle_GetCrashStack(const FVexKitMCP_AnalyzeMinidumpParams& P)
{
    FVexKitMCP_CrashStackResponse R;
    auto Dirs = GetCrashDirs();
    if (Dirs.Num() == 0) { R.SetError(TEXT("No crash logs found")); return R; }
    
    R.AvailableCrashes = Dirs.Num(); R.CrashDir = Dirs[0].Value; R.CrashTime = Dirs[0].Key.ToString();
    
    FString Xml; if (!FFileHelper::LoadFileToString(Xml, *(R.CrashDir / TEXT("CrashContext.runtime-xml")))) { R.SetError(TEXT("Failed to read crash context")); return R; }
    
    R.CrashType = ExtractXmlTag(Xml, TEXT("CrashType"));
    R.ErrorMessage = ExtractXmlTag(Xml, TEXT("ErrorMessage"));
    R.ErrorMessage.ReplaceInline(TEXT("&lt;"), TEXT("<")); R.ErrorMessage.ReplaceInline(TEXT("&gt;"), TEXT(">")); R.ErrorMessage.ReplaceInline(TEXT("&amp;"), TEXT("&"));
    R.bIsAssert = ExtractXmlTag(Xml, TEXT("IsAssert")).Equals(TEXT("true"), ESearchCase::IgnoreCase);
    FString Sec = ExtractXmlTag(Xml, TEXT("SecondsSinceStart")); if (!Sec.IsEmpty()) R.SecondsSinceStart = FCString::Atoi(*Sec);
    
    FString Stack = ExtractXmlTag(Xml, TEXT("PCallStack"));
    TArray<FString> Lines; Stack.ParseIntoArrayLines(Lines);
    for (const auto& L : Lines) {
        FString T = L.TrimStartAndEnd(); if (T.IsEmpty()) continue;
        FVexKitMCP_StackFrame F; F.Raw = T; F.bIsVexKit = T.Contains(TEXT("VexKit"));
        TArray<FString> Parts; T.ParseIntoArrayWS(Parts);
        if (Parts.Num() >= 1) F.Module = Parts[0];
        if (Parts.Num() >= 4) F.Offset = Parts[3];
        R.CallStack.Add(F);
    }
    R.SetSuccess();
    return R;
}

FVexKitMCP_AnalyzeMinidumpResponse Handle_AnalyzeMinidump(const FVexKitMCP_AnalyzeMinidumpParams& P)
{
    FVexKitMCP_AnalyzeMinidumpResponse R;
    FString CdbPath = TEXT("C:\\Program Files (x86)\\Windows Kits\\10\\Debuggers\\x64\\cdb.exe");
    auto& PF = FPlatformFileManager::Get().GetPlatformFile();
    if (!PF.FileExists(*CdbPath)) { R.SetError(TEXT("CDB not found. Install Windows SDK Debugging Tools.")); return R; }
    
    auto Dirs = GetCrashDirs();
    if (Dirs.Num() == 0) { R.SetError(TEXT("No crash dumps found")); return R; }
    
    R.CrashDir = Dirs[0].Value; R.DumpPath = R.CrashDir / TEXT("UEMinidump.dmp"); R.CrashTime = Dirs[0].Key.ToString();
    if (!PF.FileExists(*R.DumpPath)) { R.SetError(TEXT("Minidump not found")); return R; }
    
    FString ProjDir = FPaths::ConvertRelativePathToFull(FPaths::ProjectDir());
    FString SymPath = FString::Printf(TEXT("%s;%s;%s;srv*C:\\Symbols*https://msdl.microsoft.com/download/symbols"),
        *(ProjDir / TEXT("Plugins/VexKit/Binaries/Win64")), *(ProjDir / TEXT("Binaries/Win64")),
        *(FPaths::ConvertRelativePathToFull(FPaths::EngineDir()) / TEXT("Binaries/Win64")));
    
    FString Cmd = FString::Printf(TEXT(".sympath+ %s;!analyze -v;~*kn;q"), *SymPath);
    
    void* ReadPipe = nullptr, *WritePipe = nullptr;
    FPlatformProcess::CreatePipe(ReadPipe, WritePipe);
    auto Proc = FPlatformProcess::CreateProc(*CdbPath, *FString::Printf(TEXT("-z \"%s\" -c \"%s\""), *R.DumpPath, *Cmd), false, true, true, nullptr, 0, nullptr, WritePipe, ReadPipe);
    
    if (Proc.IsValid()) {
        FString Out;
        while (FPlatformProcess::IsProcRunning(Proc)) { Out += FPlatformProcess::ReadPipe(ReadPipe); FPlatformProcess::Sleep(0.1f); }
        Out += FPlatformProcess::ReadPipe(ReadPipe);
        FPlatformProcess::CloseProc(Proc); FPlatformProcess::ClosePipe(ReadPipe, WritePipe);
        
        TArray<FString> Lines; Out.ParseIntoArrayLines(Lines);
        for (const auto& L : Lines) if (L.Contains(TEXT("VexKit"))) { FVexKitMCP_MinidumpFrame F; F.Frame = L.TrimStartAndEnd(); R.VexKitFrames.Add(F); R.TotalFrames++; }
        R.RawOutput = Out; R.SetSuccess();
    } else { FPlatformProcess::ClosePipe(ReadPipe, WritePipe); R.SetError(TEXT("Failed to launch CDB")); }
    return R;
}

void Register_Crash(FVexKitMCPServer& Server)
{
    REGISTER_MCP_TOOL(Server, vexkit_get_crash_stack, "Get crash stack trace from the most recent UE crash", FVexKitMCP_AnalyzeMinidumpParams, FVexKitMCP_CrashStackResponse, Handle_GetCrashStack);
    REGISTER_MCP_TOOL(Server, vexkit_analyze_minidump, "Analyze crash minidump with CDB debugger", FVexKitMCP_AnalyzeMinidumpParams, FVexKitMCP_AnalyzeMinidumpResponse, Handle_AnalyzeMinidump);
}
