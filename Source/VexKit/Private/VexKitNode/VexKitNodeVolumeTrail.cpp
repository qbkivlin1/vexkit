#include "VexKitNode/VexKitNodeVolumeTrail.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeVolumeTrail::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeTrailParameter>();
	
	if (InNode.GeoInput.Inputs.Num() < 2)
	{
		InNode.Log += TEXT("Error: Volume Trail requires two inputs (Points + Velocity Volume)\n");
		return false;
	}
	
	FVexKit_VexContext Ctx;
	Ctx.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput.Inputs = InNode.GeoInput.Inputs;
	
	// 从第二输入收集速度场Volume
	FVexKit_PrimVolume VelX, VelY, VelZ;
	FVector VelCenter = FVector::ZeroVector;
	bool bHasVelX = false, bHasVelY = false, bHasVelZ = false;
	
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem, 1) != EVexKit_PrimitiveType::VOLUME) return;
		FString VolName = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem, 1);
		
		if (VolName.Contains(Param.VelocityVolume + TEXT(".x")) || VolName.EndsWith(TEXT(".x")))
		{
			VelX = GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem, 1);
			TArray<int64> PrimPts = GetPrimPoints(VCI, VCI.SourceElem, 1);
			if (PrimPts.Num() > 0) VelCenter = GetP(VCI, PrimPts[0], 1);
			bHasVelX = true;
		}
		else if (VolName.Contains(Param.VelocityVolume + TEXT(".y")) || VolName.EndsWith(TEXT(".y")))
		{
			VelY = GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem, 1);
			bHasVelY = true;
		}
		else if (VolName.Contains(Param.VelocityVolume + TEXT(".z")) || VolName.EndsWith(TEXT(".z")))
		{
			VelZ = GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem, 1);
			bHasVelZ = true;
		}
	});
	Ctx.Reset();
	
	if (!bHasVelX || !bHasVelY || !bHasVelZ)
	{
		InNode.Log += FString::Printf(TEXT("Warning: Could not find velocity volume '%s' (need .x, .y, .z components)\n"), *Param.VelocityVolume);
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}
	
	const FUintVector& Res = VelX.GetResolution();
	double VoxelSize = VelX.GetVoxelSize();
	FVector HalfSize(Res.X * VoxelSize * 0.5, Res.Y * VoxelSize * 0.5, Res.Z * VoxelSize * 0.5);
	
	// 读取速度场数据
	TArray<double> VelXData, VelYData, VelZData;
	VelX.GetDensity_Batch(VelXData);
	VelY.GetDensity_Batch(VelYData);
	VelZ.GetDensity_Batch(VelZData);
	
	// 采样速度场
	auto SampleVelocity = [&](const FVector& WorldPos) -> FVector
	{
		FVector LocalPos = WorldPos - VelCenter + HalfSize;
		FVector VoxelPos = LocalPos / VoxelSize;
		
		int32 X0 = FMath::FloorToInt(VoxelPos.X), Y0 = FMath::FloorToInt(VoxelPos.Y), Z0 = FMath::FloorToInt(VoxelPos.Z);
		double FX = VoxelPos.X - X0, FY = VoxelPos.Y - Y0, FZ = VoxelPos.Z - Z0;
		
		auto GetVel = [&](int32 X, int32 Y, int32 Z) -> FVector
		{
			X = FMath::Clamp(X, 0, (int32)Res.X - 1);
			Y = FMath::Clamp(Y, 0, (int32)Res.Y - 1);
			Z = FMath::Clamp(Z, 0, (int32)Res.Z - 1);
			int64 Idx = X + Y * Res.X + Z * Res.X * Res.Y;
			return FVector(VelXData[Idx], VelYData[Idx], VelZData[Idx]);
		};
		
		// 三线性插值
		FVector V000 = GetVel(X0, Y0, Z0), V100 = GetVel(X0 + 1, Y0, Z0);
		FVector V010 = GetVel(X0, Y0 + 1, Z0), V110 = GetVel(X0 + 1, Y0 + 1, Z0);
		FVector V001 = GetVel(X0, Y0, Z0 + 1), V101 = GetVel(X0 + 1, Y0, Z0 + 1);
		FVector V011 = GetVel(X0, Y0 + 1, Z0 + 1), V111 = GetVel(X0 + 1, Y0 + 1, Z0 + 1);
		
		FVector V00 = FMath::Lerp(V000, V100, FX), V10 = FMath::Lerp(V010, V110, FX);
		FVector V01 = FMath::Lerp(V001, V101, FX), V11 = FMath::Lerp(V011, V111, FX);
		FVector V0 = FMath::Lerp(V00, V10, FY), V1 = FMath::Lerp(V01, V11, FY);
		return FMath::Lerp(V0, V1, FZ);
	};
	
	// 收集起始点
	TArray<FVector> StartPoints;
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		StartPoints.Add(GetP(VCI, VCI.SourceElem, 0));
	});
	Ctx.Reset();
	
	// 生成轨迹线
	double TimeStep = Param.TrailLength / Param.NumberOfSteps;
	double DistStep = Param.TrailLength / Param.NumberOfSteps;
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (const FVector& StartPt : StartPoints)
		{
			TArray<int64> TrailPtIds;
			FVector CurPos = StartPt;
			double TotalDist = 0.0;
			
			for (int32 Step = 0; Step <= Param.NumberOfSteps && Step <= Param.MaxSteps; Step++)
			{
				int64 PtId = AddPoint(VCI, CurPos);
				TrailPtIds.Add(PtId);
				
				FVector Vel = SampleVelocity(CurPos);
				double Speed = Vel.Size();
				
				if (Param.bVisualize)
				{
					double NormSpeed = FMath::Clamp(Speed / Param.MaximumSpeed, 0.0, 1.0);
					FVector Color;
					if (NormSpeed < 0.25) Color = FVector(0, NormSpeed * 4, 1);
					else if (NormSpeed < 0.5) Color = FVector(0, 1, 1 - (NormSpeed - 0.25) * 4);
					else if (NormSpeed < 0.75) Color = FVector((NormSpeed - 0.5) * 4, 1, 0);
					else Color = FVector(1, 1 - (NormSpeed - 0.75) * 4, 0);
					SetAttrib(VCI, EVexKit_AttribOwner::POINT, TEXT("Cd"), PtId, Color);
				}
				
				if (Speed < SMALL_NUMBER) break;
				
				FVector Dir = Vel / Speed;
				if (Param.AdvectionMethod == EVexKit_VolumeTrailAdvection::Time)
					CurPos += Vel * TimeStep;
				else
				{
					CurPos += Dir * DistStep;
					TotalDist += DistStep;
					if (TotalDist >= Param.TrailLength) break;
				}
			}
			
			if (TrailPtIds.Num() >= 2)
				AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, TrailPtIds);
		}
		
		// 保留原始几何体
		if (Param.bKeepOriginalGeometry)
		{
			for (const FVector& Pt : StartPoints)
				AddPoint(VCI, Pt);
		}
	});
	Ctx.Commit();
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
