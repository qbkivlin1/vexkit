#pragma once
namespace VexKit_Utils
{
class VexKit_Noise
{
public:
	enum class ENoiseType : uint8
	{
		Fast, SparseConvolution, Alligator, Perlin, PerlinFlow, Simplex,
		WorleyCellularF1, WorleyCellularF2MinusF1,
		ManhattanCellularF1, ManhattanCellularF2MinusF1,
		ChebyshevCellularF1, ChebyshevCellularF2MinusF1
	};
	enum class EFractalType : uint8 { None, FBm, Ridged, PingPong };

	VexKit_Noise(int64 InSeed = 1337);
	static int64 ExpandSeed(int64 InSeed);

	void SetFrequency(double InFreq) { Frequency = InFreq; }
	void SetNoiseType(ENoiseType InType) { NoiseType = InType; }
	void SetFractalType(EFractalType InType) { FractalType = InType; }
	void SetFractalOctaves(int32 InOct) { Octaves = InOct; CalculateFractalBounding(); }
	void SetFractalLacunarity(double InLac) { Lacunarity = InLac; }
	void SetFractalGain(double InGain) { Gain = InGain; CalculateFractalBounding(); }
	void SetCellularJitter(double InJitter) { CellularJitter = InJitter; }

	double GetNoise2D(double X, double Y) const;
	double GetNoise2D(const FVector2D& P) const { return GetNoise2D(P.X, P.Y); }
	double GetNoise3D(double X, double Y, double Z) const;
	double GetNoise3D(const FVector& P) const { return GetNoise3D(P.X, P.Y, P.Z); }

	void DomainWarp2D(double& X, double& Y) const;
	void DomainWarp3D(double& X, double& Y, double& Z) const;

	static double QuickNoise2D(double X, double Y, ENoiseType Type = ENoiseType::Perlin);
	static double QuickNoise3D(double X, double Y, double Z, ENoiseType Type = ENoiseType::Perlin);

private:
	int64 Seed; double Frequency; ENoiseType NoiseType;
	EFractalType FractalType; int32 Octaves; double Lacunarity, Gain, FractalBounding, CellularJitter;

	void CalculateFractalBounding();
	double GenNoiseSingle2D(int64 S, double X, double Y) const;
	double GenNoiseSingle3D(int64 S, double X, double Y, double Z) const;
	double GenFractalFBm2D(double X, double Y) const;
	double GenFractalFBm3D(double X, double Y, double Z) const;
	double GenFractalRidged2D(double X, double Y) const;
	double GenFractalRidged3D(double X, double Y, double Z) const;
	double GenFractalPingPong2D(double X, double Y) const;
	double GenFractalPingPong3D(double X, double Y, double Z) const;
	double GenPerlinNoise2D(int64 S, double X, double Y) const;
	double GenPerlinNoise3D(int64 S, double X, double Y, double Z) const;
	double GenSimplexNoise2D(int64 S, double X, double Y) const;
	double GenSimplexNoise3D(int64 S, double X, double Y, double Z) const;
	double GenCellularNoise2D(int64 S, double X, double Y) const;
	double GenCellularNoise3D(int64 S, double X, double Y, double Z) const;
	double GenValueNoise2D(int64 S, double X, double Y) const;
	double GenValueNoise3D(int64 S, double X, double Y, double Z) const;
	void DomainWarpSingle2D(double& X, double& Y) const;
	void DomainWarpSingle3D(double& X, double& Y, double& Z) const;

	static int64 Hash(int64 S, int64 XP, int64 YP);
	static int64 Hash(int64 S, int64 XP, int64 YP, int64 ZP);
	static double ValCoord(int64 S, int64 XP, int64 YP);
	static double ValCoord(int64 S, int64 XP, int64 YP, int64 ZP);
	double GradCoord2D(int64 S, int64 XP, int64 YP, double Xd, double Yd) const;
	double GradCoord3D(int64 S, int64 XP, int64 YP, int64 ZP, double Xd, double Yd, double Zd) const;

	static FORCEINLINE int64 FastFloor(double F) { return FMath::Floor(F); }
	static FORCEINLINE double Lerp(double A, double B, double T) { return FMath::Lerp(A, B, T); }
	static FORCEINLINE double InterpQuintic(double T) { return T * T * T * (T * (T * 6.0 - 15.0) + 10.0); }
	static FORCEINLINE double PingPong(double T);

	static constexpr int64 PrimeX = 0x5205402B9270C86FLL;
	static constexpr int64 PrimeY = 0x598CD327003817B5LL;
	static constexpr int64 PrimeZ = 0x5BCC226E9FA0BACBLL;
};
}
