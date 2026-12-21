#include "VexKitNode/VexKitNodeVolumeResample.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeVolumeResample::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeResampleParameter>();
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	
	// 收集Volume信息（包含PrimBody）
	struct FVolumeInfo { FString Name; int64 PrimId; FVexKit_PrimVolume Vol; TArray<double> Values; };
	TArray<FVolumeInfo> Volumes;
	
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem) != EVexKit_PrimitiveType::VOLUME) return;
		FString VolName = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem);
		if (!Param.SourceGroup.IsEmpty() && !VolName.Contains(Param.SourceGroup)) return;
		
		FVolumeInfo Info;
		Info.Name = VolName;
		Info.PrimId = VCI.SourceElem;
		Info.Vol = GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem);
		Volumes.Add(Info);
	});
	Ctx.Reset();
	
	// 获取每个Volume的数据
	for (FVolumeInfo& Info : Volumes)
		Info.Vol.GetDensity_Batch(Info.Values);
	
	// 删除旧Volume并创建新的
	for (const FVolumeInfo& OldInfo : Volumes)
	{
		const FUintVector& OldRes = OldInfo.Vol.GetResolution();
		double OldVoxelSize = const_cast<FVexKit_PrimVolume&>(OldInfo.Vol).GetVoxelSize();
		FVector TotalSize(OldRes.X * OldVoxelSize, OldRes.Y * OldVoxelSize, OldRes.Z * OldVoxelSize);
		
		// 计算新分辨率
		FUintVector NewRes = OldRes;
		double NewVoxelSize = OldVoxelSize;
		switch (Param.Mode)
		{
		case EVexKit_VolumeResampleMode::ByScale:
			NewRes = FUintVector(FMath::Max(1u, static_cast<uint32>(OldRes.X * Param.ResolutionScale)),
				FMath::Max(1u, static_cast<uint32>(OldRes.Y * Param.ResolutionScale)),
				FMath::Max(1u, static_cast<uint32>(OldRes.Z * Param.ResolutionScale)));
			NewVoxelSize = TotalSize.X / NewRes.X;
			break;
		case EVexKit_VolumeResampleMode::ByDivisions:
			NewRes = FUintVector(Param.SamplingDivs.X, Param.SamplingDivs.Y, Param.SamplingDivs.Z);
			NewVoxelSize = TotalSize.X / NewRes.X;
			break;
		case EVexKit_VolumeResampleMode::ByVoxelSize:
			NewVoxelSize = Param.NewVoxelSize;
			NewRes = FUintVector(FMath::Max(1u, static_cast<uint32>(TotalSize.X / NewVoxelSize)),
				FMath::Max(1u, static_cast<uint32>(TotalSize.Y / NewVoxelSize)),
				FMath::Max(1u, static_cast<uint32>(TotalSize.Z / NewVoxelSize)));
			break;
		}
		
		// 删除旧Volume
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { RemovePrim(VCI, OldInfo.PrimId, true); });
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		
		// 创建新Volume
		FVexKit_PrimVolume NewVol;
		NewVol.SetResolution(NewRes);
		NewVol.SetVoxelSize(NewVoxelSize);
		
		// 通过VolumeWrangle采样旧Volume
		NewVol.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
		{
			int64 Idx = VolVCI.SourceElem;
			uint32 X = Idx % NewRes.X, Y = (Idx / NewRes.X) % NewRes.Y, Z = Idx / (NewRes.X * NewRes.Y);
			FVector NormPos((X + 0.5) / NewRes.X, (Y + 0.5) / NewRes.Y, (Z + 0.5) / NewRes.Z);
			
			// 三线性插值采样旧Volume
			FVector OldIdx(NormPos.X * (OldRes.X - 1), NormPos.Y * (OldRes.Y - 1), NormPos.Z * (OldRes.Z - 1));
			int32 X0 = FMath::Clamp(FMath::FloorToInt(OldIdx.X), 0, (int32)OldRes.X - 1);
			int32 Y0 = FMath::Clamp(FMath::FloorToInt(OldIdx.Y), 0, (int32)OldRes.Y - 1);
			int32 Z0 = FMath::Clamp(FMath::FloorToInt(OldIdx.Z), 0, (int32)OldRes.Z - 1);
			int32 X1 = FMath::Min(X0 + 1, (int32)OldRes.X - 1), Y1 = FMath::Min(Y0 + 1, (int32)OldRes.Y - 1), Z1 = FMath::Min(Z0 + 1, (int32)OldRes.Z - 1);
			double Xd = OldIdx.X - X0, Yd = OldIdx.Y - Y0, Zd = OldIdx.Z - Z0;
			
			auto GetVal = [&](int32 IX, int32 IY, int32 IZ) -> double {
				int32 I = IX + IY * OldRes.X + IZ * OldRes.X * OldRes.Y;
				return (I >= 0 && I < OldInfo.Values.Num()) ? OldInfo.Values[I] : 0.0;
			};
			
			double C00 = FMath::Lerp(GetVal(X0, Y0, Z0), GetVal(X1, Y0, Z0), Xd);
			double C01 = FMath::Lerp(GetVal(X0, Y0, Z1), GetVal(X1, Y0, Z1), Xd);
			double C10 = FMath::Lerp(GetVal(X0, Y1, Z0), GetVal(X1, Y1, Z0), Xd);
			double C11 = FMath::Lerp(GetVal(X0, Y1, Z1), GetVal(X1, Y1, Z1), Xd);
			double SampledVal = FMath::Lerp(FMath::Lerp(C00, C10, Yd), FMath::Lerp(C01, C11, Yd), Zd);
			
			SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, SampledVal);
		});
		
		// 添加新Volume Primitive
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			int64 NewPrimId = AddPrim(VCI, EVexKit_PrimitiveType::VOLUME, {});
			SetPrimBody<FVexKit_PrimVolume>(VCI, NewPrimId, NewVol);
			SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), NewPrimId, OldInfo.Name);
		});
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
