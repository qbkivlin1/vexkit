#include "VexKitNode/VexKitNodeVolumeSplice.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeVolumeSplice::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeSpliceParameter>();
	
	if (InNode.GeoInput.Inputs.Num() < 2)
	{
		InNode.Log += TEXT("Error: Volume Splice requires two inputs\n");
		return false;
	}
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	
	// 收集目标Volume（第一输入）
	TMap<FString, TPair<int64, FVexKit_PrimVolume>> DstVolumes;
	TMap<FString, FVector> DstCenters;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem, 0) != EVexKit_PrimitiveType::VOLUME) return;
		FString VolName = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem, 0);
		if (Param.DestinationGroup.IsEmpty() || VolName.Contains(Param.DestinationGroup))
		{
			DstVolumes.Add(VolName, TPair<int64, FVexKit_PrimVolume>(VCI.SourceElem, GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem, 0)));
			TArray<int64> PrimPts = GetPrimPoints(VCI, VCI.SourceElem, 0);
			DstCenters.Add(VolName, PrimPts.Num() > 0 ? GetP(VCI, PrimPts[0], 0) : FVector::ZeroVector);
		}
	});
	Ctx.Reset();
	
	// 收集源Volume（第二输入）
	TMap<FString, FVexKit_PrimVolume> SrcVolumes;
	TMap<FString, FVector> SrcCenters;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem, 1) != EVexKit_PrimitiveType::VOLUME) return;
		FString VolName = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem, 1);
		if (Param.SourceGroup.IsEmpty() || VolName.Contains(Param.SourceGroup))
		{
			SrcVolumes.Add(VolName, GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem, 1));
			TArray<int64> PrimPts = GetPrimPoints(VCI, VCI.SourceElem, 1);
			SrcCenters.Add(VolName, PrimPts.Num() > 0 ? GetP(VCI, PrimPts[0], 1) : FVector::ZeroVector);
		}
	});
	Ctx.Reset();
	
	// 对每个源Volume进行拼接
	for (auto& [SrcName, SrcVol] : SrcVolumes)
	{
		FVector SrcCenter = SrcCenters[SrcName];
		const FUintVector& SrcRes = SrcVol.GetResolution();
		double SrcVoxelSize = SrcVol.GetVoxelSize();
		FVector SrcHalfSize(SrcRes.X * SrcVoxelSize * 0.5, SrcRes.Y * SrcVoxelSize * 0.5, SrcRes.Z * SrcVoxelSize * 0.5);
		
		TArray<double> SrcValues;
		SrcVol.GetDensity_Batch(SrcValues);
		
		// 查找匹配的目标Volume
		FString DstName = SrcName;
		if (!DstVolumes.Contains(DstName))
		{
			// 如果没有匹配的目标，创建一个新的
			if (Param.bAutoExpand)
			{
				FVexKit_PrimVolume NewVol;
				NewVol.SetResolution(SrcRes);
				NewVol.SetVoxelSize(SrcVoxelSize);
				
				NewVol.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
				{
					SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, SrcValues[VolVCI.SourceElem] * Param.BlendWeight);
				});
				
				Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
				{
					int64 PtId = AddPoint(VCI, SrcCenter);
					int64 NewPrimId = AddPrim(VCI, EVexKit_PrimitiveType::VOLUME, {PtId});
					SetPrimBody<FVexKit_PrimVolume>(VCI, NewPrimId, NewVol);
					SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), NewPrimId, DstName);
				});
				Ctx.Commit();
				Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
				Ctx.GeoInput.CopyInputsToOutputs();
			}
			continue;
		}
		
		auto& [DstPrimId, DstVol] = DstVolumes[DstName];
		FVector DstCenter = DstCenters[DstName];
		const FUintVector& DstRes = DstVol.GetResolution();
		double DstVoxelSize = DstVol.GetVoxelSize();
		FVector DstHalfSize(DstRes.X * DstVoxelSize * 0.5, DstRes.Y * DstVoxelSize * 0.5, DstRes.Z * DstVoxelSize * 0.5);
		
		// 采样源Volume
		auto SampleSrc = [&](const FVector& WorldPos) -> double
		{
			FVector LocalPos = WorldPos - SrcCenter + SrcHalfSize;
			FVector VoxelPos = LocalPos / SrcVoxelSize;
			
			int32 X = FMath::FloorToInt(VoxelPos.X);
			int32 Y = FMath::FloorToInt(VoxelPos.Y);
			int32 Z = FMath::FloorToInt(VoxelPos.Z);
			
			if (X < 0 || X >= (int32)SrcRes.X || Y < 0 || Y >= (int32)SrcRes.Y || Z < 0 || Z >= (int32)SrcRes.Z)
				return 0.0;
			
			return SrcValues[X + Y * SrcRes.X + Z * SrcRes.X * SrcRes.Y];
		};
		
		// 对目标Volume执行拼接
		DstVol.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
		{
			int64 Idx = VolVCI.SourceElem;
			uint32 X = Idx % DstRes.X;
			uint32 Y = (Idx / DstRes.X) % DstRes.Y;
			uint32 Z = Idx / (DstRes.X * DstRes.Y);
			
			FVector WorldPos = DstCenter + FVector(
				X * DstVoxelSize - DstHalfSize.X + DstVoxelSize * 0.5,
				Y * DstVoxelSize - DstHalfSize.Y + DstVoxelSize * 0.5,
				Z * DstVoxelSize - DstHalfSize.Z + DstVoxelSize * 0.5);
			
			double SrcVal = SampleSrc(WorldPos) * Param.BlendWeight;
			double DstVal = GetAttrib<double>(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem);
			double Result = DstVal;
			
			switch (Param.BlendMode)
			{
			case EVexKit_VolumeSpliceBlend::Replace: Result = (FMath::Abs(SrcVal) > SMALL_NUMBER) ? SrcVal : DstVal; break;
			case EVexKit_VolumeSpliceBlend::Max: Result = FMath::Max(DstVal, SrcVal); break;
			case EVexKit_VolumeSpliceBlend::Min: Result = FMath::Min(DstVal, SrcVal); break;
			case EVexKit_VolumeSpliceBlend::Add: Result = DstVal + SrcVal; break;
			case EVexKit_VolumeSpliceBlend::Average: Result = (DstVal + SrcVal) * 0.5; break;
			}
			
			SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, Result);
		});
		
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { SetPrimBody<FVexKit_PrimVolume>(VCI, DstPrimId, DstVol); });
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
