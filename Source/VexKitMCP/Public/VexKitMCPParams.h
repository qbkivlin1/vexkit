// VexKitMCPParams.h - MCP 工具参数结构体定义
#pragma once
#include "CoreMinimal.h"
#include "VexKitMCPParams.generated.h"

// ============================================================================
// 通用类型
// ============================================================================
USTRUCT() struct FVexKitMCP_Position2D { GENERATED_BODY() UPROPERTY() double X = 0.0; UPROPERTY() double Y = 0.0; };
USTRUCT() struct FVexKitMCP_Vector3D { GENERATED_BODY() UPROPERTY() double X = 0.0; UPROPERTY() double Y = 0.0; UPROPERTY() double Z = 0.0; FVector ToFVector() const { return FVector(X, Y, Z); } static FVexKitMCP_Vector3D FromFVector(const FVector& V) { return {V.X, V.Y, V.Z}; } };

// ============================================================================
// Graph Tools 参数
// ============================================================================
USTRUCT() struct FVexKitMCP_ListNodesParams { GENERATED_BODY() UPROPERTY() FString Category; };
USTRUCT() struct FVexKitMCP_CreateNodeParams { GENERATED_BODY() UPROPERTY() FString NodeType; UPROPERTY() FString GraphPath; UPROPERTY() FVexKitMCP_Position2D Position; };
USTRUCT() struct FVexKitMCP_ConnectParams { GENERATED_BODY() UPROPERTY() FString GraphPath; UPROPERTY() FString FromNode; UPROPERTY() FString ToNode; UPROPERTY() int32 FromPin = 0; UPROPERTY() int32 ToPin = 0; };
USTRUCT() struct FVexKitMCP_GetGraphParams { GENERATED_BODY() UPROPERTY() FString GraphPath; };
USTRUCT() struct FVexKitMCP_SetParamParams { GENERATED_BODY() UPROPERTY() FString GraphPath; UPROPERTY() FString NodeId; UPROPERTY() FString ParamName; UPROPERTY() FString Value; };
USTRUCT() struct FVexKitMCP_CookParams { GENERATED_BODY() UPROPERTY() FString GraphPath; UPROPERTY() FString NodeId; };
USTRUCT() struct FVexKitMCP_SpawnActorParams { GENERATED_BODY() UPROPERTY() FString AssetPath; UPROPERTY() FString Location; UPROPERTY() FString Rotation; UPROPERTY() FString Scale; };

// ============================================================================
// View Tools 参数
// ============================================================================
USTRUCT() struct FVexKitMCP_SpreadsheetParams { GENERATED_BODY() UPROPERTY() FString GraphPath; UPROPERTY() FString NodeId; UPROPERTY() FString AttribOwner; UPROPERTY() TArray<FString> Attribs; UPROPERTY() int64 Offset = 0; UPROPERTY() int64 Limit = 100; UPROPERTY() bool bShowTopology = false; };
USTRUCT() struct FVexKitMCP_InspectGeoParams { GENERATED_BODY() UPROPERTY() FString GraphPath; UPROPERTY() FString NodeId; };
USTRUCT() struct FVexKitMCP_GetLogsParams { GENERATED_BODY() UPROPERTY() FString GraphPath; UPROPERTY() FString NodeId; };
USTRUCT() struct FVexKitMCP_DumpGeoParams { GENERATED_BODY() UPROPERTY() FString GraphPath; UPROPERTY() FString NodeId; UPROPERTY() bool bIncludePoints = true; UPROPERTY() bool bIncludePrims = true; UPROPERTY() bool bIncludeVertices = false; UPROPERTY() bool bIncludeDetail = true; UPROPERTY() int64 MaxPoints = 1000; UPROPERTY() int64 MaxPrims = 500; };


// ============================================================================
// Dev Tools 参数
// ============================================================================
USTRUCT() struct FVexKitMCP_NodeDocParams { GENERATED_BODY() UPROPERTY() FString NodeName; };
USTRUCT() struct FVexKitMCP_GetNodeTemplateParams { GENERATED_BODY() UPROPERTY() FString NodeName; };
USTRUCT() struct FVexKitMCP_ReadOutputLogParams { GENERATED_BODY() UPROPERTY() int32 Lines = 100; UPROPERTY() FString Filter; };
USTRUCT() struct FVexKitMCP_ListAssetsParams { GENERATED_BODY() UPROPERTY() FString Path; };
USTRUCT() struct FVexKitMCP_CreateAssetParams { GENERATED_BODY() UPROPERTY() FString AssetPath; };
USTRUCT() struct FVexKitMCP_SaveAssetParams { GENERATED_BODY() UPROPERTY() FString AssetPath; };
USTRUCT() struct FVexKitMCP_DeleteAssetParams { GENERATED_BODY() UPROPERTY() FString AssetPath; };
USTRUCT() struct FVexKitMCP_AnalyzeMinidumpParams { GENERATED_BODY() UPROPERTY() FString DumpPath; };
USTRUCT() struct FVexKitMCP_RefreshNodesParams { GENERATED_BODY() };
USTRUCT() struct FVexKitMCP_RefreshAssetParams { GENERATED_BODY() UPROPERTY() FString AssetPath; UPROPERTY() bool bCook = true; };

// ============================================================================
// 响应结构体 - 基础
// ============================================================================
USTRUCT() struct FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() FString Status; UPROPERTY() FString Error; void SetError(const FString& Msg) { Status = TEXT("error"); Error = Msg; } void SetSuccess(const FString& S = TEXT("success")) { Status = S; } bool IsError() const { return !Error.IsEmpty(); } };

// ============================================================================
// Graph Tools 响应
// ============================================================================
USTRUCT() struct FVexKitMCP_NodeInfo { GENERATED_BODY() UPROPERTY() FString Name; UPROPERTY() FString Category; UPROPERTY() FString Class; };
USTRUCT() struct FVexKitMCP_CategoryInfo { GENERATED_BODY() UPROPERTY() FString Name; UPROPERTY() int32 NodeCount = 0; };
USTRUCT() struct FVexKitMCP_ListNodesResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() TArray<FVexKitMCP_NodeInfo> Nodes; UPROPERTY() TArray<FVexKitMCP_CategoryInfo> Categories; UPROPERTY() int32 Count = 0; };
USTRUCT() struct FVexKitMCP_CreateNodeResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() FString NodeId; UPROPERTY() FString NodeType; };
USTRUCT() struct FVexKitMCP_ConnectResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() FString FromNode; UPROPERTY() FString ToNode; UPROPERTY() int32 FromPin = 0; UPROPERTY() int32 ToPin = 0; };
USTRUCT() struct FVexKitMCP_GraphNodeInfo { GENERATED_BODY() UPROPERTY() FString Id; UPROPERTY() FString Type; UPROPERTY() FString Category; UPROPERTY() bool bIsDisplay = false; UPROPERTY() bool bIsBypassed = false; UPROPERTY() FVexKitMCP_Position2D Position; UPROPERTY() int32 InputPinCount = 0; UPROPERTY() int32 OutputPinCount = 0; UPROPERTY() FString Log; };
USTRUCT() struct FVexKitMCP_ConnectionInfo { GENERATED_BODY() UPROPERTY() FString FromNode; UPROPERTY() int32 FromPin = 0; UPROPERTY() FString ToNode; UPROPERTY() int32 ToPin = 0; };
USTRUCT() struct FVexKitMCP_GetGraphResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() TArray<FVexKitMCP_GraphNodeInfo> Nodes; UPROPERTY() TArray<FVexKitMCP_ConnectionInfo> Connections; UPROPERTY() int32 NodeCount = 0; UPROPERTY() int32 ConnectionCount = 0; };
USTRUCT() struct FVexKitMCP_SetParamResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() FString ParamName; UPROPERTY() FString Value; };
USTRUCT() struct FVexKitMCP_CookResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() bool bSuccess = false; UPROPERTY() FString NodeId; UPROPERTY() FString Log; };
USTRUCT() struct FVexKitMCP_SpawnActorResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() FString AssetPath; UPROPERTY() FString ActorName; UPROPERTY() FString Location; };

// ============================================================================
// View Tools 响应
// ============================================================================
USTRUCT() struct FVexKitMCP_ColumnInfo { GENERATED_BODY() UPROPERTY() FString Name; UPROPERTY() FString Type; };
USTRUCT() struct FVexKitMCP_SpreadsheetRow { GENERATED_BODY() UPROPERTY() int64 Index = 0; UPROPERTY() FString ValuesJson; /* JSON object string for dynamic attribute values */ };
USTRUCT() struct FVexKitMCP_SpreadsheetResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() int64 TotalCount = 0; UPROPERTY() FString AttribOwner; UPROPERTY() TArray<FVexKitMCP_ColumnInfo> Columns; UPROPERTY() TArray<FVexKitMCP_SpreadsheetRow> Rows; UPROPERTY() int32 ReturnedCount = 0; };
USTRUCT() struct FVexKitMCP_AttribInfo { GENERATED_BODY() UPROPERTY() FString Name; UPROPERTY() FString Type; };
USTRUCT() struct FVexKitMCP_AttribsByOwner { GENERATED_BODY() UPROPERTY() TArray<FVexKitMCP_AttribInfo> Point; UPROPERTY() TArray<FVexKitMCP_AttribInfo> Vertex; UPROPERTY() TArray<FVexKitMCP_AttribInfo> Prim; UPROPERTY() TArray<FVexKitMCP_AttribInfo> Detail; };
USTRUCT() struct FVexKitMCP_BoundingBox { GENERATED_BODY() UPROPERTY() FVexKitMCP_Vector3D Min; UPROPERTY() FVexKitMCP_Vector3D Max; };
USTRUCT() struct FVexKitMCP_InspectGeoResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() FString NodeId; UPROPERTY() FString NodeType; UPROPERTY() int64 PointCount = 0; UPROPERTY() int64 VertexCount = 0; UPROPERTY() int64 PrimCount = 0; UPROPERTY() int32 OutputCount = 0; UPROPERTY() FVexKitMCP_BoundingBox BoundingBox; UPROPERTY() FVexKitMCP_AttribsByOwner Attributes; UPROPERTY() FString Log; };
USTRUCT() struct FVexKitMCP_NodeLogInfo { GENERATED_BODY() UPROPERTY() FString NodeId; UPROPERTY() FString NodeType; UPROPERTY() FString Log; };
USTRUCT() struct FVexKitMCP_GetLogsResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() FString NodeId; UPROPERTY() FString Log; UPROPERTY() FString ParameterLog; UPROPERTY() TArray<FVexKitMCP_NodeLogInfo> Logs; };
USTRUCT() struct FVexKitMCP_GeoPointData { GENERATED_BODY() UPROPERTY() FVexKitMCP_Vector3D P; UPROPERTY() FString Attribs; };
USTRUCT() struct FVexKitMCP_GeoPrimData { GENERATED_BODY() UPROPERTY() FString Type; UPROPERTY() TArray<int64> Vertices; UPROPERTY() TArray<int64> Points; UPROPERTY() FString Attribs; };
USTRUCT() struct FVexKitMCP_GeoVertexData { GENERATED_BODY() UPROPERTY() int64 Point = 0; UPROPERTY() FString Attribs; };
USTRUCT() struct FVexKitMCP_DumpGeoResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() FString NodeId; UPROPERTY() FString NodeType; UPROPERTY() int64 PointCount = 0; UPROPERTY() int64 PrimCount = 0; UPROPERTY() int64 VertexCount = 0; UPROPERTY() FVexKitMCP_BoundingBox BoundingBox; UPROPERTY() FVexKitMCP_AttribsByOwner Attributes; UPROPERTY() TArray<FVexKitMCP_GeoPointData> Points; UPROPERTY() TArray<FVexKitMCP_GeoPrimData> Prims; UPROPERTY() TArray<FVexKitMCP_GeoVertexData> Vertices; UPROPERTY() FString Detail; UPROPERTY() bool bPointsTruncated = false; UPROPERTY() bool bPrimsTruncated = false; UPROPERTY() bool bVerticesTruncated = false; };


// ============================================================================
// Dev Tools 响应
// ============================================================================
USTRUCT() struct FVexKitMCP_ListImplementedNodesResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() int32 TotalCount = 0; };
USTRUCT() struct FVexKitMCP_NodeDocResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() FString NodeType; UPROPERTY() FString DocUrl; UPROPERTY() FString Hint; };
USTRUCT() struct FVexKitMCP_NodeTemplateResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() FString HeaderFile; UPROPERTY() FString HeaderContent; UPROPERTY() FString CppFile; UPROPERTY() FString CppContent; UPROPERTY() FString Hint; };
USTRUCT() struct FVexKitMCP_LiveCodingResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() bool bSuccess = false; UPROPERTY() FString Message; };
USTRUCT() struct FVexKitMCP_ReadLogResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() FString LogPath; UPROPERTY() int32 TotalLines = 0; UPROPERTY() int32 ReturnedLines = 0; UPROPERTY() TArray<FString> Logs; };
USTRUCT() struct FVexKitMCP_AssetInfo { GENERATED_BODY() UPROPERTY() FString Path; UPROPERTY() FString Name; };
USTRUCT() struct FVexKitMCP_ListAssetsResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() TArray<FVexKitMCP_AssetInfo> Assets; UPROPERTY() int32 Count = 0; };
USTRUCT() struct FVexKitMCP_CreateAssetResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() FString AssetPath; UPROPERTY() bool bSaved = false; };
USTRUCT() struct FVexKitMCP_SaveAssetResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() FString AssetPath; UPROPERTY() bool bSaved = false; };
USTRUCT() struct FVexKitMCP_DeleteAssetResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() FString AssetPath; UPROPERTY() FString Hint; };
USTRUCT() struct FVexKitMCP_StackFrame { GENERATED_BODY() UPROPERTY() FString Module; UPROPERTY() FString Offset; UPROPERTY() FString Raw; UPROPERTY() bool bIsVexKit = false; };
USTRUCT() struct FVexKitMCP_CrashStackResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() FString CrashDir; UPROPERTY() FString CrashTime; UPROPERTY() int32 AvailableCrashes = 0; UPROPERTY() FString CrashType; UPROPERTY() FString ErrorMessage; UPROPERTY() bool bIsAssert = false; UPROPERTY() int32 SecondsSinceStart = 0; UPROPERTY() FString CrashedThread; UPROPERTY() TArray<FVexKitMCP_StackFrame> CallStack; };
USTRUCT() struct FVexKitMCP_MinidumpFrame { GENERATED_BODY() UPROPERTY() FString Frame; };
USTRUCT() struct FVexKitMCP_AnalyzeMinidumpResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() FString CrashDir; UPROPERTY() FString DumpPath; UPROPERTY() FString CrashTime; UPROPERTY() TArray<FVexKitMCP_MinidumpFrame> VexKitFrames; UPROPERTY() int32 TotalFrames = 0; UPROPERTY() FString RawOutput; };
USTRUCT() struct FVexKitMCP_RefreshNodesResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() int32 NodeCount = 0; UPROPERTY() int32 NewNodes = 0; UPROPERTY() TArray<FString> NewNodeNames; };
USTRUCT() struct FVexKitMCP_RefreshAssetResponse : public FVexKitMCP_BaseResponse { GENERATED_BODY() UPROPERTY() FString AssetPath; UPROPERTY() bool bEditorOpen = false; UPROPERTY() bool bCooked = false; };

