#include "Utils/VexKitNoise.h"

namespace VexKit_Utils
{
namespace NoiseHelpers
{
static const int32 Perm[512] = {
	63,9,212,205,31,128,72,59,137,203,195,170,181,115,165,40,116,139,175,225,132,99,222,2,41,15,197,93,169,90,228,43,221,38,206,204,73,17,97,10,96,47,32,138,136,30,219,
	78,224,13,193,88,134,211,7,112,176,19,106,83,75,217,85,0,98,140,229,80,118,151,117,251,103,242,81,238,172,82,110,4,227,77,243,46,12,189,34,188,200,161,68,76,171,194,
	57,48,247,233,51,105,5,23,42,50,216,45,239,148,249,84,70,125,108,241,62,66,64,240,173,185,250,49,6,37,26,21,244,60,223,255,16,145,27,109,58,102,142,253,120,149,160,
	124,156,79,186,135,127,14,121,22,65,54,153,91,213,174,24,252,131,192,190,202,208,35,94,231,56,95,183,163,111,147,25,67,36,92,236,71,166,1,187,100,130,143,237,178,158,
	104,184,159,177,52,214,230,119,87,114,201,179,198,3,248,182,39,11,152,196,113,20,232,69,141,207,234,53,86,180,226,74,150,218,29,133,8,44,123,28,146,89,101,154,220,126,
	155,122,210,168,254,162,129,33,18,209,61,191,199,157,245,55,164,167,215,246,144,107,235,
	63,9,212,205,31,128,72,59,137,203,195,170,181,115,165,40,116,139,175,225,132,99,222,2,41,15,197,93,169,90,228,43,221,38,206,204,73,17,97,10,96,47,32,138,136,30,219,
	78,224,13,193,88,134,211,7,112,176,19,106,83,75,217,85,0,98,140,229,80,118,151,117,251,103,242,81,238,172,82,110,4,227,77,243,46,12,189,34,188,200,161,68,76,171,194,
	57,48,247,233,51,105,5,23,42,50,216,45,239,148,249,84,70,125,108,241,62,66,64,240,173,185,250,49,6,37,26,21,244,60,223,255,16,145,27,109,58,102,142,253,120,149,160,
	124,156,79,186,135,127,14,121,22,65,54,153,91,213,174,24,252,131,192,190,202,208,35,94,231,56,95,183,163,111,147,25,67,36,92,236,71,166,1,187,100,130,143,237,178,158,
	104,184,159,177,52,214,230,119,87,114,201,179,198,3,248,182,39,11,152,196,113,20,232,69,141,207,234,53,86,180,226,74,150,218,29,133,8,44,123,28,146,89,101,154,220,126,
	155,122,210,168,254,162,129,33,18,209,61,191,199,157,245,55,164,167,215,246,144,107,235
};

FORCEINLINE double Grad2(int32 H, double X, double Y) {
	switch (H & 7) {
	case 0: return X; case 1: return X+Y; case 2: return Y; case 3: return -X+Y;
	case 4: return -X; case 5: return -X-Y; case 6: return -Y; case 7: return X-Y;
	default: return 0;
	}
}

FORCEINLINE double Grad3(int32 H, double X, double Y, double Z) {
	switch (H & 15) {
	case 0: return X+Z; case 1: return X+Y; case 2: return Y+Z; case 3: return -X+Y;
	case 4: return -X+Z; case 5: return -X-Y; case 6: return -Y+Z; case 7: return X-Y;
	case 8: return X-Z; case 9: return Y-Z; case 10: return -X-Z; case 11: return -Y-Z;
	case 12: return X+Y; case 13: return -X+Y; case 14: return -Y+Z; case 15: return -Y-Z;
	default: return 0;
	}
}

FORCEINLINE double Smooth(double X) { return X * X * X * (X * (X * 6.0 - 15.0) + 10.0); }
}

VexKit_Noise::VexKit_Noise(int64 S) : Seed(ExpandSeed(S)), Frequency(0.01), NoiseType(ENoiseType::Perlin),
	FractalType(EFractalType::None), Octaves(3), Lacunarity(2.0), Gain(0.5), CellularJitter(1.0) { CalculateFractalBounding(); }

int64 VexKit_Noise::ExpandSeed(int64 S) {
	S ^= (S >> 30); S *= 0xbf58476d1ce4e5b9LL;
	S ^= (S >> 27); S *= 0x94d049bb133111ebLL;
	S ^= (S >> 31); return S;
}

void VexKit_Noise::CalculateFractalBounding() {
	double Amp = FMath::Abs(Gain), AmpF = 1.0;
	for (int32 i = 1; i < Octaves; i++) { AmpF += Amp; Amp *= FMath::Abs(Gain); }
	FractalBounding = 1.0 / AmpF;
}

double VexKit_Noise::PingPong(double T) { T -= (int64)(T * 0.5) * 2; return T < 1.0 ? T : 2.0 - T; }

int64 VexKit_Noise::Hash(int64 S, int64 XP, int64 YP) { return (S ^ XP ^ YP) * 0x27d4eb2d1609b5dfLL; }
int64 VexKit_Noise::Hash(int64 S, int64 XP, int64 YP, int64 ZP) { return (S ^ XP ^ YP ^ ZP) * 0x27d4eb2d1609b5dfLL; }

double VexKit_Noise::ValCoord(int64 S, int64 XP, int64 YP) {
	int64 H = Hash(S, XP, YP); H *= H; H ^= H << 32;
	return H * (1.0 / TNumericLimits<int64>::Max());
}

double VexKit_Noise::ValCoord(int64 S, int64 XP, int64 YP, int64 ZP) {
	int64 H = Hash(S, XP, YP, ZP); H *= H; H ^= H << 32;
	return H * (1.0 / TNumericLimits<int64>::Max());
}

double VexKit_Noise::GradCoord2D(int64 S, int64 XP, int64 YP, double Xd, double Yd) const {
	int64 H = Hash(S, XP, YP); H ^= H >> 32;
	return NoiseHelpers::Grad2(H & 255, Xd, Yd);
}

double VexKit_Noise::GradCoord3D(int64 S, int64 XP, int64 YP, int64 ZP, double Xd, double Yd, double Zd) const {
	int64 H = Hash(S, XP, YP, ZP); H ^= H >> 32;
	return NoiseHelpers::Grad3(H & 255, Xd, Yd, Zd);
}

double VexKit_Noise::GetNoise2D(double X, double Y) const {
	X *= Frequency; Y *= Frequency;
	switch (FractalType) {
	case EFractalType::FBm: return GenFractalFBm2D(X, Y);
	case EFractalType::Ridged: return GenFractalRidged2D(X, Y);
	case EFractalType::PingPong: return GenFractalPingPong2D(X, Y);
	default: return GenNoiseSingle2D(Seed, X, Y);
	}
}

double VexKit_Noise::GetNoise3D(double X, double Y, double Z) const {
	X *= Frequency; Y *= Frequency; Z *= Frequency;
	switch (FractalType) {
	case EFractalType::FBm: return GenFractalFBm3D(X, Y, Z);
	case EFractalType::Ridged: return GenFractalRidged3D(X, Y, Z);
	case EFractalType::PingPong: return GenFractalPingPong3D(X, Y, Z);
	default: return GenNoiseSingle3D(Seed, X, Y, Z);
	}
}

double VexKit_Noise::GenNoiseSingle2D(int64 S, double X, double Y) const {
	switch (NoiseType) {
	case ENoiseType::Perlin: return GenPerlinNoise2D(S, X, Y);
	case ENoiseType::Simplex: case ENoiseType::SparseConvolution: case ENoiseType::Alligator: return GenSimplexNoise2D(S, X, Y);
	case ENoiseType::WorleyCellularF1: case ENoiseType::WorleyCellularF2MinusF1:
	case ENoiseType::ManhattanCellularF1: case ENoiseType::ManhattanCellularF2MinusF1:
	case ENoiseType::ChebyshevCellularF1: case ENoiseType::ChebyshevCellularF2MinusF1: return GenCellularNoise2D(S, X, Y);
	default: return GenValueNoise2D(S, X, Y);
	}
}

double VexKit_Noise::GenNoiseSingle3D(int64 S, double X, double Y, double Z) const {
	switch (NoiseType) {
	case ENoiseType::Perlin: return GenPerlinNoise3D(S, X, Y, Z);
	case ENoiseType::Simplex: case ENoiseType::SparseConvolution: case ENoiseType::Alligator: return GenSimplexNoise3D(S, X, Y, Z);
	case ENoiseType::WorleyCellularF1: case ENoiseType::WorleyCellularF2MinusF1:
	case ENoiseType::ManhattanCellularF1: case ENoiseType::ManhattanCellularF2MinusF1:
	case ENoiseType::ChebyshevCellularF1: case ENoiseType::ChebyshevCellularF2MinusF1: return GenCellularNoise3D(S, X, Y, Z);
	default: return GenValueNoise3D(S, X, Y, Z);
	}
}

double VexKit_Noise::GenPerlinNoise2D(int64 S, double X, double Y) const {
	using namespace NoiseHelpers;
	double Xfl = FMath::FloorToDouble(X), Yfl = FMath::FloorToDouble(Y);
	int32 Xi = ((int32)Xfl + (S & 255)) & 255, Yi = ((int32)Yfl + ((S >> 8) & 255)) & 255;
	double Xf = X - Xfl, Yf = Y - Yfl;
	const int32* P = Perm;
	int32 AA = P[Xi] + Yi, BA = P[Xi + 1] + Yi;
	double U = Smooth(Xf), V = Smooth(Yf);
	return Lerp(Lerp(Grad2(P[AA], Xf, Yf), Grad2(P[BA], Xf-1, Yf), U),
	            Lerp(Grad2(P[AA+1], Xf, Yf-1), Grad2(P[BA+1], Xf-1, Yf-1), U), V);
}

double VexKit_Noise::GenPerlinNoise3D(int64 S, double X, double Y, double Z) const {
	using namespace NoiseHelpers;
	double Xfl = FMath::FloorToDouble(X), Yfl = FMath::FloorToDouble(Y), Zfl = FMath::FloorToDouble(Z);
	int32 Xi = ((int32)Xfl + (S & 255)) & 255, Yi = ((int32)Yfl + ((S >> 8) & 255)) & 255, Zi = ((int32)Zfl + ((S >> 16) & 255)) & 255;
	double Xf = X - Xfl, Yf = Y - Yfl, Zf = Z - Zfl;
	const int32* P = Perm;
	int32 A = P[Xi] + Yi, AA = P[A] + Zi, AB = P[A + 1] + Zi, B = P[Xi + 1] + Yi, BA = P[B] + Zi, BB = P[B + 1] + Zi;
	double U = Smooth(Xf), V = Smooth(Yf), W = Smooth(Zf);
	return FMath::Clamp(0.97 * Lerp(
		Lerp(Lerp(Grad3(P[AA], Xf, Yf, Zf), Grad3(P[BA], Xf-1, Yf, Zf), U),
		     Lerp(Grad3(P[AB], Xf, Yf-1, Zf), Grad3(P[BB], Xf-1, Yf-1, Zf), U), V),
		Lerp(Lerp(Grad3(P[AA+1], Xf, Yf, Zf-1), Grad3(P[BA+1], Xf-1, Yf, Zf-1), U),
		     Lerp(Grad3(P[AB+1], Xf, Yf-1, Zf-1), Grad3(P[BB+1], Xf-1, Yf-1, Zf-1), U), V), W), -1.0, 1.0);
}

double VexKit_Noise::GenSimplexNoise2D(int64 S, double X, double Y) const {
	const double G2 = (3.0 - 1.7320508075688772935) / 6.0;
	double Sk = (X + Y) * 0.366025403;
	int64 I = FastFloor(X + Sk), J = FastFloor(Y + Sk);
	double T = (I + J) * G2, X0 = X - (I - T), Y0 = Y - (J - T);
	int64 I1 = X0 > Y0 ? 1 : 0, J1 = X0 > Y0 ? 0 : 1;
	double X1 = X0 - I1 + G2, Y1 = Y0 - J1 + G2, X2 = X0 - 1.0 + 2.0 * G2, Y2 = Y0 - 1.0 + 2.0 * G2;
	double N0 = 0, N1 = 0, N2 = 0;
	double T0 = 0.5 - X0*X0 - Y0*Y0; if (T0 >= 0) { T0 *= T0; N0 = T0 * T0 * GradCoord2D(S, I * PrimeX, J * PrimeY, X0, Y0); }
	double T1 = 0.5 - X1*X1 - Y1*Y1; if (T1 >= 0) { T1 *= T1; N1 = T1 * T1 * GradCoord2D(S, (I + I1) * PrimeX, (J + J1) * PrimeY, X1, Y1); }
	double T2 = 0.5 - X2*X2 - Y2*Y2; if (T2 >= 0) { T2 *= T2; N2 = T2 * T2 * GradCoord2D(S, (I + 1) * PrimeX, (J + 1) * PrimeY, X2, Y2); }
	return (N0 + N1 + N2) * 99.20689070704672;
}

double VexKit_Noise::GenSimplexNoise3D(int64 S, double X, double Y, double Z) const {
	double Sk = (X + Y + Z) * (1.0 / 3.0);
	int64 I = FastFloor(X + Sk), J = FastFloor(Y + Sk), K = FastFloor(Z + Sk);
	double T = (I + J + K) * (1.0 / 6.0), X0 = X - (I - T), Y0 = Y - (J - T), Z0 = Z - (K - T);
	int64 I1, J1, K1, I2, J2, K2;
	if (X0 >= Y0) {
		if (Y0 >= Z0) { I1=1;J1=0;K1=0;I2=1;J2=1;K2=0; } else if (X0 >= Z0) { I1=1;J1=0;K1=0;I2=1;J2=0;K2=1; } else { I1=0;J1=0;K1=1;I2=1;J2=0;K2=1; }
	} else {
		if (Y0 < Z0) { I1=0;J1=0;K1=1;I2=0;J2=1;K2=1; } else if (X0 < Z0) { I1=0;J1=1;K1=0;I2=0;J2=1;K2=1; } else { I1=0;J1=1;K1=0;I2=1;J2=1;K2=0; }
	}
	double X1 = X0 - I1 + (1.0/6.0), Y1 = Y0 - J1 + (1.0/6.0), Z1 = Z0 - K1 + (1.0/6.0);
	double X2 = X0 - I2 + (2.0/6.0), Y2 = Y0 - J2 + (2.0/6.0), Z2 = Z0 - K2 + (2.0/6.0);
	double X3 = X0 - 1.0 + 0.5, Y3 = Y0 - 1.0 + 0.5, Z3 = Z0 - 1.0 + 0.5;
	double N0=0, N1=0, N2=0, N3=0;
	double T0 = 0.6 - X0*X0 - Y0*Y0 - Z0*Z0; if (T0 >= 0) { T0 *= T0; N0 = T0 * T0 * GradCoord3D(S, I * PrimeX, J * PrimeY, K * PrimeZ, X0, Y0, Z0); }
	double T1 = 0.6 - X1*X1 - Y1*Y1 - Z1*Z1; if (T1 >= 0) { T1 *= T1; N1 = T1 * T1 * GradCoord3D(S, (I+I1) * PrimeX, (J+J1) * PrimeY, (K+K1) * PrimeZ, X1, Y1, Z1); }
	double T2 = 0.6 - X2*X2 - Y2*Y2 - Z2*Z2; if (T2 >= 0) { T2 *= T2; N2 = T2 * T2 * GradCoord3D(S, (I+I2) * PrimeX, (J+J2) * PrimeY, (K+K2) * PrimeZ, X2, Y2, Z2); }
	double T3 = 0.6 - X3*X3 - Y3*Y3 - Z3*Z3; if (T3 >= 0) { T3 *= T3; N3 = T3 * T3 * GradCoord3D(S, (I+1) * PrimeX, (J+1) * PrimeY, (K+1) * PrimeZ, X3, Y3, Z3); }
	return (N0 + N1 + N2 + N3) * 32.0;
}

double VexKit_Noise::GenValueNoise2D(int64 S, double X, double Y) const {
	int64 X0 = FastFloor(X), Y0 = FastFloor(Y);
	double Xs = InterpQuintic(X - X0), Ys = InterpQuintic(Y - Y0);
	X0 *= PrimeX; Y0 *= PrimeY;
	return Lerp(Lerp(ValCoord(S, X0, Y0), ValCoord(S, X0 + PrimeX, Y0), Xs),
	            Lerp(ValCoord(S, X0, Y0 + PrimeY), ValCoord(S, X0 + PrimeX, Y0 + PrimeY), Xs), Ys);
}

double VexKit_Noise::GenValueNoise3D(int64 S, double X, double Y, double Z) const {
	int64 X0 = FastFloor(X), Y0 = FastFloor(Y), Z0 = FastFloor(Z);
	double Xs = InterpQuintic(X - X0), Ys = InterpQuintic(Y - Y0), Zs = InterpQuintic(Z - Z0);
	X0 *= PrimeX; Y0 *= PrimeY; Z0 *= PrimeZ;
	int64 X1 = X0 + PrimeX, Y1 = Y0 + PrimeY, Z1 = Z0 + PrimeZ;
	return Lerp(Lerp(Lerp(ValCoord(S,X0,Y0,Z0), ValCoord(S,X1,Y0,Z0), Xs), Lerp(ValCoord(S,X0,Y1,Z0), ValCoord(S,X1,Y1,Z0), Xs), Ys),
	            Lerp(Lerp(ValCoord(S,X0,Y0,Z1), ValCoord(S,X1,Y0,Z1), Xs), Lerp(ValCoord(S,X0,Y1,Z1), ValCoord(S,X1,Y1,Z1), Xs), Ys), Zs);
}

double VexKit_Noise::GenCellularNoise2D(int64 S, double X, double Y) const {
	int64 XR = FastFloor(X), YR = FastFloor(Y);
	double D0 = 1e10, D1 = 1e10;
	bool bManhattan = NoiseType == ENoiseType::ManhattanCellularF1 || NoiseType == ENoiseType::ManhattanCellularF2MinusF1;
	bool bChebyshev = NoiseType == ENoiseType::ChebyshevCellularF1 || NoiseType == ENoiseType::ChebyshevCellularF2MinusF1;
	for (int64 XI = XR - 1; XI <= XR + 1; XI++) {
		for (int64 YI = YR - 1; YI <= YR + 1; YI++) {
			int64 H = Hash(S, XI * PrimeX, YI * PrimeY);
			double VX = XI - X + (H & 0xFFFFFFFF) / 4294967296.0 * CellularJitter;
			double VY = YI - Y + ((H >> 32) & 0xFFFFFFFF) / 4294967296.0 * CellularJitter;
			double D = bManhattan ? FMath::Abs(VX) + FMath::Abs(VY) : (bChebyshev ? FMath::Max(FMath::Abs(VX), FMath::Abs(VY)) : VX*VX + VY*VY);
			if (D < D0) { D1 = D0; D0 = D; } else if (D < D1) { D1 = D; }
		}
	}
	bool bF2 = NoiseType == ENoiseType::WorleyCellularF2MinusF1 || NoiseType == ENoiseType::ManhattanCellularF2MinusF1 || NoiseType == ENoiseType::ChebyshevCellularF2MinusF1;
	return bF2 ? (D1 - D0) - 1.0 : D0 - 1.0;
}

double VexKit_Noise::GenCellularNoise3D(int64 S, double X, double Y, double Z) const {
	int64 XR = FastFloor(X), YR = FastFloor(Y), ZR = FastFloor(Z);
	double D0 = 1e10, D1 = 1e10;
	bool bManhattan = NoiseType == ENoiseType::ManhattanCellularF1 || NoiseType == ENoiseType::ManhattanCellularF2MinusF1;
	bool bChebyshev = NoiseType == ENoiseType::ChebyshevCellularF1 || NoiseType == ENoiseType::ChebyshevCellularF2MinusF1;
	for (int64 XI = XR - 1; XI <= XR + 1; XI++) {
		for (int64 YI = YR - 1; YI <= YR + 1; YI++) {
			for (int64 ZI = ZR - 1; ZI <= ZR + 1; ZI++) {
				int64 H = Hash(S, XI * PrimeX, YI * PrimeY, ZI * PrimeZ);
				double VX = XI - X + (H & 0x1FFFFF) / 2097152.0 * CellularJitter;
				double VY = YI - Y + ((H >> 21) & 0x1FFFFF) / 2097152.0 * CellularJitter;
				double VZ = ZI - Z + ((H >> 42) & 0x1FFFFF) / 2097152.0 * CellularJitter;
				double D = bManhattan ? FMath::Abs(VX)+FMath::Abs(VY)+FMath::Abs(VZ) : (bChebyshev ? FMath::Max3(FMath::Abs(VX),FMath::Abs(VY),FMath::Abs(VZ)) : VX*VX+VY*VY+VZ*VZ);
				if (D < D0) { D1 = D0; D0 = D; } else if (D < D1) { D1 = D; }
			}
		}
	}
	bool bF2 = NoiseType == ENoiseType::WorleyCellularF2MinusF1 || NoiseType == ENoiseType::ManhattanCellularF2MinusF1 || NoiseType == ENoiseType::ChebyshevCellularF2MinusF1;
	return bF2 ? (D1 - D0) - 1.0 : D0 - 1.0;
}

double VexKit_Noise::GenFractalFBm2D(double X, double Y) const {
	double Sum = GenNoiseSingle2D(Seed, X, Y), Amp = 1.0;
	for (int32 i = 1; i < Octaves; i++) { X *= Lacunarity; Y *= Lacunarity; Amp *= Gain; Sum += GenNoiseSingle2D(Seed + i, X, Y) * Amp; }
	return Sum * FractalBounding;
}

double VexKit_Noise::GenFractalFBm3D(double X, double Y, double Z) const {
	double Sum = GenNoiseSingle3D(Seed, X, Y, Z), Amp = 1.0;
	for (int32 i = 1; i < Octaves; i++) { X *= Lacunarity; Y *= Lacunarity; Z *= Lacunarity; Amp *= Gain; Sum += GenNoiseSingle3D(Seed + i, X, Y, Z) * Amp; }
	return Sum * FractalBounding;
}

double VexKit_Noise::GenFractalRidged2D(double X, double Y) const {
	double Sum = 0, Amp = 1.0;
	for (int32 i = 0; i < Octaves; i++) { Sum += (1.0 - FMath::Abs(GenNoiseSingle2D(Seed + i, X, Y))) * Amp; X *= Lacunarity; Y *= Lacunarity; Amp *= Gain; }
	return Sum * FractalBounding;
}

double VexKit_Noise::GenFractalRidged3D(double X, double Y, double Z) const {
	double Sum = 0, Amp = 1.0;
	for (int32 i = 0; i < Octaves; i++) { Sum += (1.0 - FMath::Abs(GenNoiseSingle3D(Seed + i, X, Y, Z))) * Amp; X *= Lacunarity; Y *= Lacunarity; Z *= Lacunarity; Amp *= Gain; }
	return Sum * FractalBounding;
}

double VexKit_Noise::GenFractalPingPong2D(double X, double Y) const {
	double Sum = PingPong((GenNoiseSingle2D(Seed, X, Y) + 1.0) * 0.5), Amp = 1.0;
	for (int32 i = 1; i < Octaves; i++) { X *= Lacunarity; Y *= Lacunarity; Amp *= Gain; Sum += PingPong((GenNoiseSingle2D(Seed + i, X, Y) + 1.0) * 0.5) * Amp; }
	return Sum * FractalBounding;
}

double VexKit_Noise::GenFractalPingPong3D(double X, double Y, double Z) const {
	double Sum = PingPong((GenNoiseSingle3D(Seed, X, Y, Z) + 1.0) * 0.5), Amp = 1.0;
	for (int32 i = 1; i < Octaves; i++) { X *= Lacunarity; Y *= Lacunarity; Z *= Lacunarity; Amp *= Gain; Sum += PingPong((GenNoiseSingle3D(Seed + i, X, Y, Z) + 1.0) * 0.5) * Amp; }
	return Sum * FractalBounding;
}

void VexKit_Noise::DomainWarp2D(double& X, double& Y) const { DomainWarpSingle2D(X, Y); }
void VexKit_Noise::DomainWarp3D(double& X, double& Y, double& Z) const { DomainWarpSingle3D(X, Y, Z); }

void VexKit_Noise::DomainWarpSingle2D(double& X, double& Y) const {
	using namespace NoiseHelpers;
	double Xs = X * Frequency, Ys = Y * Frequency;
	int64 Xfl = FastFloor(Xs), Yfl = FastFloor(Ys);
	double Xf = Xs - Xfl, Yf = Ys - Yfl;
	int32 Xi = ((int32)Xfl + (Seed & 255)) & 255, Yi = ((int32)Yfl + ((Seed >> 8) & 255)) & 255;
	double U = Smooth(Xf), V = Smooth(Yf);
	const int32* P = Perm;
	int32 AA = P[Xi] + Yi, BA = P[Xi + 1] + Yi;
	double WX = Lerp(Lerp(Grad2(P[AA], Xf, Yf), Grad2(P[BA], Xf-1, Yf), U), Lerp(Grad2(P[AA+1], Xf, Yf-1), Grad2(P[BA+1], Xf-1, Yf-1), U), V);
	double WY = Lerp(Lerp(Grad2(P[AA]+1, Xf, Yf), Grad2(P[BA]+1, Xf-1, Yf), U), Lerp(Grad2(P[AA+1]+1, Xf, Yf-1), Grad2(P[BA+1]+1, Xf-1, Yf-1), U), V);
	X += WX * 50.0; Y += WY * 50.0;
}

void VexKit_Noise::DomainWarpSingle3D(double& X, double& Y, double& Z) const {
	using namespace NoiseHelpers;
	double Xs = X * Frequency, Ys = Y * Frequency, Zs = Z * Frequency;
	int64 Xfl = FastFloor(Xs), Yfl = FastFloor(Ys), Zfl = FastFloor(Zs);
	double Xf = Xs - Xfl, Yf = Ys - Yfl, Zf = Zs - Zfl;
	int32 Xi = ((int32)Xfl + (Seed & 255)) & 255, Yi = ((int32)Yfl + ((Seed >> 8) & 255)) & 255, Zi = ((int32)Zfl + ((Seed >> 16) & 255)) & 255;
	double U = Smooth(Xf), V = Smooth(Yf), W = Smooth(Zf);
	const int32* P = Perm;
	int32 A = P[Xi] + Yi, AA = P[A] + Zi, AB = P[A + 1] + Zi, B = P[Xi + 1] + Yi, BA = P[B] + Zi, BB = P[B + 1] + Zi;
	auto Interp3D = [&](int32 Off) {
		return Lerp(Lerp(Lerp(Grad3(P[AA]+Off, Xf, Yf, Zf), Grad3(P[BA]+Off, Xf-1, Yf, Zf), U),
		                 Lerp(Grad3(P[AB]+Off, Xf, Yf-1, Zf), Grad3(P[BB]+Off, Xf-1, Yf-1, Zf), U), V),
		            Lerp(Lerp(Grad3(P[AA+1]+Off, Xf, Yf, Zf-1), Grad3(P[BA+1]+Off, Xf-1, Yf, Zf-1), U),
		                 Lerp(Grad3(P[AB+1]+Off, Xf, Yf-1, Zf-1), Grad3(P[BB+1]+Off, Xf-1, Yf-1, Zf-1), U), V), W);
	};
	X += Interp3D(0) * 50.0; Y += Interp3D(1) * 50.0; Z += Interp3D(2) * 50.0;
}

double VexKit_Noise::QuickNoise2D(double X, double Y, ENoiseType Type) { VexKit_Noise N(1337); N.SetNoiseType(Type); return N.GetNoise2D(X, Y); }
double VexKit_Noise::QuickNoise3D(double X, double Y, double Z, ENoiseType Type) { VexKit_Noise N(1337); N.SetNoiseType(Type); return N.GetNoise3D(X, Y, Z); }

}
