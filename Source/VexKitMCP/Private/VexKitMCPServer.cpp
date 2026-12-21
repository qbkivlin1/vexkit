#include "VexKitMCPServer.h"
#include "VexKitMCPTools.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"
#include "Sockets.h"
#include "SocketSubsystem.h"
#include "Interfaces/IPv4/IPv4Address.h"
#include "Interfaces/IPv4/IPv4Endpoint.h"
#include "Common/TcpSocketBuilder.h"
#include "Common/TcpListener.h"
#include "Async/Async.h"
#include "Misc/ScopeLock.h"
#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "HAL/FileManager.h"

DEFINE_LOG_CATEGORY(LogVexKitMCP);

FVexKitMCPServer::FVexKitMCPServer()
{
}

FVexKitMCPServer::~FVexKitMCPServer()
{
    Stop();
}

void FVexKitMCPServer::Start(int32 Port)
{
    if (bIsRunning)
    {
        UE_LOG(LogVexKitMCP, Warning, TEXT("MCP Server already running on port %d"), CurrentPort);
        return;
    }

    InitializeTools();
    
    // 创建 TCP Listener（端口冲突时自动尝试后续端口）
    int32 TryPort = Port;
    bool bStarted = false;
    for (int32 Attempt = 0; Attempt < 10; ++Attempt, ++TryPort)
    {
        FIPv4Endpoint Endpoint(FIPv4Address(127, 0, 0, 1), TryPort);
        TcpListener = MakeShared<FTcpListener>(Endpoint);
        TcpListener->OnConnectionAccepted().BindRaw(this, &FVexKitMCPServer::OnConnectionAccepted);

        if (TcpListener->Init())
        {
            bStarted = true;
            break;
        }

        UE_LOG(LogVexKitMCP, Warning, TEXT("Failed to start TCP listener on port %d"), TryPort);
        TcpListener.Reset();
    }

    if (!bStarted)
    {
        UE_LOG(LogVexKitMCP, Error, TEXT("Failed to start TCP listener after trying ports %d-%d"), Port, TryPort - 1);
        return;
    }

    CurrentPort = TryPort;
    bIsRunning = true;
    bShouldListen = true;
    WritePortFile(CurrentPort);
    
    // 启动接收线程
    ListenerThread = Async(EAsyncExecution::Thread, [this]()
    {
        while (bShouldListen)
        {
            // 发送队列中的响应
            FString QueuedResponse;
            while (ResponseQueue.Dequeue(QueuedResponse))
            {
                SendResponse(QueuedResponse);
            }

            TArray<FString> PendingLines;
            {
                FScopeLock SocketLock(&ClientSocketLock);
                if (ClientSocket)
                {
                    uint32 PendingDataSize = 0;
                    while (ClientSocket->HasPendingData(PendingDataSize) && PendingDataSize > 0)
                    {
                        TArray<uint8> Buffer;
                        Buffer.SetNumUninitialized(PendingDataSize);
                        int32 BytesRead = 0;

                        if (!ClientSocket->Recv(Buffer.GetData(), Buffer.Num(), BytesRead))
                        {
                            break;
                        }

                        FString JsonRequest = FString(UTF8_TO_TCHAR(reinterpret_cast<const char*>(Buffer.GetData())));
                        JsonRequest = JsonRequest.Left(BytesRead);

                        // 处理可能的多行请求 (JSON-RPC over newline)
                        TArray<FString> Lines;
                        JsonRequest.ParseIntoArrayLines(Lines);

                        for (const FString& Line : Lines)
                        {
                            if (!Line.IsEmpty())
                            {
                                PendingLines.Add(Line);
                            }
                        }
                    }
                }
            }

            for (const FString& Line : PendingLines)
            {
                UE_LOG(LogVexKitMCP, Log, TEXT("Received: %s"), *Line);

                // 在 GameThread 处理请求
                FString RequestCopy = Line;
                AsyncTask(ENamedThreads::GameThread, [this, RequestCopy]()
                {
                    TSharedPtr<FJsonObject> Response = HandleRequest(RequestCopy);
                    if (Response.IsValid())
                    {
                        FString ResponseStr;
                        TSharedRef<TJsonWriter<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>> Writer =
                            TJsonWriterFactory<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>::Create(&ResponseStr);
                        FJsonSerializer::Serialize(Response.ToSharedRef(), Writer);
                        ResponseStr += TEXT("\n");
                        QueueResponse(ResponseStr);
                    }
                });
            }
            FPlatformProcess::Sleep(0.01f);
        }
    });
    
    UE_LOG(LogVexKitMCP, Log, TEXT("VexKit MCP Server started on port %d"), CurrentPort);
}

void FVexKitMCPServer::Stop()
{
    if (!bIsRunning)
    {
        return;
    }

    bShouldListen = false;
    
    if (ListenerThread.IsValid())
    {
        ListenerThread.Wait();
    }
    
    {
        FScopeLock SocketLock(&ClientSocketLock);
        if (ClientSocket)
        {
            ClientSocket->Close();
            ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM)->DestroySocket(ClientSocket);
            ClientSocket = nullptr;
        }
    }
    
    if (TcpListener.IsValid())
    {
        TcpListener->Stop();
        TcpListener.Reset();
    }
    
    ClearPortFile();
    bIsRunning = false;
    
    UE_LOG(LogVexKitMCP, Log, TEXT("VexKit MCP Server stopped"));
}

void FVexKitMCPServer::RegisterTool(const FString& Name, const FString& Description, const TSharedPtr<FJsonObject>& Schema, FToolHandler Handler)
{
    FToolInfo Info;
    Info.Name = Name;
    Info.Description = Description;
    Info.InputSchema = Schema;
    Info.Handler = Handler;
    
    RegisteredTools.Add(Name, Info);
}

void FVexKitMCPServer::InitializeTools()
{
    // 首先注册 reload_tools，这样它永远存在
    RegisterReloadTool();
    FVexKitMCPTools::RegisterAllTools(*this);
}

void FVexKitMCPServer::RegisterReloadTool()
{
    TSharedPtr<FJsonObject> Schema = MakeShared<FJsonObject>();
    Schema->SetStringField(TEXT("type"), TEXT("object"));
    Schema->SetObjectField(TEXT("properties"), MakeShared<FJsonObject>());
    
    RegisterTool(
        TEXT("vexkit_reload_tools"),
        TEXT("Reinitialize all MCP tools (use after LiveCoding to register new tools)"),
        Schema,
        [this](const TSharedPtr<FJsonObject>& Params) -> TSharedPtr<FJsonObject>
        {
            TSharedPtr<FJsonObject> Result = MakeShared<FJsonObject>();
            
            ReinitializeTools();
            
            Result->SetStringField(TEXT("status"), TEXT("success"));
            Result->SetStringField(TEXT("message"), TEXT("All MCP tools have been reinitialized"));
            Result->SetNumberField(TEXT("toolCount"), RegisteredTools.Num());
            
            return Result;
        }
    );
}

void FVexKitMCPServer::ReinitializeTools()
{
    RegisteredTools.Empty();
    RegisterReloadTool();
    FVexKitMCPTools::RegisterAllTools(*this);
    UE_LOG(LogVexKitMCP, Log, TEXT("VexKit MCP Tools reinitialized. Total tools: %d"), RegisteredTools.Num());
}

bool FVexKitMCPServer::OnConnectionAccepted(FSocket* Socket, const FIPv4Endpoint& Endpoint)
{
    FScopeLock SocketLock(&ClientSocketLock);
    if (ClientSocket)
    {
        // 关闭旧连接
        ClientSocket->Close();
        ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM)->DestroySocket(ClientSocket);
        ClientSocket = nullptr;
    }

    ClientSocket = Socket;
    UE_LOG(LogVexKitMCP, Log, TEXT("MCP Client connected from %s"), *Endpoint.ToString());
    
    return true;
}

void FVexKitMCPServer::SendResponse(const FString& Response)
{
    FScopeLock SocketLock(&ClientSocketLock);
    if (ClientSocket && ClientSocket->GetConnectionState() == SCS_Connected)
    {
        FTCHARToUTF8 Converter(*Response);
        int32 BytesSent = 0;
        ClientSocket->Send(reinterpret_cast<const uint8*>(Converter.Get()), Converter.Length(), BytesSent);

        UE_LOG(LogVexKitMCP, Log, TEXT("Sent: %s"), *Response);
    }
}

FString FVexKitMCPServer::GetPortFilePath() const
{
    const FString Dir = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("VexKitMCP"));
    return FPaths::Combine(Dir, TEXT("port.txt"));
}

void FVexKitMCPServer::WritePortFile(int32 Port)
{
    const FString Dir = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("VexKitMCP"));
    IFileManager::Get().MakeDirectory(*Dir, true);
    const FString Path = GetPortFilePath();
    FFileHelper::SaveStringToFile(FString::FromInt(Port), *Path);
}

void FVexKitMCPServer::ClearPortFile()
{
    const FString Path = GetPortFilePath();
    if (IFileManager::Get().FileExists(*Path))
    {
        IFileManager::Get().Delete(*Path);
    }
}

void FVexKitMCPServer::QueueResponse(const FString& Response)
{
    ResponseQueue.Enqueue(Response);
}

TSharedPtr<FJsonObject> FVexKitMCPServer::HandleRequest(const FString& JsonRequest)
{
    TSharedPtr<FJsonObject> RequestObj;
    TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonRequest);
    
    if (!FJsonSerializer::Deserialize(Reader, RequestObj) || !RequestObj.IsValid())
    {
        TSharedPtr<FJsonObject> ErrorResponse = MakeShared<FJsonObject>();
        ErrorResponse->SetStringField(TEXT("error"), TEXT("Invalid JSON"));
        return ErrorResponse;
    }

    FString Method = RequestObj->GetStringField(TEXT("method"));
    TSharedPtr<FJsonObject> Params = RequestObj->GetObjectField(TEXT("params"));
    
    UE_LOG(LogVexKitMCP, Log, TEXT("Processing method: %s"), *Method);
    
    int64 Id = 0;
    if (RequestObj->HasField(TEXT("id")))
    {
        Id = static_cast<int64>(RequestObj->GetNumberField(TEXT("id")));
    }

    TSharedPtr<FJsonObject> Result;
    
    if (Method == TEXT("initialize"))
    {
        Result = HandleInitialize(Params);
    }
    else if (Method == TEXT("initialized") || Method == TEXT("notifications/initialized"))
    {
        // Client 确认初始化完成，无需响应
        return nullptr;
    }
    else if (Method == TEXT("tools/list"))
    {
        Result = HandleListTools(Params);
    }
    else if (Method == TEXT("tools/call"))
    {
        Result = HandleCallTool(Params);
    }
    else if (Method == TEXT("tools/reinitialize"))
    {
        // 重新初始化所有工具 - LiveCoding 后使用
        ReinitializeTools();
        Result = MakeShared<FJsonObject>();
        Result->SetStringField(TEXT("status"), TEXT("success"));
        Result->SetStringField(TEXT("message"), TEXT("All MCP tools have been reinitialized"));
        Result->SetNumberField(TEXT("toolCount"), RegisteredTools.Num());
    }
    else
    {
        TSharedPtr<FJsonObject> ErrorResponse = MakeShared<FJsonObject>();
        ErrorResponse->SetStringField(TEXT("jsonrpc"), TEXT("2.0"));
        ErrorResponse->SetNumberField(TEXT("id"), Id);
        
        TSharedPtr<FJsonObject> ErrorObj = MakeShared<FJsonObject>();
        ErrorObj->SetNumberField(TEXT("code"), -32601);
        ErrorObj->SetStringField(TEXT("message"), FString::Printf(TEXT("Unknown method: %s"), *Method));
        ErrorResponse->SetObjectField(TEXT("error"), ErrorObj);
        
        return ErrorResponse;
    }

    TSharedPtr<FJsonObject> Response = MakeShared<FJsonObject>();
    Response->SetStringField(TEXT("jsonrpc"), TEXT("2.0"));
    Response->SetNumberField(TEXT("id"), Id);
    Response->SetObjectField(TEXT("result"), Result);
    
    return Response;
}

TSharedPtr<FJsonObject> FVexKitMCPServer::HandleInitialize(const TSharedPtr<FJsonObject>& Params)
{
    TSharedPtr<FJsonObject> Result = MakeShared<FJsonObject>();
    Result->SetStringField(TEXT("protocolVersion"), TEXT("2024-11-05"));
    
    TSharedPtr<FJsonObject> ServerInfo = MakeShared<FJsonObject>();
    ServerInfo->SetStringField(TEXT("name"), TEXT("VexKit MCP Server"));
    ServerInfo->SetStringField(TEXT("version"), TEXT("1.0.0"));
    Result->SetObjectField(TEXT("serverInfo"), ServerInfo);
    
    TSharedPtr<FJsonObject> Capabilities = MakeShared<FJsonObject>();
    TSharedPtr<FJsonObject> ToolsCap = MakeShared<FJsonObject>();
    Capabilities->SetObjectField(TEXT("tools"), ToolsCap);
    Result->SetObjectField(TEXT("capabilities"), Capabilities);
    
    return Result;
}

TSharedPtr<FJsonObject> FVexKitMCPServer::HandleListTools(const TSharedPtr<FJsonObject>& Params)
{
    TSharedPtr<FJsonObject> Result = MakeShared<FJsonObject>();
    
    TArray<TSharedPtr<FJsonValue>> ToolsArray;
    for (const auto& Pair : RegisteredTools)
    {
        TSharedPtr<FJsonObject> ToolObj = MakeShared<FJsonObject>();
        ToolObj->SetStringField(TEXT("name"), Pair.Value.Name);
        ToolObj->SetStringField(TEXT("description"), Pair.Value.Description);
        if (Pair.Value.InputSchema.IsValid())
        {
            ToolObj->SetObjectField(TEXT("inputSchema"), Pair.Value.InputSchema);
        }
        ToolsArray.Add(MakeShared<FJsonValueObject>(ToolObj));
    }
    
    Result->SetArrayField(TEXT("tools"), ToolsArray);
    return Result;
}

TSharedPtr<FJsonObject> FVexKitMCPServer::HandleCallTool(const TSharedPtr<FJsonObject>& Params)
{
    FString ToolName = Params->GetStringField(TEXT("name"));
    TSharedPtr<FJsonObject> Arguments = Params->GetObjectField(TEXT("arguments"));
    
    TSharedPtr<FJsonObject> Result = MakeShared<FJsonObject>();
    
    if (FToolInfo* ToolInfo = RegisteredTools.Find(ToolName))
    {
        TSharedPtr<FJsonObject> ToolResult = ToolInfo->Handler(Arguments);
        
        if (ToolResult.IsValid())
        {
            TArray<TSharedPtr<FJsonValue>> ContentArray;
            TSharedPtr<FJsonObject> ContentItem = MakeShared<FJsonObject>();
            ContentItem->SetStringField(TEXT("type"), TEXT("text"));
            
            FString ResultStr;
            TSharedRef<TJsonWriter<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>> Writer = 
                TJsonWriterFactory<TCHAR, TCondensedJsonPrintPolicy<TCHAR>>::Create(&ResultStr);
            FJsonSerializer::Serialize(ToolResult.ToSharedRef(), Writer);
            ContentItem->SetStringField(TEXT("text"), ResultStr);
            
            ContentArray.Add(MakeShared<FJsonValueObject>(ContentItem));
            Result->SetArrayField(TEXT("content"), ContentArray);
        }
    }
    else
    {
        Result->SetBoolField(TEXT("isError"), true);
        
        TArray<TSharedPtr<FJsonValue>> ContentArray;
        TSharedPtr<FJsonObject> ContentItem = MakeShared<FJsonObject>();
        ContentItem->SetStringField(TEXT("type"), TEXT("text"));
        ContentItem->SetStringField(TEXT("text"), FString::Printf(TEXT("Unknown tool: %s"), *ToolName));
        ContentArray.Add(MakeShared<FJsonValueObject>(ContentItem));
        Result->SetArrayField(TEXT("content"), ContentArray);
    }
    
    return Result;
}
