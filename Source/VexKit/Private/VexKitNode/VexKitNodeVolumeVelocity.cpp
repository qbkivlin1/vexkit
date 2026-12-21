#include "VexKitNode/VexKitNodeVolumeVelocity.h"
#include "VexKitFunctionInternal.h"

namespace
{
	// 简化的Perlin噪声
	double PerlinNoise3D(double X, double Y, double Z)
	{
		auto Fade = [](double T) { return T * T * T * (T * (T * 6 - 15) + 10); };
		auto Lerp = [](double T, double A, double B) { return A + T * (B - A); };
		auto Grad = [](int32 Hash, double X, double Y, double Z) -> double
		{
			int32 H = Hash & 15;
			double U = H < 8 ? X : Y;
			double V = H < 4 ? Y : (H == 12 || H == 14 ? X : Z);
			return ((H & 1) ? -U : U) + ((H & 2) ? -V : V);
		};
		
		static const int32 P[512] = {
			151,160,137,91,90,15,131,13,201,95,96,53,194,233,7,225,140,36,103,30,69,142,8,99,37,240,21,10,23,
			190,6,148,247,120,234,75,0,26,197,62,94,252,219,203,117,35,11,32,57,177,33,88,237,149,56,87,174,
			20,125,136,171,168,68,175,74,165,71,134,139,48,27,166,77,146,158,231,83,111,229,122,60,211,133,
			230,220,105,92,41,55,46,245,40,244,102,143,54,65,25,63,161,1,216,80,73,209,76,132,187,208,89,18,
			169,200,196,135,130,116,188,159,86,164,100,109,198,173,186,3,64,52,217,226,250,124,123,5,202,38,
			147,118,126,255,82,85,212,207,206,59,227,47,16,58,17,182,189,28,42,223,183,170,213,119,248,152,2,
			44,154,163,70,221,153,101,155,167,43,172,9,129,22,39,253,19,98,108,110,79,113,224,232,178,185,112,
			104,218,246,97,228,251,34,242,193,238,210,144,12,191,179,162,241,81,51,145,235,249,14,239,107,49,
			192,214,31,181,199,106,157,184,84,204,176,115,121,50,45,127,4,150,254,138,236,205,93,222,114,67,29,
			24,72,243,141,128,195,78,66,215,61,156,180,
			151,160,137,91,90,15,131,13,201,95,96,53,194,233,7,225,140,36,103,30,69,142,8,99,37,240,21,10,23,
			190,6,148,247,120,234,75,0,26,197,62,94,252,219,203,117,35,11,32,57,177,33,88,237,149,56,87,174,
			20,125,136,171,168,68,175,74,165,71,134,139,48,27,166,77,146,158,231,83,111,229,122,60,211,133,
			230,220,105,92,41,55,46,245,40,244,102,143,54,65,25,63,161,1,216,80,73,209,76,132,187,208,89,18,
			169,200,196,135,130,116,188,159,86,164,100,109,198,173,186,3,64,52,217,226,250,124,123,5,202,38,
			147,118,126,255,82,85,212,207,206,59,227,47,16,58,17,182,189,28,42,223,183,170,213,119,248,152,2,
			44,154,163,70,221,153,101,155,167,43,172,9,129,22,39,253,19,98,108,110,79,113,224,232,178,185,112,
			104,218,246,97,228,251,34,242,193,238,210,144,12,191,179,162,241,81,51,145,235,249,14,239,107,49,
			192,214,31,181,199,106,157,184,84,204,176,115,121,50,45,127,4,150,254,138,236,205,93,222,114,67,29,
			24,72,243,141,128,195,78,66,215,61,156,180
		};
		
		int32 Xi = (int32)FMath::Floor(X) & 255;
		int32 Yi = (int32)FMath::Floor(Y) & 255;
		int32 Zi = (int32)FMath::Floor(Z) & 255;
		X -= FMath::Floor(X); Y -= FMath::Floor(Y); Z -= FMath::Floor(Z);
		double U = Fade(X), V = Fade(Y), W = Fade(Z);
		
		int32 A = P[Xi] + Yi, AA = P[A] + Zi, AB = P[A + 1] + Zi;
		int32 B = P[Xi + 1] + Yi, BA = P[B] + Zi, BB = P[B + 1] + Zi;
		
		return Lerp(W, Lerp(V, Lerp(U, Grad(P[AA], X, Y, Z), Grad(P[BA], X - 1, Y, Z)),
			Lerp(U, Grad(P[AB], X, Y - 1, Z), Grad(P[BB], X - 1, Y - 1, Z))),
			Lerp(V, Lerp(U, Grad(P[AA + 1], X, Y, Z - 1), Grad(P[BA + 1], X - 1, Y, Z - 1)),
			Lerp(U, Grad(P[AB + 1], X, Y - 1, Z - 1), Grad(P[BB + 1], X - 1, Y - 1, Z - 1))));
	}
	
	// 旋度噪声
	FVector CurlNoise(const FVector& P, double SwirlSize, int32 Octaves, const FVector& Offset)
	{
		double Eps = 0.01;
		FVector Pos = (P + Offset) / SwirlSize;
		
		auto Noise = [&](const FVector& V) -> double
		{
			double Sum = 0, Amp = 1, Freq = 1;
			for (int32 i = 0; i < Octaves; i++)
			{
				Sum += Amp * PerlinNoise3D(V.X * Freq, V.Y * Freq, V.Z * Freq);
				Amp *= 0.5; Freq *= 2;
			}
			return Sum;
		};
		
		// 计算梯度
		double DxDy = (Noise(Pos + FVector(0, Eps, 0)) - Noise(Pos - FVector(0, Eps, 0))) / (2 * Eps);
		double DxDz = (Noise(Pos + FVector(0, 0, Eps)) - Noise(Pos - FVector(0, 0, Eps))) / (2 * Eps);
		double DyDx = (Noise(Pos + FVector(Eps, 0, 0)) - Noise(Pos - FVector(Eps, 0, 0))) / (2 * Eps);
		double DyDz = (Noise(Pos + FVector(0, 0, Eps)) - Noise(Pos - FVector(0, 0, Eps))) / (2 * Eps);
		double DzDx = (Noise(Pos + FVector(Eps, 0, 0)) - Noise(Pos - FVector(Eps, 0, 0))) / (2 * Eps);
		double DzDy = (Noise(Pos + FVector(0, Eps, 0)) - Noise(Pos - FVector(0, Eps, 0))) / (2 * Eps);
		
		// Curl = (dFz/dy - dFy/dz, dFx/dz - dFz/dx, dFy/dx - dFx/dy)
		return FVector(DzDy - DyDz, DxDz - DzDx, DyDx - DxDy);
	}
}

bool UVexKitNodeVolumeVelocity::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeVelocityParameter>();
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	
	// 收集点速度(如果需要)
	TArray<FVector> PointPositions;
	TArray<FVector> PointVelocities;
	if (Param.bAddPointVelocity && InNode.GeoInput.Inputs.Num() >= 2)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
		{
			if (!Param.PointGroup.IsEmpty() && GetPointGroup(VCI, Param.PointGroup, VCI.SourceElem, 1) == 0) return;
			PointPositions.Add(GetP(VCI, VCI.SourceElem, 1));
			PointVelocities.Add(GetAttrib<FVector>(VCI, EVexKit_AttribOwner::POINT, Param.VelocityAttribute, VCI.SourceElem) * Param.PointVelocityScale);
		});
		Ctx.Reset();
	}
	
	// 收集Volume
	TArray<TPair<int64, FVexKit_PrimVolume>> VolumePrims;
	TMap<int64, FString> VolumeNames;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem) != EVexKit_PrimitiveType::VOLUME) return;
		FString VolName = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem);
		if (Param.VolumeGroup.IsEmpty() || VolName.Contains(Param.VolumeGroup))
		{
			VolumePrims.Add(TPair<int64, FVexKit_PrimVolume>(VCI.SourceElem, GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem)));
			VolumeNames.Add(VCI.SourceElem, VolName);
		}
	});
	Ctx.Reset();
	
	if (VolumePrims.IsEmpty())
	{
		InNode.Log += TEXT("Warning: No volumes found\n");
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}
	
	// 按名称分组(vel.x, vel.y, vel.z)
	TMap<FString, TArray<TPair<int64, FVexKit_PrimVolume*>>> VelComponents;
	for (auto& Pair : VolumePrims)
	{
		FString VolName = VolumeNames[Pair.Key];
		if (VolName.EndsWith(TEXT(".x")) || VolName.EndsWith(TEXT(".y")) || VolName.EndsWith(TEXT(".z")))
		{
			FString BaseName = VolName.LeftChop(2);
			VelComponents.FindOrAdd(BaseName).Add(TPair<int64, FVexKit_PrimVolume*>(Pair.Key, &Pair.Value));
		}
	}
	
	// 处理每组速度场
	for (auto& [BaseName, Components] : VelComponents)
	{
		FVexKit_PrimVolume* VolX = nullptr; int64 PrimIdX = -1;
		FVexKit_PrimVolume* VolY = nullptr; int64 PrimIdY = -1;
		FVexKit_PrimVolume* VolZ = nullptr; int64 PrimIdZ = -1;
		
		for (auto& [PrimId, Vol] : Components)
		{
			FString VolName = VolumeNames[PrimId];
			if (VolName.EndsWith(TEXT(".x"))) { VolX = Vol; PrimIdX = PrimId; }
			else if (VolName.EndsWith(TEXT(".y"))) { VolY = Vol; PrimIdY = PrimId; }
			else if (VolName.EndsWith(TEXT(".z"))) { VolZ = Vol; PrimIdZ = PrimId; }
		}
		
		if (!VolX || !VolY || !VolZ) continue;
		
		const FUintVector& Res = VolX->GetResolution();
		double VoxelSize = VolX->GetVoxelSize();
		FVector HalfSize(Res.X * VoxelSize * 0.5, Res.Y * VoxelSize * 0.5, Res.Z * VoxelSize * 0.5);
		
		// 预计算速度场
		TArray<FVector> VelocityField;
		VelocityField.SetNum(Res.X * Res.Y * Res.Z);
		
		ParallelFor(Res.Z, [&](uint32 Z)
		{
			for (uint32 Y = 0; Y < Res.Y; Y++)
				for (uint32 X = 0; X < Res.X; X++)
				{
					int64 Idx = X + Y * Res.X + Z * Res.X * Res.Y;
					FVector WorldPos = FVector(X + 0.5, Y + 0.5, Z + 0.5) * VoxelSize - HalfSize;
					FVector Vel = FVector::ZeroVector;
					
					// 恒定速度
					if (Param.bAddUniformVelocity)
						Vel += Param.ConstantVelocity;
					
					// 涡旋
					if (Param.bAddVortex)
					{
						FVector ToCenter = WorldPos - Param.VortexCenter;
						FVector Axis = Param.VortexDirection.GetSafeNormal();
						FVector Radial = ToCenter - Axis * FVector::DotProduct(ToCenter, Axis);
						double Dist = Radial.Size();
						if (Dist > 0 && Dist < Param.VortexRadius)
						{
							double Falloff = 1.0 - (Dist / Param.VortexRadius);
							FVector Tangent = FVector::CrossProduct(Axis, Radial).GetSafeNormal();
							Vel += Tangent * Param.AngularVelocity * Dist * Falloff;
						}
					}
					
					// 旋度噪声
					if (Param.bAddCurlNoise)
						Vel += CurlNoise(WorldPos, Param.SwirlSize, Param.Turbulence, Param.NoiseOffset) * Param.NoiseScale;
					
					// 点速度外推
					if (Param.bAddPointVelocity && !PointPositions.IsEmpty())
					{
						FVector PointVel = FVector::ZeroVector;
						double TotalWeight = 0;
						for (int32 i = 0; i < PointPositions.Num(); i++)
						{
							double Dist = (WorldPos - PointPositions[i]).Size();
							if (Dist < Param.ExtrapolationDistance)
							{
								double Weight = 1.0 - (Dist / Param.ExtrapolationDistance);
								Weight = Weight * Weight; // 平方衰减
								PointVel += PointVelocities[i] * Weight;
								TotalWeight += Weight;
							}
						}
						if (TotalWeight > 0) Vel += PointVel / TotalWeight;
					}
					
					VelocityField[Idx] = Vel;
				}
		});
		
		// 写入各分量Volume
		VolX->VolumeWrangle([&](FVexKit_VexContextInstance& VCI)
		{
			double Old = GetAttrib<double>(VCI, EVexKit_AttribOwner::POINT, TEXT("density"), VCI.SourceElem);
			SetAttrib(VCI, EVexKit_AttribOwner::POINT, TEXT("density"), VCI.SourceElem, Old + VelocityField[VCI.SourceElem].X);
		});
		VolY->VolumeWrangle([&](FVexKit_VexContextInstance& VCI)
		{
			double Old = GetAttrib<double>(VCI, EVexKit_AttribOwner::POINT, TEXT("density"), VCI.SourceElem);
			SetAttrib(VCI, EVexKit_AttribOwner::POINT, TEXT("density"), VCI.SourceElem, Old + VelocityField[VCI.SourceElem].Y);
		});
		VolZ->VolumeWrangle([&](FVexKit_VexContextInstance& VCI)
		{
			double Old = GetAttrib<double>(VCI, EVexKit_AttribOwner::POINT, TEXT("density"), VCI.SourceElem);
			SetAttrib(VCI, EVexKit_AttribOwner::POINT, TEXT("density"), VCI.SourceElem, Old + VelocityField[VCI.SourceElem].Z);
		});
		
		// 写回
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			SetPrimBody<FVexKit_PrimVolume>(VCI, PrimIdX, *VolX);
			SetPrimBody<FVexKit_PrimVolume>(VCI, PrimIdY, *VolY);
			SetPrimBody<FVexKit_PrimVolume>(VCI, PrimIdZ, *VolZ);
		});
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
