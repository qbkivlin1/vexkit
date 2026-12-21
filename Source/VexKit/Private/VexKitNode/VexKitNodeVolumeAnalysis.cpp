#include "VexKitNode/VexKitNodeVolumeAnalysis.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeVolumeAnalysis::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeAnalysisParameter>();
	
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
	
	bool bIsVectorOutput = (Param.AnalysisType == EVexKit_VolumeAnalysisType::Gradient);
	
	for (int32 VolIdx = 0; VolIdx < VolumePrims.Num(); VolIdx++)
	{
		auto& [PrimId, Vol] = VolumePrims[VolIdx];
		const FString& OrigName = VolumeNames[VolIdx];
		const FUintVector& Res = Vol.GetResolution();
		double VoxelSize = Vol.GetVoxelSize();
		double InvVoxelSize = 1.0 / VoxelSize;
		double InvVoxelSize2 = InvVoxelSize * InvVoxelSize;
		
		TArray<double> OriginalValues;
		Vol.GetDensity_Batch(OriginalValues);
		
		// 辅助函数：安全获取体素值
		auto GetVoxel = [&](int32 X, int32 Y, int32 Z) -> double
		{
			X = FMath::Clamp(X, 0, (int32)Res.X - 1);
			Y = FMath::Clamp(Y, 0, (int32)Res.Y - 1);
			Z = FMath::Clamp(Z, 0, (int32)Res.Z - 1);
			return OriginalValues[X + Y * Res.X + Z * Res.X * Res.Y];
		};
		
		if (bIsVectorOutput)
		{
			// 梯度输出 - 创建3个Volume
			FVexKit_PrimVolume VolX = Vol, VolY = Vol, VolZ = Vol;
			
			VolX.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
			{
				int64 Idx = VolVCI.SourceElem;
				int32 X = Idx % Res.X, Y = (Idx / Res.X) % Res.Y, Z = Idx / (Res.X * Res.Y);
				double GradX = (GetVoxel(X + 1, Y, Z) - GetVoxel(X - 1, Y, Z)) * 0.5 * InvVoxelSize;
				SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, GradX);
			});
			
			VolY.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
			{
				int64 Idx = VolVCI.SourceElem;
				int32 X = Idx % Res.X, Y = (Idx / Res.X) % Res.Y, Z = Idx / (Res.X * Res.Y);
				double GradY = (GetVoxel(X, Y + 1, Z) - GetVoxel(X, Y - 1, Z)) * 0.5 * InvVoxelSize;
				SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, GradY);
			});
			
			VolZ.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
			{
				int64 Idx = VolVCI.SourceElem;
				int32 X = Idx % Res.X, Y = (Idx / Res.X) % Res.Y, Z = Idx / (Res.X * Res.Y);
				double GradZ = (GetVoxel(X, Y, Z + 1) - GetVoxel(X, Y, Z - 1)) * 0.5 * InvVoxelSize;
				SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, GradZ);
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
				
				SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), PrimIdX, OrigName + TEXT(".x"));
				SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), PrimIdY, OrigName + TEXT(".y"));
				SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), PrimIdZ, OrigName + TEXT(".z"));
			});
			Ctx.Commit();
		}
		else
		{
			// 标量输出
			Vol.VolumeWrangle([&](FVexKit_VexContextInstance& VolVCI)
			{
				int64 Idx = VolVCI.SourceElem;
				int32 X = Idx % Res.X, Y = (Idx / Res.X) % Res.Y, Z = Idx / (Res.X * Res.Y);
				
				double Result = 0.0;
				switch (Param.AnalysisType)
				{
				case EVexKit_VolumeAnalysisType::GradientMag:
				{
					double GX = (GetVoxel(X + 1, Y, Z) - GetVoxel(X - 1, Y, Z)) * 0.5 * InvVoxelSize;
					double GY = (GetVoxel(X, Y + 1, Z) - GetVoxel(X, Y - 1, Z)) * 0.5 * InvVoxelSize;
					double GZ = (GetVoxel(X, Y, Z + 1) - GetVoxel(X, Y, Z - 1)) * 0.5 * InvVoxelSize;
					Result = FMath::Sqrt(GX * GX + GY * GY + GZ * GZ);
					break;
				}
				case EVexKit_VolumeAnalysisType::Laplacian:
				{
					double C = GetVoxel(X, Y, Z);
					double LX = GetVoxel(X + 1, Y, Z) + GetVoxel(X - 1, Y, Z) - 2.0 * C;
					double LY = GetVoxel(X, Y + 1, Z) + GetVoxel(X, Y - 1, Z) - 2.0 * C;
					double LZ = GetVoxel(X, Y, Z + 1) + GetVoxel(X, Y, Z - 1) - 2.0 * C;
					Result = (LX + LY + LZ) * InvVoxelSize2;
					break;
				}
				case EVexKit_VolumeAnalysisType::Curvature:
				{
					// 使用梯度的散度来近似曲率
					double GX1 = (GetVoxel(X + 1, Y, Z) - GetVoxel(X, Y, Z)) * InvVoxelSize;
					double GX0 = (GetVoxel(X, Y, Z) - GetVoxel(X - 1, Y, Z)) * InvVoxelSize;
					double GY1 = (GetVoxel(X, Y + 1, Z) - GetVoxel(X, Y, Z)) * InvVoxelSize;
					double GY0 = (GetVoxel(X, Y, Z) - GetVoxel(X, Y - 1, Z)) * InvVoxelSize;
					double GZ1 = (GetVoxel(X, Y, Z + 1) - GetVoxel(X, Y, Z)) * InvVoxelSize;
					double GZ0 = (GetVoxel(X, Y, Z) - GetVoxel(X, Y, Z - 1)) * InvVoxelSize;
					
					double GradMag = FMath::Sqrt(GX1 * GX1 + GY1 * GY1 + GZ1 * GZ1);
					if (GradMag > SMALL_NUMBER)
					{
						double DivX = (GX1 - GX0) * InvVoxelSize;
						double DivY = (GY1 - GY0) * InvVoxelSize;
						double DivZ = (GZ1 - GZ0) * InvVoxelSize;
						Result = (DivX + DivY + DivZ) / GradMag;
					}
					break;
				}
				case EVexKit_VolumeAnalysisType::DivergenceX:
					Result = (GetVoxel(X + 1, Y, Z) - GetVoxel(X - 1, Y, Z)) * 0.5 * InvVoxelSize;
					break;
				case EVexKit_VolumeAnalysisType::DivergenceY:
					Result = (GetVoxel(X, Y + 1, Z) - GetVoxel(X, Y - 1, Z)) * 0.5 * InvVoxelSize;
					break;
				case EVexKit_VolumeAnalysisType::DivergenceZ:
					Result = (GetVoxel(X, Y, Z + 1) - GetVoxel(X, Y, Z - 1)) * 0.5 * InvVoxelSize;
					break;
				default:
					break;
				}
				
				SetAttrib(VolVCI, EVexKit_AttribOwner::POINT, TEXT("density"), VolVCI.SourceElem, Result);
			});
			
			Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) { SetPrimBody<FVexKit_PrimVolume>(VCI, PrimId, Vol); });
			Ctx.Commit();
		}
		
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
