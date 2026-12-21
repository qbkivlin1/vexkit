#include "VexKitNode/VexKitNodeOrientationAlongCurve.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeOrientationAlongCurve::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeOrientationAlongCurveParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.CurveGroup.IsEmpty() && !ParseGroup(Param.CurveGroup, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	// 收集每条曲线的点信息
	struct FCurveData
	{
		int64 PrimId;
		TArray<int64> Points;
		TArray<FVector> Positions;
		bool bIsClosed;
	};
	TArray<FCurveData> Curves;
	FVexKit_SpinLock Lock;

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, VCI.SourceElem);
		if (PrimType != EVexKit_PrimitiveType::POLYLINE && PrimType != EVexKit_PrimitiveType::POLYGON)
			return;

		FCurveData Data;
		Data.PrimId = VCI.SourceElem;
		Data.Points = GetPrimPoints(VCI, VCI.SourceElem);
		Data.Positions = GetP_Batch(VCI, Data.Points);
		Data.bIsClosed = (PrimType == EVexKit_PrimitiveType::POLYGON);

		UE::TScopeLock ScopeLock(Lock);
		Curves.Add(MoveTemp(Data));
	});
	Ctx.Reset();

	// 计算每个点的方向框架
	TMap<int64, FVector> PointTangents;
	TMap<int64, FVector> PointNormals;
	TMap<int64, FVector> PointBitangents;
	TMap<int64, FVector4> PointQuaternions;

	for (const FCurveData& Curve : Curves)
	{
		const int32 NumPts = Curve.Points.Num();
		if (NumPts < 2) continue;

		TArray<FVector> Tangents;
		Tangents.SetNum(NumPts);

		// 计算切线
		for (int32 I = 0; I < NumPts; I++)
		{
			FVector T = FVector::ZeroVector;

			switch (Param.TangentType)
			{
			case EVexKitTangentType::AverageOfEdgeDirections:
				{
					FVector Prev = FVector::ZeroVector, Next = FVector::ZeroVector;
					if (I > 0 || Curve.bIsClosed)
					{
						int32 PrevI = (I - 1 + NumPts) % NumPts;
						Prev = (Curve.Positions[I] - Curve.Positions[PrevI]).GetSafeNormal();
					}
					if (I < NumPts - 1 || Curve.bIsClosed)
					{
						int32 NextI = (I + 1) % NumPts;
						Next = (Curve.Positions[NextI] - Curve.Positions[I]).GetSafeNormal();
					}
					T = (Prev + Next).GetSafeNormal();
					if (T.IsNearlyZero()) T = Prev.IsNearlyZero() ? Next : Prev;
				}
				break;

			case EVexKitTangentType::CentralDifference:
				{
					if (Curve.bIsClosed || (I > 0 && I < NumPts - 1))
					{
						int32 PrevI = (I - 1 + NumPts) % NumPts;
						int32 NextI = (I + 1) % NumPts;
						T = (Curve.Positions[NextI] - Curve.Positions[PrevI]).GetSafeNormal();
					}
					else if (I == 0)
						T = (Curve.Positions[1] - Curve.Positions[0]).GetSafeNormal();
					else
						T = (Curve.Positions[NumPts-1] - Curve.Positions[NumPts-2]).GetSafeNormal();
				}
				break;

			case EVexKitTangentType::PreviousEdge:
				{
					if (I > 0)
						T = (Curve.Positions[I] - Curve.Positions[I-1]).GetSafeNormal();
					else if (Curve.bIsClosed)
						T = (Curve.Positions[0] - Curve.Positions[NumPts-1]).GetSafeNormal();
					else
						T = (Curve.Positions[1] - Curve.Positions[0]).GetSafeNormal();
				}
				break;

			case EVexKitTangentType::NextEdge:
				{
					if (I < NumPts - 1)
						T = (Curve.Positions[I+1] - Curve.Positions[I]).GetSafeNormal();
					else if (Curve.bIsClosed)
						T = (Curve.Positions[0] - Curve.Positions[NumPts-1]).GetSafeNormal();
					else
						T = (Curve.Positions[NumPts-1] - Curve.Positions[NumPts-2]).GetSafeNormal();
				}
				break;

			case EVexKitTangentType::ZAxis:
				T = FVector::UpVector;
				break;
			}

			if (T.IsNearlyZero()) T = FVector::ForwardVector;
			Tangents[I] = T;
		}

		// 外推末端切线
		if (Param.bExtrapolateEndTangents && !Curve.bIsClosed && NumPts >= 3)
		{
			// 根据前两条边推断起点切线
			FVector E0 = (Curve.Positions[1] - Curve.Positions[0]).GetSafeNormal();
			FVector E1 = (Curve.Positions[2] - Curve.Positions[1]).GetSafeNormal();
			Tangents[0] = (E0 * 2.0 - E1).GetSafeNormal();
			if (Tangents[0].IsNearlyZero()) Tangents[0] = E0;

			// 根据后两条边推断终点切线
			FVector En1 = (Curve.Positions[NumPts-1] - Curve.Positions[NumPts-2]).GetSafeNormal();
			FVector En2 = (Curve.Positions[NumPts-2] - Curve.Positions[NumPts-3]).GetSafeNormal();
			Tangents[NumPts-1] = (En1 * 2.0 - En2).GetSafeNormal();
			if (Tangents[NumPts-1].IsNearlyZero()) Tangents[NumPts-1] = En1;
		}

		// 计算法线和副法线
		FVector PrevUp = FVector::ZeroVector;
		for (int32 I = 0; I < NumPts; I++)
		{
			FVector T = Tangents[I];
			FVector Up;

			// 确定目标上向量
			switch (Param.TargetUpVector)
			{
			case EVexKitTargetUpVector::CurveNormal:
				{
					// 使用曲率方向
					if (Curve.bIsClosed || (I > 0 && I < NumPts - 1))
					{
						int32 PrevI = (I - 1 + NumPts) % NumPts;
						int32 NextI = (I + 1) % NumPts;
						FVector TPrev = (Curve.Positions[I] - Curve.Positions[PrevI]).GetSafeNormal();
						FVector TNext = (Curve.Positions[NextI] - Curve.Positions[I]).GetSafeNormal();
						Up = FVector::CrossProduct(TPrev, TNext);
						if (Up.IsNearlyZero()) Up = Param.CustomUpVector;
					}
					else
						Up = Param.CustomUpVector;
				}
				break;

			case EVexKitTargetUpVector::Attribute:
				// 属性模式需要在wrangle中处理
				Up = Param.CustomUpVector;
				break;

			case EVexKitTargetUpVector::Custom:
			default:
				Up = Param.CustomUpVector;
				break;
			}

			// 确保上向量与切线不平行
			if (FMath::Abs(FVector::DotProduct(T, Up)) > 0.99)
				Up = FMath::Abs(FVector::DotProduct(T, FVector::UpVector)) < 0.99 ? 
				     FVector::UpVector : FVector::ForwardVector;

			// 使用最小旋转保持方向连续性
			if (Param.bMakeClosedCurveOrientationsContinuous && !PrevUp.IsNearlyZero())
			{
				FVector Projected = Up - T * FVector::DotProduct(Up, T);
				FVector PrevProjected = PrevUp - T * FVector::DotProduct(PrevUp, T);
				if (!PrevProjected.IsNearlyZero())
				{
					PrevProjected.Normalize();
					if (FVector::DotProduct(Projected, PrevProjected) < 0)
						Up = -Up;
				}
			}

			// 计算正交坐标系
			FVector B = FVector::CrossProduct(T, Up).GetSafeNormal();
			FVector N = FVector::CrossProduct(B, T).GetSafeNormal();

			// 应用附加旋转
			if (!FMath::IsNearlyZero(Param.Roll) || !FMath::IsNearlyZero(Param.Yaw) || !FMath::IsNearlyZero(Param.Pitch))
			{
				FQuat RollQ = FQuat(T, FMath::DegreesToRadians(Param.Roll));
				FQuat YawQ = FQuat(N, FMath::DegreesToRadians(Param.Yaw));
				FQuat PitchQ = FQuat(B, FMath::DegreesToRadians(Param.Pitch));
				FQuat Combined = RollQ * YawQ * PitchQ;
				
				T = Combined.RotateVector(T);
				N = Combined.RotateVector(N);
				B = Combined.RotateVector(B);
			}

			PrevUp = N;

			int64 PtId = Curve.Points[I];
			PointTangents.Add(PtId, T);
			PointNormals.Add(PtId, N);
			PointBitangents.Add(PtId, B);

			if (Param.bOutputQuaternion)
			{
				FMatrix RotMatrix = FMatrix::Identity;
				RotMatrix.SetAxes(&B, &T, &N);
				FQuat Q = RotMatrix.ToQuat();
				PointQuaternions.Add(PtId, FVector4(Q.X, Q.Y, Q.Z, Q.W));
			}
		}
	}

	// 写入属性
	Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
	{
		int64 PtId = VCI.SourceElem;

		// 如果使用属性上向量，这里需要重新计算
		if (Param.TargetUpVector == EVexKitTargetUpVector::Attribute)
		{
			FVector AttrUp = GetPointAttrib<FVector>(VCI, Param.UpVectorAttribute, PtId);
			if (!AttrUp.IsNearlyZero())
			{
				FVector* T = PointTangents.Find(PtId);
				if (T)
				{
					FVector B = FVector::CrossProduct(*T, AttrUp).GetSafeNormal();
					FVector N = FVector::CrossProduct(B, *T).GetSafeNormal();
					PointNormals.Add(PtId, N);
					PointBitangents.Add(PtId, B);
				}
			}
		}

		if (Param.bOutputTangent)
			if (FVector* T = PointTangents.Find(PtId))
				SetPointAttrib(VCI, Param.TangentName, PtId, *T);

		if (Param.bOutputNormal)
			if (FVector* N = PointNormals.Find(PtId))
				SetPointAttrib(VCI, Param.NormalName, PtId, *N);

		if (Param.bOutputBitangent)
			if (FVector* B = PointBitangents.Find(PtId))
				SetPointAttrib(VCI, Param.BitangentName, PtId, *B);

		if (Param.bOutputQuaternion)
			if (FVector4* Q = PointQuaternions.Find(PtId))
				SetPointAttrib(VCI, Param.QuaternionName, PtId, *Q);
	});
	Ctx.Commit();

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
