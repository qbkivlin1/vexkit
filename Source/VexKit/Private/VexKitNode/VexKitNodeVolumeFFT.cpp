#include "VexKitNode/VexKitNodeVolumeFFT.h"
#include "VexKitFunctionInternal.h"

namespace
{
	bool IsPowerOfTwo(int32 Value)
	{
		return Value > 0 && (Value & (Value - 1)) == 0;
	}

	// 1D DFT fallback for non power-of-two sizes
	void DFT1D(TArray<double>& Real, TArray<double>& Imag, bool bInverse)
	{
		const int32 N = Real.Num();
		if (N <= 1) return;

		TArray<double> OutR, OutI;
		OutR.SetNum(N);
		OutI.SetNum(N);
		const double Sign = bInverse ? 1.0 : -1.0;
		for (int32 K = 0; K < N; K++)
		{
			double SumR = 0.0, SumI = 0.0;
			for (int32 Nn = 0; Nn < N; Nn++)
			{
				const double Angle = 2.0 * PI * static_cast<double>(K * Nn) / static_cast<double>(N) * Sign;
				const double C = FMath::Cos(Angle);
				const double S = FMath::Sin(Angle);
				const double R = Real[Nn];
				const double I = Imag[Nn];
				SumR += R * C - I * S;
				SumI += R * S + I * C;
			}
			OutR[K] = SumR;
			OutI[K] = SumI;
		}
		Real = MoveTemp(OutR);
		Imag = MoveTemp(OutI);
	}

	// 1D FFT (Cooley-Tukey)
	void FFT1D(TArray<double>& Real, TArray<double>& Imag, bool bInverse)
	{
		int32 N = Real.Num();
		if (N <= 1) return;
		if (!IsPowerOfTwo(N))
		{
			DFT1D(Real, Imag, bInverse);
			return;
		}
		
		// Bit-reversal permutation
		for (int32 i = 1, j = 0; i < N; i++)
		{
			int32 Bit = N >> 1;
			for (; j & Bit; Bit >>= 1) j ^= Bit;
			j ^= Bit;
			if (i < j) { Swap(Real[i], Real[j]); Swap(Imag[i], Imag[j]); }
		}
		
		// Cooley-Tukey iterative FFT
		for (int32 Len = 2; Len <= N; Len <<= 1)
		{
			double Angle = 2 * PI / Len * (bInverse ? 1 : -1);
			double WR = FMath::Cos(Angle), WI = FMath::Sin(Angle);
			for (int32 i = 0; i < N; i += Len)
			{
				double UR = 1, UI = 0;
				for (int32 j = 0; j < Len / 2; j++)
				{
					double TR = Real[i + j + Len / 2] * UR - Imag[i + j + Len / 2] * UI;
					double TI = Real[i + j + Len / 2] * UI + Imag[i + j + Len / 2] * UR;
					Real[i + j + Len / 2] = Real[i + j] - TR;
					Imag[i + j + Len / 2] = Imag[i + j] - TI;
					Real[i + j] += TR;
					Imag[i + j] += TI;
					double NUR = UR * WR - UI * WI;
					UI = UR * WI + UI * WR;
					UR = NUR;
				}
			}
		}
	}
	
	// 3D FFT
	void FFT3D(TArray<double>& Real, TArray<double>& Imag, const FUintVector& Res, bool bInverse, bool bNormalize)
	{
		// X方向
		for (uint32 Z = 0; Z < Res.Z; Z++)
			for (uint32 Y = 0; Y < Res.Y; Y++)
			{
				TArray<double> RowR, RowI;
				RowR.SetNum(Res.X); RowI.SetNum(Res.X);
				for (uint32 X = 0; X < Res.X; X++)
				{
					int64 Idx = X + Y * Res.X + Z * Res.X * Res.Y;
					RowR[X] = Real[Idx]; RowI[X] = Imag[Idx];
				}
				FFT1D(RowR, RowI, bInverse);
				for (uint32 X = 0; X < Res.X; X++)
				{
					int64 Idx = X + Y * Res.X + Z * Res.X * Res.Y;
					Real[Idx] = RowR[X]; Imag[Idx] = RowI[X];
				}
			}
		
		// Y方向
		for (uint32 Z = 0; Z < Res.Z; Z++)
			for (uint32 X = 0; X < Res.X; X++)
			{
				TArray<double> ColR, ColI;
				ColR.SetNum(Res.Y); ColI.SetNum(Res.Y);
				for (uint32 Y = 0; Y < Res.Y; Y++)
				{
					int64 Idx = X + Y * Res.X + Z * Res.X * Res.Y;
					ColR[Y] = Real[Idx]; ColI[Y] = Imag[Idx];
				}
				FFT1D(ColR, ColI, bInverse);
				for (uint32 Y = 0; Y < Res.Y; Y++)
				{
					int64 Idx = X + Y * Res.X + Z * Res.X * Res.Y;
					Real[Idx] = ColR[Y]; Imag[Idx] = ColI[Y];
				}
			}
		
		// Z方向
		for (uint32 Y = 0; Y < Res.Y; Y++)
			for (uint32 X = 0; X < Res.X; X++)
			{
				TArray<double> DepR, DepI;
				DepR.SetNum(Res.Z); DepI.SetNum(Res.Z);
				for (uint32 Z = 0; Z < Res.Z; Z++)
				{
					int64 Idx = X + Y * Res.X + Z * Res.X * Res.Y;
					DepR[Z] = Real[Idx]; DepI[Z] = Imag[Idx];
				}
				FFT1D(DepR, DepI, bInverse);
				for (uint32 Z = 0; Z < Res.Z; Z++)
				{
					int64 Idx = X + Y * Res.X + Z * Res.X * Res.Y;
					Real[Idx] = DepR[Z]; Imag[Idx] = DepI[Z];
				}
			}
		
		// 归一化
		if (bNormalize && bInverse)
		{
			double Scale = 1.0 / (Res.X * Res.Y * Res.Z);
			for (int64 i = 0; i < Real.Num(); i++) { Real[i] *= Scale; Imag[i] *= Scale; }
		}
	}
	
	// FFT Shift (将DC移至中心)
	void FFTShift3D(TArray<double>& Data, const FUintVector& Res)
	{
		TArray<double> Temp = Data;
		uint32 HX = Res.X / 2, HY = Res.Y / 2, HZ = Res.Z / 2;
		for (uint32 Z = 0; Z < Res.Z; Z++)
			for (uint32 Y = 0; Y < Res.Y; Y++)
				for (uint32 X = 0; X < Res.X; X++)
				{
					uint32 NX = (X + HX) % Res.X;
					uint32 NY = (Y + HY) % Res.Y;
					uint32 NZ = (Z + HZ) % Res.Z;
					Data[NX + NY * Res.X + NZ * Res.X * Res.Y] = Temp[X + Y * Res.X + Z * Res.X * Res.Y];
				}
	}
}

bool UVexKitNodeVolumeFFT::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodeVolumeFFTParameter>();
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	
	// 查找实部和虚部Volume
	FVexKit_PrimVolume* RealVol = nullptr; int64 RealPrimId = -1;
	FVexKit_PrimVolume* ImagVol = nullptr; int64 ImagPrimId = -1;
	TArray<TPair<int64, FVexKit_PrimVolume>> VolumePrims;
	
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		if (GetPrimType(VCI, VCI.SourceElem) != EVexKit_PrimitiveType::VOLUME) return;
		FString VolName = GetAttrib<FString>(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), VCI.SourceElem);
		VolumePrims.Add(TPair<int64, FVexKit_PrimVolume>(VCI.SourceElem, GetPrimBody<FVexKit_PrimVolume>(VCI, VCI.SourceElem)));
		if (VolName == Param.RealField) { RealPrimId = VCI.SourceElem; }
		if (!Param.ImagField.IsEmpty() && VolName == Param.ImagField) { ImagPrimId = VCI.SourceElem; }
	});
	Ctx.Reset();
	
	// 找到实部Volume
	for (auto& [PrimId, Vol] : VolumePrims)
	{
		if (PrimId == RealPrimId) RealVol = &Vol;
		if (PrimId == ImagPrimId) ImagVol = &Vol;
	}
	
	if (!RealVol)
	{
		InNode.Log += TEXT("Error: Real field volume not found\n");
		return false;
	}
	
	const FUintVector& Res = RealVol->GetResolution();
	int64 TotalSize = Res.X * Res.Y * Res.Z;
	
	// 提取数据
	TArray<double> RealData, ImagData;
	RealData.SetNum(TotalSize);
	ImagData.SetNum(TotalSize);
	
	RealVol->GetDensity_Batch(RealData);
	
	if (ImagVol)
		ImagVol->GetDensity_Batch(ImagData);
	else
		FMemory::Memzero(ImagData.GetData(), TotalSize * sizeof(double));
	
	// 逆向FFT时先做IFFTShift
	if (Param.bInvert && Param.bCenterDC)
	{
		FFTShift3D(RealData, Res);
		FFTShift3D(ImagData, Res);
	}
	
	// 执行FFT
	FFT3D(RealData, ImagData, Res, Param.bInvert, Param.bNormalize);
	
	// 正向FFT时做FFTShift
	if (!Param.bInvert && Param.bCenterDC)
	{
		FFTShift3D(RealData, Res);
		FFTShift3D(ImagData, Res);
	}
	
	// 写回实部
	RealVol->VolumeWrangle([&](FVexKit_VexContextInstance& VCI)
	{
		SetAttrib(VCI, EVexKit_AttribOwner::POINT, TEXT("density"), VCI.SourceElem, RealData[VCI.SourceElem]);
	});
	
	// 写回或创建虚部
	if (ImagVol)
	{
		ImagVol->VolumeWrangle([&](FVexKit_VexContextInstance& VCI)
		{
			SetAttrib(VCI, EVexKit_AttribOwner::POINT, TEXT("density"), VCI.SourceElem, ImagData[VCI.SourceElem]);
		});
	}
	else
	{
		// 创建虚部Volume
		FVexKit_PrimVolume NewImagVol;
		NewImagVol.SetResolution(Res);
		NewImagVol.SetVoxelSize(RealVol->GetVoxelSize());
		NewImagVol.VolumeWrangle([&](FVexKit_VexContextInstance& VCI)
		{
			SetAttrib(VCI, EVexKit_AttribOwner::POINT, TEXT("density"), VCI.SourceElem, ImagData[VCI.SourceElem]);
		});
		
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			int64 CenterPtId = AddPoint(VCI, FVector::ZeroVector);
			int64 NewPrimId = AddPrim(VCI, EVexKit_PrimitiveType::VOLUME, {CenterPtId});
			SetPrimBody<FVexKit_PrimVolume>(VCI, NewPrimId, NewImagVol);
			SetAttrib(VCI, EVexKit_AttribOwner::PRIMITIVE, TEXT("name"), NewPrimId, Param.RealField + TEXT("_imag"));
		});
	}
	
	// 写回PrimBody
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (auto& [PrimId, Vol] : VolumePrims)
		{
			if (PrimId == RealPrimId || PrimId == ImagPrimId)
				SetPrimBody<FVexKit_PrimVolume>(VCI, PrimId, Vol);
		}
	});
	Ctx.Commit();
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
