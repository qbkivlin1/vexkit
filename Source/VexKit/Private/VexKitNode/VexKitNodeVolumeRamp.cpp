#include "VexKitNode/VexKitNodeVolumeRamp.h"
#include "VexKitFunctionInternal.h"

namespace
{
	// 在ramp上采样标量值
	double SampleScalarRamp(const TArray<FVexKit_RampControlPoint>& Points, double T)
	{
		if (Points.Num() == 0) return T;
		if (Points.Num() == 1) return Points[0].Value;
		
		T = FMath::Clamp(T, 0.0, 1.0);
		
		// 找到T所在的区间
		int32 LowIdx = 0, HighIdx = Points.Num() - 1;
		for (int32 I = 0; I < Points.Num() - 1; I++)
		{
			if (T >= Points[I].Position && T <= Points[I + 1].Position)
			{
				LowIdx = I;
				HighIdx = I + 1;
				break;
			}
		}
		
		double Span = Points[HighIdx].Position - Points[LowIdx].Position;
		if (Span < SMALL_NUMBER) return Points[LowIdx].Value;
		
		double Alpha = (T - Points[LowIdx].Position) / Span;
		return FMath::Lerp(Points[LowIdx].Value, Points[HighIdx].Value, Alpha);
	}
	
	// 在ramp上采样颜色值
	FVector SampleColorRamp(const TArray<FVexKit_RampControlPoint>& Points, double T)
	{
		if (Points.Num() == 0) return FVector(T, T, T);
		if (Points.Num() == 1) return Points[0].Color;
		
		T = FMath::Clamp(T, 0.0, 1.0);
		
		int32 LowIdx = 0, HighIdx = Points.Num() - 1;
		for (int32 I = 0; I < Points.Num() - 1; I++)
		{
			if (T >= Points[I].Position && T <= Points[I + 1].Position)
			{
				LowIdx = I;
				HighIdx = I + 1;
				break;
			}
		}
		
		double Span = Points[HighIdx].Position - Points[LowIdx].Position;
		if (Span < SMALL_NUMBER) return Points[LowIdx].Color;
		
		double Alpha = (T - Points[LowIdx].Position) / Span;
		return FMath::Lerp(Points[LowIdx].Color, Points[HighIdx].Color, Alpha);
	}
}

bool UVexKitNodeVolumeRamp::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeRampParameter>();
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	
	// 排序ramp点
	TArray<FVexKit_RampControlPoint> SortedPoints = Param.RampPoints;
	SortedPoints.Sort([](const FVexKit_RampControlPoint& A, const FVexKit_RampControlPoint& B) { return A.Position < B.Position; });
	
	double SrcRange = Param.SourceMax - Param.SourceMin;
	double DstRange = Param.DestMax - Param.DestMin;
	
	// 收集Volume PrimId和PrimBody
	TArray<TPair<int64, FVexKit_PrimVolume>> VolumePrims;
	TArray<FString> VolumeNames;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem) != EVexKit_PrimitiveType::VOLUME) return;
		FString VolName = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem);
		if (Param.SourceGroup.IsEmpty() || VolName.Contains(Param.SourceGroup))
		{
			VolumePrims.Add(TPair<int64, FVexKit_PrimVolume>(VCI.SourceElem, GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem)));
			VolumeNames.Add(VolName);
		}
	});
	Ctx.Reset();
	
	// 对每个Volume执行ramp映射
	for (int32 VolIdx = 0; VolIdx < VolumePrims.Num(); VolIdx++)
	{
		auto& [PrimId, Vol] = VolumePrims[VolIdx];
		const FString& OrigName = VolumeNames[VolIdx];
		
		if (!Param.bUseColorRamp)
		{
			// 标量ramp
			Vol.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
			{
				double Val = GetAttrib<double>(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem);
				double Normalized = (SrcRange > SMALL_NUMBER) ? (Val - Param.SourceMin) / SrcRange : 0.0;
				double RampVal = SampleScalarRamp(SortedPoints, Normalized);
				double Result = Param.DestMin + RampVal * DstRange;
				SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, Result);
			});
			
			// 写回并更新名称
			Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
			{
				SetPrimBody<FVexKit_PrimVolume>(VCI, PrimId, Vol);
				if (!Param.NewName.IsEmpty())
					SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), PrimId, Param.NewName);
			});
			Ctx.Commit();
		}
		else
		{
			// 颜色ramp - 创建3个新Volume
			FVexKit_PrimVolume VolX = Vol, VolY = Vol, VolZ = Vol;
			TArray<double> OriginalValues;
			Vol.GetDensity_Batch(OriginalValues);
			
			// X分量
			VolX.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
			{
				double Val = OriginalValues[VolVCI.SourceElem];
				double Normalized = (SrcRange > SMALL_NUMBER) ? (Val - Param.SourceMin) / SrcRange : 0.0;
				FVector Color = SampleColorRamp(SortedPoints, Normalized);
				SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, Param.DestMin + Color.X * DstRange);
			});
			
			// Y分量
			VolY.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
			{
				double Val = OriginalValues[VolVCI.SourceElem];
				double Normalized = (SrcRange > SMALL_NUMBER) ? (Val - Param.SourceMin) / SrcRange : 0.0;
				FVector Color = SampleColorRamp(SortedPoints, Normalized);
				SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, Param.DestMin + Color.Y * DstRange);
			});
			
			// Z分量
			VolZ.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
			{
				double Val = OriginalValues[VolVCI.SourceElem];
				double Normalized = (SrcRange > SMALL_NUMBER) ? (Val - Param.SourceMin) / SrcRange : 0.0;
				FVector Color = SampleColorRamp(SortedPoints, Normalized);
				SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, Param.DestMin + Color.Z * DstRange);
			});
			
			// 获取center点
			FVector Center = FVector::ZeroVector;
			Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
			{
				if (VCI.SourceElem != PrimId) return;
				TArray<int64> PrimPts = GetPrimPoints(VCI, PrimId);
				if (PrimPts.Num() > 0) Center = GetP(VCI, PrimPts[0]);
			});
			Ctx.Reset();
			
			// 删除原Volume并创建3个新Volume
			FString BaseName = Param.NewName.IsEmpty() ? OrigName : Param.NewName;
			Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
			{
				RemovePrim(VCI, PrimId, true);
				
				int64 PtX = AddPoint(VCI, Center), PtY = AddPoint(VCI, Center), PtZ = AddPoint(VCI, Center);
				int64 PrimIdX = AddPrim(VCI, EVexKit_PrimitiveType::VOLUME, {PtX});
				int64 PrimIdY = AddPrim(VCI, EVexKit_PrimitiveType::VOLUME, {PtY});
				int64 PrimIdZ = AddPrim(VCI, EVexKit_PrimitiveType::VOLUME, {PtZ});
				
				SetPrimBody<FVexKit_PrimVolume>(VCI, PrimIdX, VolX);
				SetPrimBody<FVexKit_PrimVolume>(VCI, PrimIdY, VolY);
				SetPrimBody<FVexKit_PrimVolume>(VCI, PrimIdZ, VolZ);
				
				SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), PrimIdX, BaseName + TEXT(".x"));
				SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), PrimIdY, BaseName + TEXT(".y"));
				SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), PrimIdZ, BaseName + TEXT(".z"));
			});
			Ctx.Commit();
		}
		
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
