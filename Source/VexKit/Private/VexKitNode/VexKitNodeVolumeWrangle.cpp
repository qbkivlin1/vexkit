#include "VexKitNode/VexKitNodeVolumeWrangle.h"
#include "VexKitFunctionInternal.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctions/VexKitFunctionRegistry.h"

extern TAutoConsoleVariable<int32> CVarVexKitUseNewFuncRegistry;

static uint32 GetVolumeWrangleFunctionLibraryHash()
{
	uint32 H = UVexKitScriptSubsystem::GetNativeFunctionLibrary().Hash;
	int32 CV = CVarVexKitUseNewFuncRegistry.GetValueOnAnyThread();
	H = HashCombine(H, GetTypeHash(CV));
	if (CV > 0 && FVexFuncRegistry::Get().IsInitialized())
		for (auto& M : FVexFuncRegistry::Get().GetAll()) H = HashCombine(H, GetTypeHash(M.FuncTerm));
	return H;
}

bool UVexKitNodeVolumeWrangle::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	auto& Param = InNode.Parameter.GetMutable<FVexKitNodeVolumeWrangleParameter>();
	if (Param.Assembly.bHasCompileError) return false;
	if (Param.Assembly.NativeFunctionHash != GetVolumeWrangleFunctionLibraryHash())
		OnParameterChanged(FPropertyChangedEvent(nullptr), InNode);
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	
	// 解析写入模式
	bool bWriteAll = Param.VolumesToWriteTo.IsEmpty() || Param.VolumesToWriteTo == TEXT("*");
	TArray<FString> WritePatterns;
	if (!bWriteAll) Param.VolumesToWriteTo.ParseIntoArray(WritePatterns, TEXT(" "), true);
	
	auto ShouldWriteVolume = [&](const FString& VName) -> bool
	{
		if (bWriteAll) return true;
		for (const FString& Pat : WritePatterns)
			if (VName.MatchesWildcard(Pat)) return true;
		return false;
	};
	
	// 收集Volume（仅收集需要写入的）
	struct FVolumeData { int64 PrimId; FString VolName; FVexKit_PrimVolume Vol; };
	TArray<FVolumeData> Volumes;
	
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem) != EVexKit_PrimitiveType::VOLUME) return;
		FString VolName = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem);
		
		// Group过滤
		if (!Param.Group.IsEmpty() && !VolName.MatchesWildcard(Param.Group)) return;
		
		// 写入过滤
		if (!ShouldWriteVolume(VolName)) return;
		
		FVolumeData Data;
		Data.PrimId = VCI.SourceElem;
		Data.VolName = VolName;
		Data.Vol = GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem);
		Volumes.Add(Data);
	});
	Ctx.Reset();
	
	if (Volumes.IsEmpty())
	{
		InNode.Log += TEXT("Warning: No volumes found\n");
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}
	
	// 对每个Volume执行VEX
	for (FVolumeData& VD : Volumes)
	{
		// 通过VolumeWrangle执行VEX
		VD.Vol.VolumeWrangle([&](FVexKit_VexContextInstance& VCI)
		{
			UVexKitScriptSubsystem::FInterpreter Interp(&Param.Assembly, &VCI);
			Interp.Run();
		}, true, &Param.Assembly.GlobalVariables, &Param.ChannelVariables);
	}
	
	// 写回所有Volume
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (FVolumeData& VD : Volumes)
			SetPrimBody(VCI, VD.PrimId, VD.Vol);
	});
	Ctx.Commit();
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}

bool UVexKitNodeVolumeWrangle::OnParameterChanged(const FPropertyChangedEvent& InEvent, FVexKitDataNode& InNode)
{
	Super::OnParameterChanged(InEvent, InNode);
	
	auto& Param = InNode.Parameter.GetMutable<FVexKitNodeVolumeWrangleParameter>();
	Param.Assembly = FVexKit_Assembly();
	
	UVexKitScriptSubsystem::FReporter Reporter;
	UVexKitScriptSubsystem::FScanner Scanner(Param.VexExpression, &Reporter);
	Scanner.Scan();
	if (Reporter.bHasCompileError) { Param.Assembly.bHasCompileError = true; InNode.LogParameterChanged = Reporter.Log; return false; }
	
	UVexKitScriptSubsystem::FParser Parser(Scanner.Tokens, &Reporter);
	Parser.Parse();
	if (Reporter.bHasCompileError) { Param.Assembly.bHasCompileError = true; InNode.LogParameterChanged = Reporter.Log; return false; }
	
	UVexKitScriptSubsystem::FResolver Resolver(Scanner.Tokens, Parser.Stmts, &Reporter, &Param.Assembly);
	Resolver.Resolve();
	if (Reporter.bHasCompileError) { Param.Assembly.bHasCompileError = true; InNode.LogParameterChanged = Reporter.Log; return false; }
	
	Param.Assembly.ChannelVariables = Parser.ChannelVariables;
	Param.Assembly.bHasCompileError = false;
	Param.Assembly.NativeFunctionHash = GetVolumeWrangleFunctionLibraryHash();
	InNode.LogParameterChanged.Reset();
	
	FVexKit_ChannelVariables NewVars = Parser.ChannelVariables;
	NewVars.Update(Param.ChannelVariables);
	Param.ChannelVariables = NewVars;
	return true;
}
