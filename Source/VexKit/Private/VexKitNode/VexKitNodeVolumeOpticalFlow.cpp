#include "VexKitNode/VexKitNodeVolumeOpticalFlow.h"
#include "VexKitFunctionInternal.h"

namespace
{
	// 计算梯度
	void ComputeGradients(const TArray<double>& Data, const FUintVector& Res, TArray<FVector>& Gradients)
	{
		Gradients.SetNum(Data.Num());
		ParallelFor(Res.Z, [&](uint32 Z)
		{
			for (uint32 Y = 0; Y < Res.Y; Y++)
				for (uint32 X = 0; X < Res.X; X++)
				{
					int64 Idx = X + Y * Res.X + Z * Res.X * Res.Y;
					double DX = 0, DY = 0, DZ = 0;
					
					if (X > 0 && X < Res.X - 1)
						DX = (Data[Idx + 1] - Data[Idx - 1]) * 0.5;
					else if (X == 0 && Res.X > 1)
						DX = Data[Idx + 1] - Data[Idx];
					else if (X == Res.X - 1 && Res.X > 1)
						DX = Data[Idx] - Data[Idx - 1];
					
					if (Y > 0 && Y < Res.Y - 1)
						DY = (Data[Idx + Res.X] - Data[Idx - Res.X]) * 0.5;
					else if (Y == 0 && Res.Y > 1)
						DY = Data[Idx + Res.X] - Data[Idx];
					else if (Y == Res.Y - 1 && Res.Y > 1)
						DY = Data[Idx] - Data[Idx - Res.X];
					
					int64 ZStep = Res.X * Res.Y;
					if (Z > 0 && Z < Res.Z - 1)
						DZ = (Data[Idx + ZStep] - Data[Idx - ZStep]) * 0.5;
					else if (Z == 0 && Res.Z > 1)
						DZ = Data[Idx + ZStep] - Data[Idx];
					else if (Z == Res.Z - 1 && Res.Z > 1)
						DZ = Data[Idx] - Data[Idx - ZStep];
					
					Gradients[Idx] = FVector(DX, DY, DZ);
				}
		});
	}
	
	// Lucas-Kanade光流
	void LucasKanadeFlow(const TArray<double>& Src, const TArray<double>& Goal, const FUintVector& Res,
		int32 WindowRadius, double Tolerance, TArray<FVector>& Flow)
	{
		TArray<FVector> SrcGrad;
		ComputeGradients(Src, Res, SrcGrad);
		
		Flow.SetNum(Src.Num());
		int64 TotalSize = Src.Num();
		
		ParallelFor(Res.Z, [&](uint32 Z)
		{
			for (uint32 Y = 0; Y < Res.Y; Y++)
				for (uint32 X = 0; X < Res.X; X++)
				{
					int64 Idx = X + Y * Res.X + Z * Res.X * Res.Y;
					
					// 构建局部窗口的ATA和ATb
					double A00 = 0, A01 = 0, A02 = 0, A11 = 0, A12 = 0, A22 = 0;
					double B0 = 0, B1 = 0, B2 = 0;
					
					for (int32 DZ = -WindowRadius; DZ <= WindowRadius; DZ++)
						for (int32 DY = -WindowRadius; DY <= WindowRadius; DY++)
							for (int32 DX = -WindowRadius; DX <= WindowRadius; DX++)
							{
								int32 NX = FMath::Clamp((int32)X + DX, 0, (int32)Res.X - 1);
								int32 NY = FMath::Clamp((int32)Y + DY, 0, (int32)Res.Y - 1);
								int32 NZ = FMath::Clamp((int32)Z + DZ, 0, (int32)Res.Z - 1);
								int64 NIdx = NX + NY * Res.X + NZ * Res.X * Res.Y;
								
								const FVector& G = SrcGrad[NIdx];
								double Dt = Goal[NIdx] - Src[NIdx];
								
								A00 += G.X * G.X; A01 += G.X * G.Y; A02 += G.X * G.Z;
								A11 += G.Y * G.Y; A12 += G.Y * G.Z; A22 += G.Z * G.Z;
								B0 -= G.X * Dt; B1 -= G.Y * Dt; B2 -= G.Z * Dt;
							}
					
					// 求解3x3线性系统 (Cramer法则简化)
					double Det = A00 * (A11 * A22 - A12 * A12) - A01 * (A01 * A22 - A12 * A02) + A02 * (A01 * A12 - A11 * A02);
					
					if (FMath::Abs(Det) > Tolerance)
					{
						double InvDet = 1.0 / Det;
						double VX = InvDet * (B0 * (A11 * A22 - A12 * A12) + B1 * (A02 * A12 - A01 * A22) + B2 * (A01 * A12 - A02 * A11));
						double VY = InvDet * (B0 * (A12 * A02 - A01 * A22) + B1 * (A00 * A22 - A02 * A02) + B2 * (A01 * A02 - A00 * A12));
						double VZ = InvDet * (B0 * (A01 * A12 - A11 * A02) + B1 * (A01 * A02 - A00 * A12) + B2 * (A00 * A11 - A01 * A01));
						Flow[Idx] = FVector(VX, VY, VZ);
					}
					else
					{
						Flow[Idx] = FVector::ZeroVector;
					}
				}
		});
	}
}

bool UVexKitNodeVolumeOpticalFlow::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeOpticalFlowParameter>();
	
	if (InNode.GeoInput.Inputs.Num() < 2)
	{
		InNode.Log += TEXT("Error: Volume Optical Flow requires two inputs\n");
		return false;
	}
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	
	// 收集源和目标Volume
	TArray<TPair<FString, FVexKit_PrimVolume>> SrcVolumes, GoalVolumes;
	
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem, 0) != EVexKit_PrimitiveType::VOLUME) return;
		FString Name = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem, 0);
		if (Param.SourceGroup.IsEmpty() || Name.Contains(Param.SourceGroup))
			SrcVolumes.Add(TPair<FString, FVexKit_PrimVolume>(Name, GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem, 0)));
	});
	Ctx.Reset();
	
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem, 1) != EVexKit_PrimitiveType::VOLUME) return;
		FString Name = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem, 1);
		if (Param.GoalGroup.IsEmpty() || Name.Contains(Param.GoalGroup))
			GoalVolumes.Add(TPair<FString, FVexKit_PrimVolume>(Name, GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem, 1)));
	});
	Ctx.Reset();
	
	if (SrcVolumes.IsEmpty() || GoalVolumes.IsEmpty())
	{
		InNode.Log += TEXT("Error: No matching volumes found\n");
		return false;
	}
	
	// 匹配Volume对
	int32 NumPairs = FMath::Min(SrcVolumes.Num(), GoalVolumes.Num());
	
	for (int32 i = 0; i < NumPairs; i++)
	{
		FVexKit_PrimVolume& SrcVol = SrcVolumes[i].Value;
		FVexKit_PrimVolume& GoalVol = GoalVolumes[i].Value;
		FString BaseName = SrcVolumes[i].Key;
		
		const FUintVector& Res = SrcVol.GetResolution();
		double VoxelSize = SrcVol.GetVoxelSize();
		int64 TotalSize = Res.X * Res.Y * Res.Z;
		
		// 提取数据
		TArray<double> SrcData, GoalData;
		SrcData.SetNum(TotalSize);
		GoalData.SetNum(TotalSize);
		
		SrcVol.GetDensity_Batch(SrcData);
		GoalVol.GetDensity_Batch(GoalData);
		
		// 计算光流
		TArray<FVector> Flow;
		LucasKanadeFlow(SrcData, GoalData, Res, Param.ApproximationWindowRadius, Param.Tolerance, Flow);
		
		// 创建输出Volume (X, Y, Z分量)
		for (int32 Comp = 0; Comp < 3; Comp++)
		{
			FVexKit_PrimVolume OutVol;
			OutVol.SetResolution(Res);
			OutVol.SetVoxelSize(VoxelSize);
			
			OutVol.VolumeWrangle([&](FVexKit_VexContextInstance& VCI)
			{
				double Val = 0;
				switch (Comp)
				{
				case 0: Val = Flow[VCI.SourceElem].X * VoxelSize; break;
				case 1: Val = Flow[VCI.SourceElem].Y * VoxelSize; break;
				case 2: Val = Flow[VCI.SourceElem].Z * VoxelSize; break;
				}
				SetAttrib(VCI, EVexKit_AttribOwner::POINT, TEXT("density"), VCI.SourceElem, Val);
			});
			
			FString CompName = BaseName + (Comp == 0 ? TEXT(".x") : (Comp == 1 ? TEXT(".y") : TEXT(".z")));
			
			Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
			{
				int64 CenterPtId = AddPoint(VCI, FVector::ZeroVector);
				int64 PrimId = AddPrim(VCI, EVexKit_PrimitiveType::VOLUME, {CenterPtId});
				SetPrimBody<FVexKit_PrimVolume>(VCI, PrimId, OutVol);
				SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), PrimId, CompName);
			});
			Ctx.Commit();
			Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
			Ctx.GeoInput.CopyInputsToOutputs();
		}
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
