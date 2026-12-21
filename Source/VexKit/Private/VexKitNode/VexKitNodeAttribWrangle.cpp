#include "VexKitNode\VexKitNodeAttribWrangle.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitAsset.h"
#include "VexKitFunctions/VexKitFunctionRegistry.h"
#include "StructUtils/InstancedStruct.h"

extern TAutoConsoleVariable<int32> CVarVexKitUseNewFuncRegistry;

// CVar 用于 VEX 字节码反汇编输出
static TAutoConsoleVariable<int32> CVarVexKitDisasm(
    TEXT("VexKit.Disasm"),
    0,
    TEXT("0 = Disabled\n")
    TEXT("1 = Log disassembly after VEX compilation"),
    ECVF_Default
);

// 计算当前函数库的 hash，包含 CVar 状态
static uint32 GetCurrentFunctionLibraryHash()
{
	uint32 H = UVexKitScriptSubsystem::GetNativeFunctionLibrary().Hash;
	int32 CV = CVarVexKitUseNewFuncRegistry.GetValueOnAnyThread();
	H = HashCombine(H, GetTypeHash(CV));
	if (CV > 0 && FVexFuncRegistry::Get().IsInitialized()) {
		for (auto& M : FVexFuncRegistry::Get().GetAll()) H = HashCombine(H, GetTypeHash(M.FuncTerm));
	}
	return H;
}

bool UVexKitNodeAttributeWrangle::Cook(FVexKitDataNode& InNode)
{
	auto& Param = InNode.Parameter.GetMutable<FVexKitNodeAttribWrangleParameter>();
	if (Param.Assembly.bHasCompileError) return false;
	if (Param.Assembly.NativeFunctionHash != GetCurrentFunctionLibraryHash())
		OnParameterChanged(FPropertyChangedEvent(nullptr), InNode);

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.LocalVarTypes = Param.Assembly.GlobalVariables;
	Ctx.ChannelVariables = Param.ChannelVariables;
	Ctx.GroupPatternDatas = Patterns;

	// 获取调试状态
	FVexDebugState* DebugState = nullptr;
	if (InNode.OwnerAsset.IsValid() && InNode.OwnerAsset->DebugState.IsValid())
	{
		DebugState = InNode.OwnerAsset->DebugState.Get();
	}

	// 获取总元素数
	const EVexKit_AttribOwner RunOver = static_cast<EVexKit_AttribOwner>(Param.RunOver);
	const int64 TotalElements = Ctx.GeoInput.Inputs.IsEmpty() ? 0 : Ctx.GeoInput.Inputs[0].GetNumElem(RunOver);

	Ctx.Wrangle(RunOver, [&](FVexKit_VexContextInstance& VCI) mutable
	{
		UVexKitScriptSubsystem::FInterpreter Interp(&Param.Assembly, &VCI);
		// 设置调试上下文
		if (DebugState)
		{
			Interp.SetDebugContext(DebugState, InNode.Guid, VCI.SourceElem, TotalElements);
		}
		Interp.Run();
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}

bool UVexKitNodeAttributeWrangle::OnParameterChanged(const FPropertyChangedEvent& InEvent, FVexKitDataNode& InNode)
{
	Super::OnParameterChanged(InEvent, InNode);
	// if (InEvent.GetPropertyName() != GET_MEMBER_NAME_CHECKED(FVexKitNodeAttribWrangleParameter, VexExpression)) return false;

	auto& Param = InNode.Parameter.GetMutable<FVexKitNodeAttribWrangleParameter>();
	Param.Assembly = FVexKit_Assembly();

	UVexKitScriptSubsystem::FReporter Reporter;
	UVexKitScriptSubsystem::FScanner Scanner(Param.VexExpression, &Reporter);
	Scanner.Scan();
	Scanner.DebugTokens();  // 打印所有 Token
	if (Reporter.bHasCompileError) { Param.Assembly.bHasCompileError = true; InNode.LogParameterChanged = Reporter.Log; return false; }

	UVexKitScriptSubsystem::FParser Parser(Scanner.Tokens, &Reporter);
	Parser.Parse();
	if (Reporter.bHasCompileError) { Param.Assembly.bHasCompileError = true; InNode.LogParameterChanged = Reporter.Log; return false; }

	UVexKitScriptSubsystem::FResolver Resolver(Scanner.Tokens, Parser.Stmts, &Reporter, &Param.Assembly);
	Resolver.Resolve();
	if (Reporter.bHasCompileError) { Param.Assembly.bHasCompileError = true; InNode.LogParameterChanged = Reporter.Log; return false; }

	Param.Assembly.ChannelVariables = Parser.ChannelVariables;
	Param.Assembly.bHasCompileError = false;
	Param.Assembly.NativeFunctionHash = GetCurrentFunctionLibraryHash();
	InNode.LogParameterChanged.Reset();

	// 输出反汇编
	if (CVarVexKitDisasm.GetValueOnAnyThread() > 0)
	{
		FString Disasm = UVexKitScriptSubsystem::Disassemble(Param.Assembly);
		UE_LOG(LogTemp, Log, TEXT("=== VEX Disassembly ===\n%s"), *Disasm);
	}

	FVexKit_ChannelVariables NewVars = Parser.ChannelVariables;
	NewVars.Update(Param.ChannelVariables);
	Param.ChannelVariables = NewVars;
	return true;
}
