// Tool: vexkit_read_output_log
#include "MCPToolCommon.h"
#include "HAL/PlatformFileManager.h"
#include "Misc/FileHelper.h"

FVexKitMCP_ReadLogResponse Handle_ReadOutputLog(const FVexKitMCP_ReadOutputLogParams& P)
{
    FVexKitMCP_ReadLogResponse R;
    int32 N = FMath::Clamp(P.Lines, 1, 500);
    R.LogPath = FPaths::ConvertRelativePathToFull(FPaths::ProjectLogDir()) + FApp::GetProjectName() + TEXT(".log");
    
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

void Register_OutputLog(FVexKitMCPServer& Server)
{
    REGISTER_MCP_TOOL(Server, vexkit_read_output_log, "Read recent UE Editor output log entries", FVexKitMCP_ReadOutputLogParams, FVexKitMCP_ReadLogResponse, Handle_ReadOutputLog);
}
