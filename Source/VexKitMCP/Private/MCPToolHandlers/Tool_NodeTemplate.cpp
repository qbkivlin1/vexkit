// Tool: vexkit_get_node_template
#include "MCPToolCommon.h"

FVexKitMCP_NodeTemplateResponse Handle_GetNodeTemplate(const FVexKitMCP_GetNodeTemplateParams& P)
{
    FVexKitMCP_NodeTemplateResponse R;
    FString N = P.NodeName.IsEmpty() ? TEXT("MyNode") : P.NodeName;
    FString Cls = FString::Printf(TEXT("UVexKitNode%s"), *N);
    FString Par = FString::Printf(TEXT("FVexKitNode%sParameter"), *N);
    
    R.HeaderFile = FString::Printf(TEXT("VexKitNode%s.h"), *N);
    R.HeaderContent = FString::Printf(TEXT(R"(#pragma once
#include "VexKitNode/VexKitNodeBase.h"
#include "%s.generated.h"

USTRUCT()
struct %s { GENERATED_BODY() UPROPERTY(EditAnywhere) float Value = 1.0f; };

UCLASS()
class VEXKIT_API %s : public UVexKitNodeBase
{
    GENERATED_BODY()
public:
    %s() { Category = TEXT("Custom"); Name = TEXT("%s"); }
    virtual bool Cook(FVexKitDataNode& InNode) override;
    virtual UScriptStruct* GetParameterType() override { return %s::StaticStruct(); }
};
)"), *N, *Par, *Cls, *Cls, *N, *Par);

    R.CppFile = FString::Printf(TEXT("VexKitNode%s.cpp"), *N);
    R.CppContent = FString::Printf(TEXT(R"(#include "VexKitNode/%s.h"
#include "VexKitFunctionInternal.h"

bool %s::Cook(FVexKitDataNode& InNode)
{
    using namespace VexKit_Func::Topology;
    using namespace VexKit_Func::Attribute;
    const auto& Param = InNode.Parameter.Get<%s>();
    FVexKit_VexContext Ctx; InNode.GeoInput.CopyInputsToOutputs(); Ctx.GeoInput = InNode.GeoInput;
    // TODO: Implement logic
    Ctx.Commit(); InNode.FetchLog(Ctx); InNode.GeoInput = Ctx.GeoInput;
    return true;
}
)"), *N, *Cls, *Par);
    R.Hint = TEXT("Place header in Public/VexKitNode/, cpp in Private/VexKitNode/");
    R.SetSuccess();
    return R;
}

void Register_NodeTemplate(FVexKitMCPServer& Server)
{
    REGISTER_MCP_TOOL(Server, vexkit_get_node_template, "Generate C++ template for implementing a new VexKit node", FVexKitMCP_GetNodeTemplateParams, FVexKitMCP_NodeTemplateResponse, Handle_GetNodeTemplate);
}
