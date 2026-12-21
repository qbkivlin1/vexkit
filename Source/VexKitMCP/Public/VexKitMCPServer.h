#pragma once

#include "CoreMinimal.h"
#include "Dom/JsonObject.h"
#include "Async/Future.h"
#include "Containers/Queue.h"
#include "HAL/CriticalSection.h"

class FTcpListener;
class FSocket;
struct FIPv4Endpoint;

DECLARE_LOG_CATEGORY_EXTERN(LogVexKitMCP, Log, All);

/**
 * MCP Server - 处理来自 Agent 的请求
 * 使用 TCP Socket + JSON-RPC 与 MCP Client 通信
 */
class VEXKITMCP_API FVexKitMCPServer : public TSharedFromThis<FVexKitMCPServer>
{
public:
    FVexKitMCPServer();
    ~FVexKitMCPServer();

    void Start(int32 Port = 8766);
    void Stop();
    bool IsRunning() const { return bIsRunning; }
    
    // 重新初始化所有工具（LiveCoding 后调用）
    void ReinitializeTools();

    // Tool 注册
    using FToolHandler = TFunction<TSharedPtr<FJsonObject>(const TSharedPtr<FJsonObject>& Params)>;
    void RegisterTool(const FString& Name, const FString& Description, const TSharedPtr<FJsonObject>& Schema, FToolHandler Handler);

private:
    void InitializeTools();
    void RegisterReloadTool();
    
    // 请求处理
    TSharedPtr<FJsonObject> HandleRequest(const FString& JsonRequest);
    TSharedPtr<FJsonObject> HandleInitialize(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleListTools(const TSharedPtr<FJsonObject>& Params);
    TSharedPtr<FJsonObject> HandleCallTool(const TSharedPtr<FJsonObject>& Params);

    // TCP 相关
    bool OnConnectionAccepted(FSocket* Socket, const FIPv4Endpoint& Endpoint);
    void SendResponse(const FString& Response);
    void QueueResponse(const FString& Response);
    void WritePortFile(int32 Port);
    void ClearPortFile();
    FString GetPortFilePath() const;

    struct FToolInfo
    {
        FString Name;
        FString Description;
        TSharedPtr<FJsonObject> InputSchema;
        FToolHandler Handler;
    };

    TMap<FString, FToolInfo> RegisteredTools;
    bool bIsRunning = false;
    bool bShouldListen = false;
    
    TSharedPtr<FTcpListener> TcpListener;
    FSocket* ClientSocket = nullptr;
    FCriticalSection ClientSocketLock;
    TFuture<void> ListenerThread;
    int32 CurrentPort = 0;
    
    // 响应队列 - 线程安全
    TQueue<FString, EQueueMode::Mpsc> ResponseQueue;
};
