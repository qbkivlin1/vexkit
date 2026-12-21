// Copyright VexKit. All Rights Reserved.
#pragma once

#include "CoreMinimal.h"
#include "VexKitType.h"

// ============================================================================
// 矩阵函数
// ============================================================================

template<typename TMat>
struct TVexMatrix {
	static void Determinant(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& M = *static_cast<TMat*>(Args[1]);
		Ret = M.Determinant();
	}
	
	static void Inverse(TArray<void*>& Args) {
		auto& Ret = *static_cast<TMat*>(Args[0]);
		const auto& M = *static_cast<TMat*>(Args[1]);
		Ret = M.Inverse();
	}
	
	static void Transpose(TArray<void*>& Args) {
		auto& Ret = *static_cast<TMat*>(Args[0]);
		const auto& M = *static_cast<TMat*>(Args[1]);
		Ret = M.Transpose();
	}
	
	static void Trace(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& M = *static_cast<TMat*>(Args[1]);
		if constexpr (std::is_same_v<TMat, FVexKit_Mat2>) {
			Ret = M.XPlane.X + M.YPlane.Y;
		} else if constexpr (std::is_same_v<TMat, FVexKit_Mat3>) {
			Ret = M.XPlane.X + M.YPlane.Y + M.ZPlane.Z;
		} else if constexpr (std::is_same_v<TMat, FVexKit_Mat4>) {
			Ret = M.XPlane.X + M.YPlane.Y + M.ZPlane.Z + M.WPlane.W;
		}
	}
};

// 矩阵分量访问
struct TVexMatComp {
	static void GetComp2(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& M = *static_cast<FVexKit_Mat2*>(Args[1]);
		const auto& Row = *static_cast<int64*>(Args[2]);
		const auto& Col = *static_cast<int64*>(Args[3]);
		if (Row == 0) Ret = (Col == 0) ? M.XPlane.X : M.XPlane.Y;
		else Ret = (Col == 0) ? M.YPlane.X : M.YPlane.Y;
	}
	
	static void GetComp3(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& M = *static_cast<FVexKit_Mat3*>(Args[1]);
		const auto& Row = *static_cast<int64*>(Args[2]);
		const auto& Col = *static_cast<int64*>(Args[3]);
		const FVector* Rows[] = { &M.XPlane, &M.YPlane, &M.ZPlane };
		int32 R = FMath::Clamp(static_cast<int32>(Row), 0, 2);
		int32 C = FMath::Clamp(static_cast<int32>(Col), 0, 2);
		Ret = (*Rows[R])[C];
	}
	
	static void GetComp4(TArray<void*>& Args) {
		auto& Ret = *static_cast<double*>(Args[0]);
		const auto& M = *static_cast<FVexKit_Mat4*>(Args[1]);
		const auto& Row = *static_cast<int64*>(Args[2]);
		const auto& Col = *static_cast<int64*>(Args[3]);
		const FVector4* Rows[] = { &M.XPlane, &M.YPlane, &M.ZPlane, &M.WPlane };
		int32 R = FMath::Clamp(static_cast<int32>(Row), 0, 3);
		int32 C = FMath::Clamp(static_cast<int32>(Col), 0, 3);
		Ret = (*Rows[R])[C];
	}
	
	static void SetComp2(TArray<void*>& Args) {
		auto& M = *static_cast<FVexKit_Mat2*>(Args[0]);
		const auto& Row = *static_cast<int64*>(Args[1]);
		const auto& Col = *static_cast<int64*>(Args[2]);
		const auto& Val = *static_cast<double*>(Args[3]);
		if (Row == 0) { if (Col == 0) M.XPlane.X = Val; else M.XPlane.Y = Val; }
		else { if (Col == 0) M.YPlane.X = Val; else M.YPlane.Y = Val; }
	}
	
	static void SetComp3(TArray<void*>& Args) {
		auto& M = *static_cast<FVexKit_Mat3*>(Args[0]);
		const auto& Row = *static_cast<int64*>(Args[1]);
		const auto& Col = *static_cast<int64*>(Args[2]);
		const auto& Val = *static_cast<double*>(Args[3]);
		FVector* Rows[] = { &M.XPlane, &M.YPlane, &M.ZPlane };
		int32 R = FMath::Clamp(static_cast<int32>(Row), 0, 2);
		int32 C = FMath::Clamp(static_cast<int32>(Col), 0, 2);
		(*Rows[R])[C] = Val;
	}
	
	static void SetComp4(TArray<void*>& Args) {
		auto& M = *static_cast<FVexKit_Mat4*>(Args[0]);
		const auto& Row = *static_cast<int64*>(Args[1]);
		const auto& Col = *static_cast<int64*>(Args[2]);
		const auto& Val = *static_cast<double*>(Args[3]);
		FVector4* Rows[] = { &M.XPlane, &M.YPlane, &M.ZPlane, &M.WPlane };
		int32 R = FMath::Clamp(static_cast<int32>(Row), 0, 3);
		int32 C = FMath::Clamp(static_cast<int32>(Col), 0, 3);
		(*Rows[R])[C] = Val;
	}
};

// 外积
struct TVexOuterProduct {
	static void Vec2(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVexKit_Mat2*>(Args[0]);
		const auto& A = *static_cast<FVector2D*>(Args[1]);
		const auto& B = *static_cast<FVector2D*>(Args[2]);
		Ret.XPlane = FVector2D(A.X * B.X, A.X * B.Y);
		Ret.YPlane = FVector2D(A.Y * B.X, A.Y * B.Y);
	}
	
	static void Vec3(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVexKit_Mat3*>(Args[0]);
		const auto& A = *static_cast<FVector*>(Args[1]);
		const auto& B = *static_cast<FVector*>(Args[2]);
		Ret.XPlane = FVector(A.X * B.X, A.X * B.Y, A.X * B.Z);
		Ret.YPlane = FVector(A.Y * B.X, A.Y * B.Y, A.Y * B.Z);
		Ret.ZPlane = FVector(A.Z * B.X, A.Z * B.Y, A.Z * B.Z);
	}
	
	static void Vec4(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVexKit_Mat4*>(Args[0]);
		const auto& A = *static_cast<FVector4*>(Args[1]);
		const auto& B = *static_cast<FVector4*>(Args[2]);
		Ret.XPlane = FVector4(A.X * B.X, A.X * B.Y, A.X * B.Z, A.X * B.W);
		Ret.YPlane = FVector4(A.Y * B.X, A.Y * B.Y, A.Y * B.Z, A.Y * B.W);
		Ret.ZPlane = FVector4(A.Z * B.X, A.Z * B.Y, A.Z * B.Z, A.Z * B.W);
		Ret.WPlane = FVector4(A.W * B.X, A.W * B.Y, A.W * B.Z, A.W * B.W);
	}
};

// 单位矩阵
struct TVexIdentity {
	static void Identity2(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVexKit_Mat2*>(Args[0]);
		Ret.XPlane = FVector2D(1.0, 0.0);
		Ret.YPlane = FVector2D(0.0, 1.0);
	}
	
	static void Identity3(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVexKit_Mat3*>(Args[0]);
		Ret.XPlane = FVector(1.0, 0.0, 0.0);
		Ret.YPlane = FVector(0.0, 1.0, 0.0);
		Ret.ZPlane = FVector(0.0, 0.0, 1.0);
	}
	
	static void Identity4(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVexKit_Mat4*>(Args[0]);
		Ret.XPlane = FVector4(1.0, 0.0, 0.0, 0.0);
		Ret.YPlane = FVector4(0.0, 1.0, 0.0, 0.0);
		Ret.ZPlane = FVector4(0.0, 0.0, 1.0, 0.0);
		Ret.WPlane = FVector4(0.0, 0.0, 0.0, 1.0);
	}
};

// 变换矩阵构造
struct TVexTransform {
	static void Rotate3(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVexKit_Mat3*>(Args[0]);
		const auto& Angle = *static_cast<double*>(Args[1]);
		const auto& Axis = *static_cast<FVector*>(Args[2]);
		FVector A = Axis.GetSafeNormal();
		double C = FMath::Cos(Angle), S = FMath::Sin(Angle), T = 1.0 - C;
		Ret.XPlane = FVector(T*A.X*A.X + C, T*A.X*A.Y + S*A.Z, T*A.X*A.Z - S*A.Y);
		Ret.YPlane = FVector(T*A.X*A.Y - S*A.Z, T*A.Y*A.Y + C, T*A.Y*A.Z + S*A.X);
		Ret.ZPlane = FVector(T*A.X*A.Z + S*A.Y, T*A.Y*A.Z - S*A.X, T*A.Z*A.Z + C);
	}
	
	static void Rotate4(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVexKit_Mat4*>(Args[0]);
		const auto& Angle = *static_cast<double*>(Args[1]);
		const auto& Axis = *static_cast<FVector*>(Args[2]);
		FVector A = Axis.GetSafeNormal();
		double C = FMath::Cos(Angle), S = FMath::Sin(Angle), T = 1.0 - C;
		Ret.XPlane = FVector4(T*A.X*A.X + C, T*A.X*A.Y + S*A.Z, T*A.X*A.Z - S*A.Y, 0.0);
		Ret.YPlane = FVector4(T*A.X*A.Y - S*A.Z, T*A.Y*A.Y + C, T*A.Y*A.Z + S*A.X, 0.0);
		Ret.ZPlane = FVector4(T*A.X*A.Z + S*A.Y, T*A.Y*A.Z - S*A.X, T*A.Z*A.Z + C, 0.0);
		Ret.WPlane = FVector4(0.0, 0.0, 0.0, 1.0);
	}
	
	static void Scale3(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVexKit_Mat3*>(Args[0]);
		const auto& S = *static_cast<FVector*>(Args[1]);
		Ret.XPlane = FVector(S.X, 0.0, 0.0);
		Ret.YPlane = FVector(0.0, S.Y, 0.0);
		Ret.ZPlane = FVector(0.0, 0.0, S.Z);
	}
	
	static void Scale4(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVexKit_Mat4*>(Args[0]);
		const auto& S = *static_cast<FVector*>(Args[1]);
		Ret.XPlane = FVector4(S.X, 0.0, 0.0, 0.0);
		Ret.YPlane = FVector4(0.0, S.Y, 0.0, 0.0);
		Ret.ZPlane = FVector4(0.0, 0.0, S.Z, 0.0);
		Ret.WPlane = FVector4(0.0, 0.0, 0.0, 1.0);
	}
	
	static void Translate4(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVexKit_Mat4*>(Args[0]);
		const auto& T = *static_cast<FVector*>(Args[1]);
		Ret.XPlane = FVector4(1.0, 0.0, 0.0, 0.0);
		Ret.YPlane = FVector4(0.0, 1.0, 0.0, 0.0);
		Ret.ZPlane = FVector4(0.0, 0.0, 1.0, 0.0);
		Ret.WPlane = FVector4(T.X, T.Y, T.Z, 1.0);
	}
	
	static void MakeTransform(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVexKit_Mat4*>(Args[0]);
		const auto& Translate = *static_cast<FVector*>(Args[1]);
		const auto& Rotate = *static_cast<FVector*>(Args[2]);
		const auto& Scale = *static_cast<FVector*>(Args[3]);
		
		double Cx = FMath::Cos(Rotate.X), Sx = FMath::Sin(Rotate.X);
		double Cy = FMath::Cos(Rotate.Y), Sy = FMath::Sin(Rotate.Y);
		double Cz = FMath::Cos(Rotate.Z), Sz = FMath::Sin(Rotate.Z);
		
		Ret.XPlane = FVector4(Cy*Cz*Scale.X, Cy*Sz*Scale.X, -Sy*Scale.X, 0.0);
		Ret.YPlane = FVector4((Sx*Sy*Cz - Cx*Sz)*Scale.Y, (Sx*Sy*Sz + Cx*Cz)*Scale.Y, Sx*Cy*Scale.Y, 0.0);
		Ret.ZPlane = FVector4((Cx*Sy*Cz + Sx*Sz)*Scale.Z, (Cx*Sy*Sz - Sx*Cz)*Scale.Z, Cx*Cy*Scale.Z, 0.0);
		Ret.WPlane = FVector4(Translate.X, Translate.Y, Translate.Z, 1.0);
	}
	
	static void LookAt(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVexKit_Mat3*>(Args[0]);
		const auto& From = *static_cast<FVector*>(Args[1]);
		const auto& To = *static_cast<FVector*>(Args[2]);
		const auto& Up = *static_cast<FVector*>(Args[3]);
		
		FVector Z = (To - From).GetSafeNormal();
		FVector X = FVector::CrossProduct(Up, Z).GetSafeNormal();
		FVector Y = FVector::CrossProduct(Z, X);
		
		Ret.XPlane = X;
		Ret.YPlane = Y;
		Ret.ZPlane = Z;
	}
	
	static void Dihedral(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVexKit_Mat3*>(Args[0]);
		const auto& A = *static_cast<FVector*>(Args[1]);
		const auto& B = *static_cast<FVector*>(Args[2]);
		
		FVector An = A.GetSafeNormal();
		FVector Bn = B.GetSafeNormal();
		FVector Axis = FVector::CrossProduct(An, Bn);
		double AxisLen = Axis.Size();
		
		if (AxisLen < SMALL_NUMBER) {
			if (FVector::DotProduct(An, Bn) > 0) {
				Ret.XPlane = FVector(1, 0, 0);
				Ret.YPlane = FVector(0, 1, 0);
				Ret.ZPlane = FVector(0, 0, 1);
			} else {
				FVector Perp = FMath::Abs(An.X) < 0.9 ? FVector::CrossProduct(An, FVector(1,0,0)).GetSafeNormal() : FVector::CrossProduct(An, FVector(0,1,0)).GetSafeNormal();
				Ret.XPlane = FVector(2*Perp.X*Perp.X - 1, 2*Perp.X*Perp.Y, 2*Perp.X*Perp.Z);
				Ret.YPlane = FVector(2*Perp.X*Perp.Y, 2*Perp.Y*Perp.Y - 1, 2*Perp.Y*Perp.Z);
				Ret.ZPlane = FVector(2*Perp.X*Perp.Z, 2*Perp.Y*Perp.Z, 2*Perp.Z*Perp.Z - 1);
			}
		} else {
			Axis /= AxisLen;
			double C = FVector::DotProduct(An, Bn);
			double S = AxisLen;
			double T = 1.0 - C;
			Ret.XPlane = FVector(T*Axis.X*Axis.X + C, T*Axis.X*Axis.Y + S*Axis.Z, T*Axis.X*Axis.Z - S*Axis.Y);
			Ret.YPlane = FVector(T*Axis.X*Axis.Y - S*Axis.Z, T*Axis.Y*Axis.Y + C, T*Axis.Y*Axis.Z + S*Axis.X);
			Ret.ZPlane = FVector(T*Axis.X*Axis.Z + S*Axis.Y, T*Axis.Y*Axis.Z - S*Axis.X, T*Axis.Z*Axis.Z + C);
		}
	}
	
	static void PTransform3(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& P = *static_cast<FVector*>(Args[1]);
		const auto& M = *static_cast<FVexKit_Mat3*>(Args[2]);
		Ret = FVector(
			P.X * M.XPlane.X + P.Y * M.YPlane.X + P.Z * M.ZPlane.X,
			P.X * M.XPlane.Y + P.Y * M.YPlane.Y + P.Z * M.ZPlane.Y,
			P.X * M.XPlane.Z + P.Y * M.YPlane.Z + P.Z * M.ZPlane.Z
		);
	}
	
	static void PTransform4(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& P = *static_cast<FVector*>(Args[1]);
		const auto& M = *static_cast<FVexKit_Mat4*>(Args[2]);
		double W = P.X * M.XPlane.W + P.Y * M.YPlane.W + P.Z * M.ZPlane.W + M.WPlane.W;
		Ret = FVector(
			(P.X * M.XPlane.X + P.Y * M.YPlane.X + P.Z * M.ZPlane.X + M.WPlane.X) / W,
			(P.X * M.XPlane.Y + P.Y * M.YPlane.Y + P.Z * M.ZPlane.Y + M.WPlane.Y) / W,
			(P.X * M.XPlane.Z + P.Y * M.YPlane.Z + P.Z * M.ZPlane.Z + M.WPlane.Z) / W
		);
	}
	
	static void VTransform3(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& V = *static_cast<FVector*>(Args[1]);
		const auto& M = *static_cast<FVexKit_Mat3*>(Args[2]);
		Ret = FVector(
			V.X * M.XPlane.X + V.Y * M.YPlane.X + V.Z * M.ZPlane.X,
			V.X * M.XPlane.Y + V.Y * M.YPlane.Y + V.Z * M.ZPlane.Y,
			V.X * M.XPlane.Z + V.Y * M.YPlane.Z + V.Z * M.ZPlane.Z
		);
	}
	
	static void VTransform4(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& V = *static_cast<FVector*>(Args[1]);
		const auto& M = *static_cast<FVexKit_Mat4*>(Args[2]);
		Ret = FVector(
			V.X * M.XPlane.X + V.Y * M.YPlane.X + V.Z * M.ZPlane.X,
			V.X * M.XPlane.Y + V.Y * M.YPlane.Y + V.Z * M.ZPlane.Y,
			V.X * M.XPlane.Z + V.Y * M.YPlane.Z + V.Z * M.ZPlane.Z
		);
	}
	
	static void NTransform3(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& N = *static_cast<FVector*>(Args[1]);
		const auto& M = *static_cast<FVexKit_Mat3*>(Args[2]);
		Ret = FVector(
			N.X * M.XPlane.X + N.Y * M.XPlane.Y + N.Z * M.XPlane.Z,
			N.X * M.YPlane.X + N.Y * M.YPlane.Y + N.Z * M.YPlane.Z,
			N.X * M.ZPlane.X + N.Y * M.ZPlane.Y + N.Z * M.ZPlane.Z
		);
		Ret = Ret.GetSafeNormal();
	}
	
	static void NTransform4(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& N = *static_cast<FVector*>(Args[1]);
		const auto& M = *static_cast<FVexKit_Mat4*>(Args[2]);
		Ret = FVector(
			N.X * M.XPlane.X + N.Y * M.XPlane.Y + N.Z * M.XPlane.Z,
			N.X * M.YPlane.X + N.Y * M.YPlane.Y + N.Z * M.YPlane.Z,
			N.X * M.ZPlane.X + N.Y * M.ZPlane.Y + N.Z * M.ZPlane.Z
		);
		Ret = Ret.GetSafeNormal();
	}
};

// ============================================================================
// 四元数函数 (使用 FVector4 存储: x, y, z, w)
// ============================================================================

struct TVexQuaternion {
	static void FromAxisAngle(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector4*>(Args[0]);
		const auto& Angle = *static_cast<double*>(Args[1]);
		const auto& Axis = *static_cast<FVector*>(Args[2]);
		FQuat Q(Axis.GetSafeNormal(), Angle);
		Ret = FVector4(Q.X, Q.Y, Q.Z, Q.W);
	}
	
	static void FromMatrix3(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector4*>(Args[0]);
		const auto& M = *static_cast<FVexKit_Mat3*>(Args[1]);
		FMatrix FM = FMatrix::Identity;
		FM.M[0][0] = M.XPlane.X; FM.M[0][1] = M.XPlane.Y; FM.M[0][2] = M.XPlane.Z;
		FM.M[1][0] = M.YPlane.X; FM.M[1][1] = M.YPlane.Y; FM.M[1][2] = M.YPlane.Z;
		FM.M[2][0] = M.ZPlane.X; FM.M[2][1] = M.ZPlane.Y; FM.M[2][2] = M.ZPlane.Z;
		FQuat Q = FM.ToQuat();
		Ret = FVector4(Q.X, Q.Y, Q.Z, Q.W);
	}
	
	static void ToMatrix3(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVexKit_Mat3*>(Args[0]);
		const auto& Q = *static_cast<FVector4*>(Args[1]);
		FQuat Quat(Q.X, Q.Y, Q.Z, Q.W);
		FMatrix M = FRotationMatrix::Make(Quat);
		Ret.XPlane = FVector(M.M[0][0], M.M[0][1], M.M[0][2]);
		Ret.YPlane = FVector(M.M[1][0], M.M[1][1], M.M[1][2]);
		Ret.ZPlane = FVector(M.M[2][0], M.M[2][1], M.M[2][2]);
	}
	
	static void ToMatrix4(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVexKit_Mat4*>(Args[0]);
		const auto& Q = *static_cast<FVector4*>(Args[1]);
		FQuat Quat(Q.X, Q.Y, Q.Z, Q.W);
		FMatrix M = FRotationMatrix::Make(Quat);
		Ret.XPlane = FVector4(M.M[0][0], M.M[0][1], M.M[0][2], 0.0);
		Ret.YPlane = FVector4(M.M[1][0], M.M[1][1], M.M[1][2], 0.0);
		Ret.ZPlane = FVector4(M.M[2][0], M.M[2][1], M.M[2][2], 0.0);
		Ret.WPlane = FVector4(0.0, 0.0, 0.0, 1.0);
	}
	
	static void Multiply(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector4*>(Args[0]);
		const auto& Q1 = *static_cast<FVector4*>(Args[1]);
		const auto& Q2 = *static_cast<FVector4*>(Args[2]);
		FQuat A(Q1.X, Q1.Y, Q1.Z, Q1.W);
		FQuat B(Q2.X, Q2.Y, Q2.Z, Q2.W);
		FQuat R = A * B;
		Ret = FVector4(R.X, R.Y, R.Z, R.W);
	}
	
	static void Invert(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector4*>(Args[0]);
		const auto& Q = *static_cast<FVector4*>(Args[1]);
		FQuat Quat(Q.X, Q.Y, Q.Z, Q.W);
		FQuat Inv = Quat.Inverse();
		Ret = FVector4(Inv.X, Inv.Y, Inv.Z, Inv.W);
	}
	
	static void Slerp(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector4*>(Args[0]);
		const auto& Q1 = *static_cast<FVector4*>(Args[1]);
		const auto& Q2 = *static_cast<FVector4*>(Args[2]);
		const auto& T = *static_cast<double*>(Args[3]);
		FQuat A(Q1.X, Q1.Y, Q1.Z, Q1.W);
		FQuat B(Q2.X, Q2.Y, Q2.Z, Q2.W);
		FQuat R = FQuat::Slerp(A, B, T);
		Ret = FVector4(R.X, R.Y, R.Z, R.W);
	}
	
	static void FromEuler(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector4*>(Args[0]);
		const auto& E = *static_cast<FVector*>(Args[1]);
		FRotator Rot(FMath::RadiansToDegrees(E.Y), FMath::RadiansToDegrees(E.Z), FMath::RadiansToDegrees(E.X));
		FQuat Q = Rot.Quaternion();
		Ret = FVector4(Q.X, Q.Y, Q.Z, Q.W);
	}
	
	static void ToEuler(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Q = *static_cast<FVector4*>(Args[1]);
		FQuat Quat(Q.X, Q.Y, Q.Z, Q.W);
		FRotator Rot = Quat.Rotator();
		Ret = FVector(FMath::DegreesToRadians(Rot.Roll), FMath::DegreesToRadians(Rot.Pitch), FMath::DegreesToRadians(Rot.Yaw));
	}
	
	static void RotateVector(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& Q = *static_cast<FVector4*>(Args[1]);
		const auto& V = *static_cast<FVector*>(Args[2]);
		FQuat Quat(Q.X, Q.Y, Q.Z, Q.W);
		Ret = Quat.RotateVector(V);
	}
};

// ============================================================================
// 高级变换函数
// ============================================================================

struct TVexTransformAdvanced {
	// cracktransform(mat4) - 分解变换矩阵为平移、旋转、缩放
	static void CrackTransform(TArray<void*>& Args) {
		auto& RetT = *static_cast<FVector*>(Args[0]);
		auto& RetR = *static_cast<FVector*>(Args[1]);
		auto& RetS = *static_cast<FVector*>(Args[2]);
		const auto& M = *static_cast<FVexKit_Mat4*>(Args[3]);
		
		// 提取平移
		RetT = FVector(M.WPlane.X, M.WPlane.Y, M.WPlane.Z);
		
		// 提取缩放
		RetS.X = FVector(M.XPlane.X, M.XPlane.Y, M.XPlane.Z).Size();
		RetS.Y = FVector(M.YPlane.X, M.YPlane.Y, M.YPlane.Z).Size();
		RetS.Z = FVector(M.ZPlane.X, M.ZPlane.Y, M.ZPlane.Z).Size();
		
		// 提取旋转 (欧拉角)
		FVector X = FVector(M.XPlane.X, M.XPlane.Y, M.XPlane.Z) / FMath::Max(RetS.X, SMALL_NUMBER);
		FVector Y = FVector(M.YPlane.X, M.YPlane.Y, M.YPlane.Z) / FMath::Max(RetS.Y, SMALL_NUMBER);
		FVector Z = FVector(M.ZPlane.X, M.ZPlane.Y, M.ZPlane.Z) / FMath::Max(RetS.Z, SMALL_NUMBER);
		
		RetR.Y = FMath::Asin(-X.Z);
		if (FMath::Abs(X.Z) < 0.99999) {
			RetR.X = FMath::Atan2(Y.Z, Z.Z);
			RetR.Z = FMath::Atan2(X.Y, X.X);
		} else {
			RetR.X = FMath::Atan2(-Z.Y, Y.Y);
			RetR.Z = 0.0;
		}
	}
	
	// polardecomp(mat3) - 极分解: M = R * S
	static void PolarDecomp(TArray<void*>& Args) {
		auto& RetR = *static_cast<FVexKit_Mat3*>(Args[0]);
		auto& RetS = *static_cast<FVexKit_Mat3*>(Args[1]);
		const auto& M = *static_cast<FVexKit_Mat3*>(Args[2]);
		
		// 简化的极分解实现 (迭代法)
		RetR = M;
		for (int32 I = 0; I < 10; ++I) {
			FVexKit_Mat3 RInvT = RetR.Inverse().Transpose();
			RetR.XPlane = (RetR.XPlane + RInvT.XPlane) * 0.5;
			RetR.YPlane = (RetR.YPlane + RInvT.YPlane) * 0.5;
			RetR.ZPlane = (RetR.ZPlane + RInvT.ZPlane) * 0.5;
		}
		
		// S = R^T * M
		FVexKit_Mat3 RT = RetR.Transpose();
		RetS.XPlane = FVector(
			RT.XPlane.X * M.XPlane.X + RT.XPlane.Y * M.YPlane.X + RT.XPlane.Z * M.ZPlane.X,
			RT.XPlane.X * M.XPlane.Y + RT.XPlane.Y * M.YPlane.Y + RT.XPlane.Z * M.ZPlane.Y,
			RT.XPlane.X * M.XPlane.Z + RT.XPlane.Y * M.YPlane.Z + RT.XPlane.Z * M.ZPlane.Z
		);
		RetS.YPlane = FVector(
			RT.YPlane.X * M.XPlane.X + RT.YPlane.Y * M.YPlane.X + RT.YPlane.Z * M.ZPlane.X,
			RT.YPlane.X * M.XPlane.Y + RT.YPlane.Y * M.YPlane.Y + RT.YPlane.Z * M.ZPlane.Y,
			RT.YPlane.X * M.XPlane.Z + RT.YPlane.Y * M.YPlane.Z + RT.YPlane.Z * M.ZPlane.Z
		);
		RetS.ZPlane = FVector(
			RT.ZPlane.X * M.XPlane.X + RT.ZPlane.Y * M.YPlane.X + RT.ZPlane.Z * M.ZPlane.X,
			RT.ZPlane.X * M.XPlane.Y + RT.ZPlane.Y * M.YPlane.Y + RT.ZPlane.Z * M.ZPlane.Y,
			RT.ZPlane.X * M.XPlane.Z + RT.ZPlane.Y * M.YPlane.Z + RT.ZPlane.Z * M.ZPlane.Z
		);
	}
	
	// eigenvalues(mat3) - 计算特征值 (简化版)
	static void Eigenvalues(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVector*>(Args[0]);
		const auto& M = *static_cast<FVexKit_Mat3*>(Args[1]);
		
		// 使用特征多项式求解
		double A = -(M.XPlane.X + M.YPlane.Y + M.ZPlane.Z);
		double B = M.XPlane.X*M.YPlane.Y + M.YPlane.Y*M.ZPlane.Z + M.ZPlane.Z*M.XPlane.X
			- M.XPlane.Y*M.YPlane.X - M.YPlane.Z*M.ZPlane.Y - M.ZPlane.X*M.XPlane.Z;
		double C = -M.Determinant();
		
		// Cardano公式求解三次方程
		double P = B - A*A/3.0;
		double Q = 2.0*A*A*A/27.0 - A*B/3.0 + C;
		double D = Q*Q/4.0 + P*P*P/27.0;
		
		if (D > 0) {
			double SqrtD = FMath::Sqrt(D);
			double U = FMath::Pow(FMath::Abs(-Q/2.0 + SqrtD), 1.0/3.0) * FMath::Sign(-Q/2.0 + SqrtD);
			double V = FMath::Pow(FMath::Abs(-Q/2.0 - SqrtD), 1.0/3.0) * FMath::Sign(-Q/2.0 - SqrtD);
			Ret.X = U + V - A/3.0;
			Ret.Y = Ret.Z = 0.0;
		} else {
			double R = FMath::Sqrt(-P*P*P/27.0);
			double Phi = FMath::Acos(-Q/(2.0*R)) / 3.0;
			double M2 = 2.0 * FMath::Pow(R, 1.0/3.0);
			Ret.X = M2 * FMath::Cos(Phi) - A/3.0;
			Ret.Y = M2 * FMath::Cos(Phi - 2.0*PI/3.0) - A/3.0;
			Ret.Z = M2 * FMath::Cos(Phi - 4.0*PI/3.0) - A/3.0;
		}
	}
	
	// diagonalizesymmetric(mat3) - 对称矩阵对角化
	static void DiagonalizeSymmetric(TArray<void*>& Args) {
		auto& RetD = *static_cast<FVexKit_Mat3*>(Args[0]);
		auto& RetV = *static_cast<FVexKit_Mat3*>(Args[1]);
		const auto& M = *static_cast<FVexKit_Mat3*>(Args[2]);
		
		// 简化实现: 使用Jacobi迭代
		RetV.XPlane = FVector(1, 0, 0);
		RetV.YPlane = FVector(0, 1, 0);
		RetV.ZPlane = FVector(0, 0, 1);
		
		RetD = M;
		for (int32 Iter = 0; Iter < 20; ++Iter) {
			// 找最大非对角元素
			double MaxVal = 0;
			int32 P = 0, Q = 1;
			double Vals[3][3] = {
				{RetD.XPlane.X, RetD.XPlane.Y, RetD.XPlane.Z},
				{RetD.YPlane.X, RetD.YPlane.Y, RetD.YPlane.Z},
				{RetD.ZPlane.X, RetD.ZPlane.Y, RetD.ZPlane.Z}
			};
			for (int32 I = 0; I < 3; ++I) {
				for (int32 J = I+1; J < 3; ++J) {
					if (FMath::Abs(Vals[I][J]) > MaxVal) {
						MaxVal = FMath::Abs(Vals[I][J]);
						P = I; Q = J;
					}
				}
			}
			if (MaxVal < 1e-10) break;
			
			// Jacobi旋转
			double Theta = 0.5 * FMath::Atan2(2.0*Vals[P][Q], Vals[Q][Q] - Vals[P][P]);
			double C = FMath::Cos(Theta), S = FMath::Sin(Theta);
			
			// 更新D
			double Dpp = C*C*Vals[P][P] - 2*S*C*Vals[P][Q] + S*S*Vals[Q][Q];
			double Dqq = S*S*Vals[P][P] + 2*S*C*Vals[P][Q] + C*C*Vals[Q][Q];
			Vals[P][Q] = Vals[Q][P] = 0;
			Vals[P][P] = Dpp;
			Vals[Q][Q] = Dqq;
			
			RetD.XPlane = FVector(Vals[0][0], Vals[0][1], Vals[0][2]);
			RetD.YPlane = FVector(Vals[1][0], Vals[1][1], Vals[1][2]);
			RetD.ZPlane = FVector(Vals[2][0], Vals[2][1], Vals[2][2]);
		}
	}
	
	// instance(pos, normal, scale, up) - 创建实例变换矩阵
	static void Instance(TArray<void*>& Args) {
		auto& Ret = *static_cast<FVexKit_Mat4*>(Args[0]);
		const auto& Pos = *static_cast<FVector*>(Args[1]);
		const auto& N = *static_cast<FVector*>(Args[2]);
		const auto& Scale = *static_cast<FVector*>(Args[3]);
		const auto& Up = *static_cast<FVector*>(Args[4]);
		
		FVector Z = N.GetSafeNormal();
		FVector X = FVector::CrossProduct(Up, Z).GetSafeNormal();
		if (X.IsNearlyZero()) X = FVector::CrossProduct(FVector(0, 1, 0), Z).GetSafeNormal();
		FVector Y = FVector::CrossProduct(Z, X);
		
		Ret.XPlane = FVector4(X.X * Scale.X, X.Y * Scale.X, X.Z * Scale.X, 0);
		Ret.YPlane = FVector4(Y.X * Scale.Y, Y.Y * Scale.Y, Y.Z * Scale.Y, 0);
		Ret.ZPlane = FVector4(Z.X * Scale.Z, Z.Y * Scale.Z, Z.Z * Scale.Z, 0);
		Ret.WPlane = FVector4(Pos.X, Pos.Y, Pos.Z, 1);
	}
};
