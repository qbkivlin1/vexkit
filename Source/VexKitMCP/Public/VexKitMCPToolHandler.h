// VexKitMCPToolHandler.h - MCP 工具处理器基础设施
// 提供类型安全的参数解析和响应构建
//
// 使用规范:
// 1. 所有 MCP 工具的参数和响应都应定义为 USTRUCT (见 VexKitMCPParams.h)
// 2. 使用 REGISTER_MCP_TOOL 宏注册工具，自动处理 JSON 序列化
// 3. Handler 函数签名: ResponseType Handler(const ParamsType& Params)
// 4. ResponseType 必须是 USTRUCT，宏内部自动转换为 JSON

#pragma once

#include "CoreMinimal.h"
#include "JsonObjectConverter.h"
#include "VexKitMCPParams.h"

class FVexKitMCPServer;
class UVexKitAsset;
struct FVexKitDataNode;
enum class EVexKit_AttribOwner : uint8;

// ============================================================================
// 工具处理器辅助宏
// ============================================================================

/**
 * 注册 MCP 工具的便捷宏 (强类型版本)
 * @param Server        FVexKitMCPServer 实例
 * @param ToolName      工具名称 (不带引号，如 vexkit_cook)
 * @param Description   工具描述
 * @param ParamsType    参数 USTRUCT 类型
 * @param ResponseType  响应 USTRUCT 类型 (必须是 USTRUCT)
 * @param Handler       处理函数，签名: ResponseType(const ParamsType&)
 * 
 * 使用示例:
 *   REGISTER_MCP_TOOL(Server, vexkit_cook, "Cook a node", FVexKitMCP_CookParams, FVexKitMCP_CookResponse, HandleCook);
 */
#define REGISTER_MCP_TOOL(Server, ToolName, Description, ParamsType, ResponseType, Handler) \
	Server.RegisterTool( \
		TEXT(#ToolName), \
		TEXT(Description), \
		FVexKitMCPToolHandler::GenerateSchema<ParamsType>(), \
		[](const TSharedPtr<FJsonObject>& Params) -> TSharedPtr<FJsonObject> { \
			ParamsType TypedParams; \
			if (Params.IsValid()) { \
				FJsonObjectConverter::JsonObjectToUStruct(Params.ToSharedRef(), &TypedParams); \
			} \
			ResponseType TypedResponse = Handler(TypedParams); \
			return FVexKitMCPToolHandler::ToResponse(TypedResponse); \
		} \
	)

/**
 * 注册无参数 MCP 工具的便捷宏 (强类型版本)
 */
#define REGISTER_MCP_TOOL_NO_PARAMS(Server, ToolName, Description, ResponseType, Handler) \
	Server.RegisterTool( \
		TEXT(#ToolName), \
		TEXT(Description), \
		FVexKitMCPToolHandler::EmptySchema(), \
		[](const TSharedPtr<FJsonObject>& Params) -> TSharedPtr<FJsonObject> { \
			ResponseType TypedResponse = Handler(); \
			return FVexKitMCPToolHandler::ToResponse(TypedResponse); \
		} \
	)

// ============================================================================
// 工具处理器辅助类
// ============================================================================

class VEXKITMCP_API FVexKitMCPToolHandler
{
public:
	// 生成空 Schema (无参数工具)
	static TSharedPtr<FJsonObject> EmptySchema()
	{
		TSharedPtr<FJsonObject> Schema = MakeShared<FJsonObject>();
		Schema->SetStringField(TEXT("type"), TEXT("object"));
		Schema->SetObjectField(TEXT("properties"), MakeShared<FJsonObject>());
		return Schema;
	}

	// 从 USTRUCT 生成 JSON Schema
	template<typename T>
	static TSharedPtr<FJsonObject> GenerateSchema()
	{
		TSharedPtr<FJsonObject> Schema = MakeShared<FJsonObject>();
		Schema->SetStringField(TEXT("type"), TEXT("object"));
		
		TSharedPtr<FJsonObject> Props = MakeShared<FJsonObject>();
		TArray<TSharedPtr<FJsonValue>> Required;
		
		if (UScriptStruct* Struct = T::StaticStruct())
		{
			for (TFieldIterator<FProperty> It(Struct); It; ++It)
			{
				FProperty* Prop = *It;
				FString PropName = Prop->GetName();
				
				TSharedPtr<FJsonObject> PropSchema = MakeShared<FJsonObject>();
				
				if (CastField<FStrProperty>(Prop))
					PropSchema->SetStringField(TEXT("type"), TEXT("string"));
				else if (CastField<FIntProperty>(Prop) || CastField<FInt64Property>(Prop))
					PropSchema->SetStringField(TEXT("type"), TEXT("integer"));
				else if (CastField<FFloatProperty>(Prop) || CastField<FDoubleProperty>(Prop))
					PropSchema->SetStringField(TEXT("type"), TEXT("number"));
				else if (CastField<FBoolProperty>(Prop))
					PropSchema->SetStringField(TEXT("type"), TEXT("boolean"));
				else if (CastField<FArrayProperty>(Prop))
					PropSchema->SetStringField(TEXT("type"), TEXT("array"));
				else if (CastField<FStructProperty>(Prop))
					PropSchema->SetStringField(TEXT("type"), TEXT("object"));
				else
					PropSchema->SetStringField(TEXT("type"), TEXT("string"));
				
				Props->SetObjectField(PropName, PropSchema);
			}
		}
		
		Schema->SetObjectField(TEXT("properties"), Props);
		if (Required.Num() > 0)
			Schema->SetArrayField(TEXT("required"), Required);
		
		return Schema;
	}
	
	// 将 USTRUCT 响应转换为 JSON
	template<typename T>
	static TSharedPtr<FJsonObject> ToResponse(const T& Response)
	{
		TSharedPtr<FJsonObject> JsonObj = MakeShared<FJsonObject>();
		FJsonObjectConverter::UStructToJsonObject(T::StaticStruct(), &Response, JsonObj.ToSharedRef(), 0, 0);
		return JsonObj;
	}
	
	// 解析逗号分隔的 Vector
	static FVector ParseVector(const FString& Str, const FVector& Default = FVector::ZeroVector)
	{
		if (Str.IsEmpty()) return Default;
		TArray<FString> Parts;
		Str.ParseIntoArray(Parts, TEXT(","));
		if (Parts.Num() >= 3)
			return FVector(FCString::Atod(*Parts[0]), FCString::Atod(*Parts[1]), FCString::Atod(*Parts[2]));
		return Default;
	}
	
	// 解析逗号分隔的 Rotator
	static FRotator ParseRotator(const FString& Str, const FRotator& Default = FRotator::ZeroRotator)
	{
		if (Str.IsEmpty()) return Default;
		TArray<FString> Parts;
		Str.ParseIntoArray(Parts, TEXT(","));
		if (Parts.Num() >= 3)
			return FRotator(FCString::Atod(*Parts[0]), FCString::Atod(*Parts[1]), FCString::Atod(*Parts[2]));
		return Default;
	}
};

// VexKitMCPHelpers 实现在 MCPToolHandlers/MCPToolCommon.h 中 (inline)
