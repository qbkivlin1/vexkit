#include "VexKitNode/VexKitNodeVolumeCombine.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeVolumeCombine::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeCombineParameter>();
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	
	// 查找源Volume和目标Volume的PrimId和PrimBody
	int64 SrcPrimId = -1, DstPrimId = -1;
	FVexKit_PrimVolume SrcVol, DstVol;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem) != EVexKit_PrimitiveType::VOLUME) return;
		FString VolName = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem);
		if (VolName == Param.Source) { SrcPrimId = VCI.SourceElem; SrcVol = GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem); }
		if (VolName == Param.Destination) { DstPrimId = VCI.SourceElem; DstVol = GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem); }
	});
	Ctx.Reset();
	
	if (SrcPrimId < 0)
	{
		InNode.Log += FString::Printf(TEXT("Warning: Source volume '%s' not found\n"), *Param.Source);
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}
	if (DstPrimId < 0) { DstPrimId = SrcPrimId; DstVol = SrcVol; }
	
	const FUintVector& Res = DstVol.GetResolution();
	
	// 读取源Volume值
	TArray<double> SrcValues;
	SrcVol.GetDensity_Batch(SrcValues);
	
	// 对目标Volume执行组合操作
	DstVol.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
	{
		int64 Idx = VolVCI.SourceElem;
		double SrcVal = (Idx < SrcValues.Num()) ? SrcValues[Idx] : 0.0;
		
		// 应用调整
		if (Param.Adjust >= EVexKit_VolumeCombineAdjust::Scale) SrcVal *= Param.Scale;
		if (Param.Adjust >= EVexKit_VolumeCombineAdjust::ScaleAdd) SrcVal += Param.Add;
		if (Param.Adjust >= EVexKit_VolumeCombineAdjust::ScaleAddProcess)
		{
			switch (Param.Process)
			{
			case EVexKit_VolumeCombineProcess::Reciprocal: SrcVal = FMath::IsNearlyZero(SrcVal) ? 0.0 : 1.0 / SrcVal; break;
			case EVexKit_VolumeCombineProcess::Clamp01: SrcVal = FMath::Clamp(SrcVal, 0.0, 1.0); break;
			case EVexKit_VolumeCombineProcess::ComplementClamp01: SrcVal = FMath::Clamp(1.0 - SrcVal, 0.0, 1.0); break;
			case EVexKit_VolumeCombineProcess::Threshold05: SrcVal = SrcVal > 0.5 ? 1.0 : 0.0; break;
			default: break;
			}
		}
		
		double DstVal = GetAttrib<double>(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem);
		double Result = DstVal;
		
		switch (Param.Operation)
		{
		case EVexKit_VolumeCombineOp::Copy: Result = SrcVal; break;
		case EVexKit_VolumeCombineOp::Add: Result = DstVal + SrcVal; break;
		case EVexKit_VolumeCombineOp::Subtract: Result = DstVal - SrcVal; break;
		case EVexKit_VolumeCombineOp::Multiply: Result = DstVal * SrcVal; break;
		case EVexKit_VolumeCombineOp::Divide: Result = FMath::IsNearlyZero(SrcVal) ? DstVal : DstVal / SrcVal; break;
		case EVexKit_VolumeCombineOp::Maximum: Result = FMath::Max(DstVal, SrcVal); break;
		case EVexKit_VolumeCombineOp::Minimum: Result = FMath::Min(DstVal, SrcVal); break;
		}
		
		Result = FMath::Lerp(DstVal, Result, FMath::Clamp(Param.Blend, 0.0, 1.0));
		Result *= Param.OverallScale;
		if (Param.bDoThreshold) Result = Result > Param.Threshold ? Param.ClampMaxValue : Param.ClampMinValue;
		if (Param.bClampMin) Result = FMath::Max(Result, Param.ClampMinValue);
		if (Param.bClampMax) Result = FMath::Min(Result, Param.ClampMaxValue);
		
		SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, Result);
	});
	
	// 写回PrimBody
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { SetPrimBody<FVexKit_PrimVolume>(VCI, DstPrimId, DstVol); });
	Ctx.Commit();
	
	// 删除源Volume（如果需要）
	if (Param.bDeleteSourceVolumes && SrcPrimId != DstPrimId)
	{
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { RemovePrim(VCI, SrcPrimId, true); });
		Ctx.Commit();
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
