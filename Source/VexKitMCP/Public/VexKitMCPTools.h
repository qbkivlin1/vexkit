#pragma once

#include "CoreMinimal.h"

class FVexKitMCPServer;

/**
 * MCP Tools 注册和实现
 */
class VEXKITMCP_API FVexKitMCPTools
{
public:
    static void RegisterAllTools(FVexKitMCPServer& Server);

private:
    // ========== Graph Tools ==========
    static void RegisterGraphTools(FVexKitMCPServer& Server);
    
    // ========== View Tools ==========
    static void RegisterViewTools(FVexKitMCPServer& Server);
    
    // ========== Dev Tools ==========
    static void RegisterDevTools(FVexKitMCPServer& Server);
};
