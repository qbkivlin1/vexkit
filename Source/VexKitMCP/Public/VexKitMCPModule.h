#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FVexKitMCPModule : public IModuleInterface
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;

    static FVexKitMCPModule& Get();
    
    void StartServer(int32 Port = 8766);
    void StopServer();
    bool IsServerRunning() const;

private:
    TSharedPtr<class FVexKitMCPServer> MCPServer;
};
