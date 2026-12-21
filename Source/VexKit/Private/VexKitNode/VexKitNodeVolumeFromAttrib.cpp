#include "VexKitNode/VexKitNodeVolumeFromAttrib.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeVolumeFromAttrib::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeFromAttribParameter>();
	
	if (InNode.GeoInput.Inputs.Num() < 2)
	{
		InNode.Log += TEXT("Error: Volume From Attrib requires two inputs (Volume + Points)\n");
		return false;
	}
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	
	// 收集点位置和属性值
	TArray<FVector> PointPositions;
	TArray<double> PointValues;
	bool bHasAttrib = !Param.Attribute.IsEmpty();
	
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		if (!Param.PointGroup.IsEmpty() && GetPointGroup(VCI, Param.PointGroup, VCI.SourceElem, 1) == 0) return;
		PointPositions.Add(GetP(VCI, VCI.SourceElem, 1));
		PointValues.Add(bHasAttrib ? GetAttrib<double>(VCI, EVexKit_AttribOwner::POINT, Param.Attribute, VCI.SourceElem) : 1.0);
	});
	Ctx.Reset();
	
	if (PointPositions.IsEmpty())
	{
		InNode.Log += TEXT("Warning: No points found in second input\n");
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}
	
	// 收集Volume PrimId和PrimBody
	TArray<TPair<int64, FVexKit_PrimVolume>> VolumePrims;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem) != EVexKit_PrimitiveType::VOLUME) return;
		FString VolName = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem);
		if (Param.VolumeGroup.IsEmpty() || VolName.Contains(Param.VolumeGroup))
			VolumePrims.Add(TPair<int64, FVexKit_PrimVolume>(VCI.SourceElem, GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem)));
	});
	Ctx.Reset();
	
	if (VolumePrims.IsEmpty())
	{
		InNode.Log += TEXT("Warning: No volumes found in first input\n");
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}
	
	// 对每个Volume执行属性转换
	for (auto& [PrimId, Vol] : VolumePrims)
	{
		const FUintVector& Res = Vol.GetResolution();
		double VoxelSize = Vol.GetVoxelSize();
		FVector HalfSize(Res.X * VoxelSize * 0.5, Res.Y * VoxelSize * 0.5, Res.Z * VoxelSize * 0.5);
		double VoxelVolume = VoxelSize * VoxelSize * VoxelSize;
		double VoxelVolumeInv = 1.0 / VoxelVolume;
		int32 BandwidthCells = FMath::CeilToInt(Param.Bandwidth);
		
		// 预计算每个体素的贡献值和权重
		TMap<int64, double> VoxelValues;
		TMap<int64, double> VoxelWeights;
		
		for (int32 PtIdx = 0; PtIdx < PointPositions.Num(); PtIdx++)
		{
			const FVector& Pt = PointPositions[PtIdx];
			double Val = PointValues[PtIdx] * Param.SourceScale;
			if (Param.bScaleByVoxelVolume) Val *= VoxelVolumeInv;
			
			// 转换到体素空间
			FVector LocalPt = Pt + HalfSize;
			FVector VoxelPt = LocalPt / VoxelSize;
			
			if (Param.bAccumulated)
			{
				// 累加模式: 三线性插值分配到最近8个体素
				int32 X0 = FMath::FloorToInt(VoxelPt.X - 0.5);
				int32 Y0 = FMath::FloorToInt(VoxelPt.Y - 0.5);
				int32 Z0 = FMath::FloorToInt(VoxelPt.Z - 0.5);
				double FX = VoxelPt.X - 0.5 - X0;
				double FY = VoxelPt.Y - 0.5 - Y0;
				double FZ = VoxelPt.Z - 0.5 - Z0;
				
				for (int32 DZ = 0; DZ <= 1; DZ++)
					for (int32 DY = 0; DY <= 1; DY++)
						for (int32 DX = 0; DX <= 1; DX++)
						{
							int32 VX = X0 + DX, VY = Y0 + DY, VZ = Z0 + DZ;
							if (VX < 0 || VX >= (int32)Res.X || VY < 0 || VY >= (int32)Res.Y || VZ < 0 || VZ >= (int32)Res.Z) continue;
							
							double WX = DX ? FX : (1.0 - FX);
							double WY = DY ? FY : (1.0 - FY);
							double WZ = DZ ? FZ : (1.0 - FZ);
							double Weight = WX * WY * WZ;
							
							int64 LinearIdx = VX + VY * Res.X + VZ * Res.X * Res.Y;
							VoxelValues.FindOrAdd(LinearIdx) += Val * Weight;
							VoxelWeights.FindOrAdd(LinearIdx) += Weight;
						}
			}
			else
			{
				// 非累加模式: 带宽范围内的体素
				int32 CX = FMath::FloorToInt(VoxelPt.X);
				int32 CY = FMath::FloorToInt(VoxelPt.Y);
				int32 CZ = FMath::FloorToInt(VoxelPt.Z);
				
				for (int32 DZ = -BandwidthCells; DZ <= BandwidthCells; DZ++)
					for (int32 DY = -BandwidthCells; DY <= BandwidthCells; DY++)
						for (int32 DX = -BandwidthCells; DX <= BandwidthCells; DX++)
						{
							int32 VX = CX + DX, VY = CY + DY, VZ = CZ + DZ;
							if (VX < 0 || VX >= (int32)Res.X || VY < 0 || VY >= (int32)Res.Y || VZ < 0 || VZ >= (int32)Res.Z) continue;
							
							FVector VoxelCenter(VX + 0.5, VY + 0.5, VZ + 0.5);
							double Dist = (VoxelCenter - VoxelPt).Size();
							if (Dist > Param.Bandwidth) continue;
							
							double Weight = 1.0 - (Dist / FMath::Max(Param.Bandwidth, 0.001));
							int64 LinearIdx = VX + VY * Res.X + VZ * Res.X * Res.Y;
							VoxelValues.FindOrAdd(LinearIdx) += Val * Weight;
							VoxelWeights.FindOrAdd(LinearIdx) += Weight;
						}
			}
		}
		
		// 外推: 填充空洞
		if (Param.bExtrapolated && Param.MaxExtrapCells > 0)
		{
			TSet<int64> FilledVoxels;
			for (auto& Pair : VoxelValues) FilledVoxels.Add(Pair.Key);
			
			for (int32 Iter = 0; Iter < Param.MaxExtrapCells; Iter++)
			{
				TMap<int64, double> NewValues;
				for (uint32 Z = 0; Z < Res.Z; Z++)
					for (uint32 Y = 0; Y < Res.Y; Y++)
						for (uint32 X = 0; X < Res.X; X++)
						{
							int64 Idx = X + Y * Res.X + Z * Res.X * Res.Y;
							if (FilledVoxels.Contains(Idx)) continue;
							
							// 检查6邻居
							double Sum = 0; int32 Count = 0;
							auto Check = [&](int32 NX, int32 NY, int32 NZ)
							{
								if (NX < 0 || NX >= (int32)Res.X || NY < 0 || NY >= (int32)Res.Y || NZ < 0 || NZ >= (int32)Res.Z) return;
								int64 NIdx = NX + NY * Res.X + NZ * Res.X * Res.Y;
								if (FilledVoxels.Contains(NIdx)) { Sum += VoxelValues[NIdx]; Count++; }
							};
							Check(X-1, Y, Z); Check(X+1, Y, Z);
							Check(X, Y-1, Z); Check(X, Y+1, Z);
							Check(X, Y, Z-1); Check(X, Y, Z+1);
							
							if (Count > 0) NewValues.Add(Idx, Sum / Count);
						}
				
				for (auto& Pair : NewValues)
				{
					VoxelValues.Add(Pair.Key, Pair.Value);
					VoxelWeights.Add(Pair.Key, 1.0);
					FilledVoxels.Add(Pair.Key);
				}
			}
		}
		
		// 通过VolumeWrangle应用值
		Vol.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
		{
			int64 Idx = VolVCI.SourceElem;
			double A = GetAttrib<double>(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem);
			double B = 0.0;
			
			if (VoxelValues.Contains(Idx))
			{
				B = VoxelValues[Idx];
				double W = VoxelWeights[Idx];
				if (W > 0.0 && !Param.bAccumulated) B /= W; // 归一化(非累加模式)
			}
			
			double D = A;
			switch (Param.Calculation)
			{
			case EVexKit_VolumeFromAttribCalc::Copy:     D = B; break;
			case EVexKit_VolumeFromAttribCalc::Add:      D = A + B; break;
			case EVexKit_VolumeFromAttribCalc::Subtract: D = A - B; break;
			case EVexKit_VolumeFromAttribCalc::Multiply: D = A * B; break;
			case EVexKit_VolumeFromAttribCalc::Maximum:  D = FMath::Max(A, B); break;
			case EVexKit_VolumeFromAttribCalc::Minimum:  D = FMath::Min(A, B); break;
			}
			
			SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, D);
		});
		
		// 写回PrimBody
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { SetPrimBody<FVexKit_PrimVolume>(VCI, PrimId, Vol); });
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
