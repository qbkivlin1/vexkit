#include "VexKitMCPModule.h"
#include "VexKitMCPServer.h"

#define LOCTEXT_NAMESPACE "FVexKitMCPModule"

void FVexKitMCPModule::StartupModule()
{
    MCPServer = MakeShared<FVexKitMCPServer>();
    
    // 默认启动 MCP Server
    StartServer();
}

void FVexKitMCPModule::ShutdownModule()
{
    StopServer();
    MCPServer.Reset();
}

FVexKitMCPModule& FVexKitMCPModule::Get()
{
    return FModuleManager::GetModuleChecked<FVexKitMCPModule>("VexKitMCP");
}

void FVexKitMCPModule::StartServer(int32 Port)
{
    if (MCPServer.IsValid())
    {
        MCPServer->Start(Port);
    }
}

void FVexKitMCPModule::StopServer()
{
    if (MCPServer.IsValid())
    {
        MCPServer->Stop();
    }
}

bool FVexKitMCPModule::IsServerRunning() const
{
    return MCPServer.IsValid() && MCPServer->IsRunning();
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FVexKitMCPModule, VexKitMCP)
