// VexKitMCPTools.cpp - MCP 工具注册入口
// 每个工具的实现在 MCPToolHandlers/Tool_*.cpp 中

#include "VexKitMCPTools.h"
#include "VexKitMCPServer.h"

// Graph Tools
extern void Register_ListNodes(FVexKitMCPServer& Server);
extern void Register_CreateNode(FVexKitMCPServer& Server);
extern void Register_Connect(FVexKitMCPServer& Server);
extern void Register_GetGraph(FVexKitMCPServer& Server);
extern void Register_SetParam(FVexKitMCPServer& Server);
extern void Register_Cook(FVexKitMCPServer& Server);
extern void Register_SpawnActor(FVexKitMCPServer& Server);

// View Tools
extern void Register_Spreadsheet(FVexKitMCPServer& Server);
extern void Register_InspectGeo(FVexKitMCPServer& Server);
extern void Register_GetLogs(FVexKitMCPServer& Server);
extern void Register_DumpGeo(FVexKitMCPServer& Server);

// Dev Tools
extern void Register_ListImplementedNodes(FVexKitMCPServer& Server);
extern void Register_NodeDoc(FVexKitMCPServer& Server);
extern void Register_NodeTemplate(FVexKitMCPServer& Server);
extern void Register_LiveCoding(FVexKitMCPServer& Server);
extern void Register_OutputLog(FVexKitMCPServer& Server);
extern void Register_Assets(FVexKitMCPServer& Server);
extern void Register_Crash(FVexKitMCPServer& Server);
extern void Register_Refresh(FVexKitMCPServer& Server);

void FVexKitMCPTools::RegisterAllTools(FVexKitMCPServer& Server)
{
    RegisterGraphTools(Server);
    RegisterViewTools(Server);
    RegisterDevTools(Server);
}

void FVexKitMCPTools::RegisterGraphTools(FVexKitMCPServer& Server)
{
    Register_ListNodes(Server);
    Register_CreateNode(Server);
    Register_Connect(Server);
    Register_GetGraph(Server);
    Register_SetParam(Server);
    Register_Cook(Server);
    Register_SpawnActor(Server);
}

void FVexKitMCPTools::RegisterViewTools(FVexKitMCPServer& Server)
{
    Register_Spreadsheet(Server);
    Register_InspectGeo(Server);
    Register_GetLogs(Server);
    Register_DumpGeo(Server);
}

void FVexKitMCPTools::RegisterDevTools(FVexKitMCPServer& Server)
{
    Register_ListImplementedNodes(Server);
    Register_NodeDoc(Server);
    Register_NodeTemplate(Server);
    Register_LiveCoding(Server);
    Register_OutputLog(Server);
    Register_Assets(Server);
    Register_Crash(Server);
    Register_Refresh(Server);
}
