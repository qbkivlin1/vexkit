#include "VexKitNode/VexKitNodeVolumeCompress.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeVolumeCompress::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeCompressParameter>();
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	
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
	
	for (int32 VolIdx = 0; VolIdx < VolumePrims.Num(); VolIdx++)
	{
		auto& [PrimId, Vol] = VolumePrims[VolIdx];
		const FString& VolName = VolumeNames[VolIdx];
		const FUintVector& Res = Vol.GetResolution();
		double VoxelSize = Vol.GetVoxelSize();
		
		TArray<double> Values;
		Vol.GetDensity_Batch(Values);
		
		// 应用阈值和量化
		for (double& V : Values)
		{
			double TestVal = Param.bUseAbsoluteValue ? FMath::Abs(V) : V;
			if (TestVal < Param.Threshold) V = 0.0;
			else if (Param.bQuantize)
				V = FMath::RoundToDouble(V / Param.QuantizationStep) * Param.QuantizationStep;
		}
		
		if (Param.bTrimBounds)
		{
			// 找到非零边界
			FIntVector MinBound(Res.X, Res.Y, Res.Z), MaxBound(-1, -1, -1);
			for (uint32 Z = 0; Z < Res.Z; Z++)
				for (uint32 Y = 0; Y < Res.Y; Y++)
					for (uint32 X = 0; X < Res.X; X++)
					{
						double V = Values[X + Y * Res.X + Z * Res.X * Res.Y];
						if (FMath::Abs(V) > SMALL_NUMBER)
						{
							MinBound.X = FMath::Min(MinBound.X, (int32)X);
							MinBound.Y = FMath::Min(MinBound.Y, (int32)Y);
							MinBound.Z = FMath::Min(MinBound.Z, (int32)Z);
							MaxBound.X = FMath::Max(MaxBound.X, (int32)X);
							MaxBound.Y = FMath::Max(MaxBound.Y, (int32)Y);
							MaxBound.Z = FMath::Max(MaxBound.Z, (int32)Z);
						}
					}
			
			if (MaxBound.X >= 0)
			{
				// 添加padding
				MinBound.X = FMath::Max(0, MinBound.X - Param.BoundsPadding);
				MinBound.Y = FMath::Max(0, MinBound.Y - Param.BoundsPadding);
				MinBound.Z = FMath::Max(0, MinBound.Z - Param.BoundsPadding);
				MaxBound.X = FMath::Min((int32)Res.X - 1, MaxBound.X + Param.BoundsPadding);
				MaxBound.Y = FMath::Min((int32)Res.Y - 1, MaxBound.Y + Param.BoundsPadding);
				MaxBound.Z = FMath::Min((int32)Res.Z - 1, MaxBound.Z + Param.BoundsPadding);
				
				FUintVector NewRes(MaxBound.X - MinBound.X + 1, MaxBound.Y - MinBound.Y + 1, MaxBound.Z - MinBound.Z + 1);
				
				if (NewRes.X < Res.X || NewRes.Y < Res.Y || NewRes.Z < Res.Z)
				{
					// 创建新的裁剪后Volume
					FVexKit_PrimVolume NewVol;
					NewVol.SetResolution(NewRes);
					NewVol.SetVoxelSize(VoxelSize);
					
					TArray<double> NewValues;
					NewValues.SetNum(NewRes.X * NewRes.Y * NewRes.Z);
					for (uint32 NZ = 0; NZ < NewRes.Z; NZ++)
						for (uint32 NY = 0; NY < NewRes.Y; NY++)
							for (uint32 NX = 0; NX < NewRes.X; NX++)
							{
								uint32 OX = NX + MinBound.X, OY = NY + MinBound.Y, OZ = NZ + MinBound.Z;
								NewValues[NX + NY * NewRes.X + NZ * NewRes.X * NewRes.Y] = Values[OX + OY * Res.X + OZ * Res.X * Res.Y];
							}
					
					NewVol.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
					{
						SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, NewValues[VolVCI.SourceElem]);
					});
					
					// 计算新的center位置
					FVector OldHalfSize(Res.X * VoxelSize * 0.5, Res.Y * VoxelSize * 0.5, Res.Z * VoxelSize * 0.5);
					FVector NewHalfSize(NewRes.X * VoxelSize * 0.5, NewRes.Y * VoxelSize * 0.5, NewRes.Z * VoxelSize * 0.5);
					FVector Offset = FVector(MinBound.X, MinBound.Y, MinBound.Z) * VoxelSize;
					
					FVector OldCenter = FVector::ZeroVector;
					Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
					{
						if (VCI.SourceElem != PrimId) return;
						TArray<int64> PrimPts = GetPrimPoints(VCI, PrimId);
						if (PrimPts.Num() > 0) OldCenter = GetP(VCI, PrimPts[0]);
					});
					Ctx.Reset();
					
					FVector NewCenter = OldCenter - OldHalfSize + Offset + NewHalfSize;
					
					// 删除旧Volume，创建新Volume
					Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
					{
						RemovePrim(VCI, PrimId, true);
						int64 NewPtId = AddPoint(VCI, NewCenter);
						int64 NewPrimId = AddPrim(VCI, EVexKit_PrimitiveType::VOLUME, {NewPtId});
						SetPrimBody<FVexKit_PrimVolume>(VCI, NewPrimId, NewVol);
						SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), NewPrimId, VolName);
					});
					Ctx.Commit();
					Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
					Ctx.GeoInput.CopyInputsToOutputs();
					continue;
				}
			}
		}
		
		// 不裁剪边界，直接写回处理后的值
		Vol.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
		{
			SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, Values[VolVCI.SourceElem]);
		});
		
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { SetPrimBody<FVexKit_PrimVolume>(VCI, PrimId, Vol); });
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
