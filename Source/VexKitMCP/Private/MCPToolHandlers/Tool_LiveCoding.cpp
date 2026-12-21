// Tool: vexkit_live_coding_compile, vexkit_read_livecoding_log
#include "MCPToolCommon.h"
#include "HAL/PlatformFileManager.h"
#include "Misc/FileHelper.h"

#if WITH_LIVE_CODING
#include "ILiveCodingModule.h"
#endif

FVexKitMCP_LiveCodingResponse Handle_LiveCodingCompile()
{
    FVexKitMCP_LiveCodingResponse R;
#if WITH_LIVE_CODING
    auto* LC = FModuleManager::GetModulePtr<ILiveCodingModule>(LIVE_CODING_MODULE_NAME);
    if (LC && LC->IsEnabledForSession()) { LC->Compile(); R.bSuccess = true; R.Message = TEXT("Compilation triggered"); R.SetSuccess(); }
    else { R.bSuccess = false; R.SetError(TEXT("Live Coding not enabled")); }
#else
    R.bSuccess = false; R.SetError(TEXT("Live Coding not available"));
#endif
    return R;
}

FVexKitMCP_ReadLogResponse Handle_ReadLiveCodingLog(const FVexKitMCP_ReadOutputLogParams& P)
{
    FVexKitMCP_ReadLogResponse R;
    int32 N = FMath::Clamp(P.Lines, 1, 1000);
    R.LogPath = FPaths::ConvertRelativePathToFull(FPaths::EngineDir()) / TEXT("Programs/UnrealBuildTool/Log.txt");
    
    auto& PF = FPlatformFileManager::Get().GetPlatformFile();
    TUniquePtr<IFileHandle> H(PF.OpenRead(*R.LogPath, true));
    if (!H) { R.SetError(FString::Printf(TEXT("Failed to open: %s"), *R.LogPath)); return R; }
    
    int64 Size = H->Size(); TArray<uint8> Buf; Buf.SetNumUninitialized(Size + 1);
    H->Read(Buf.GetData(), Size); Buf[Size] = 0;
    
    FString Content = UTF8_TO_TCHAR((const char*)Buf.GetData());
    TArray<FString> Lines; Content.ParseIntoArrayLines(Lines);
    R.TotalLines = Lines.Num();
    
    for (int32 i = Lines.Num() - 1; i >= 0 && R.Logs.Num() < N; --i)
        if (P.Filter.IsEmpty() || Lines[i].Contains(P.Filter, ESearchCase::IgnoreCase)) R.Logs.Insert(Lines[i], 0);
    R.ReturnedLines = R.Logs.Num(); R.SetSuccess();
    return R;
}

void Register_LiveCoding(FVexKitMCPServer& Server)
{
    REGISTER_MCP_TOOL_NO_PARAMS(Server, vexkit_live_coding_compile, "Trigger Live Coding hot reload compilation", FVexKitMCP_LiveCodingResponse, Handle_LiveCodingCompile);
    REGISTER_MCP_TOOL(Server, vexkit_read_livecoding_log, "Read UnrealBuildTool log for LiveCoding errors", FVexKitMCP_ReadOutputLogParams, FVexKitMCP_ReadLogResponse, Handle_ReadLiveCodingLog);
}
