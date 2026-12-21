#include "VexKitNode/VexKitNodePolyWire.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodePolyWire::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;

	const auto& Param = InNode.Parameter.Get<FVexKitNodePolyWireParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	FVexKit_SpinLock Lock;
	
	// 收集所有polyline
	struct FWireData
	{
		int64 PrimId;
		TArray<int64> Points;
		TArray<FVector> Positions;
		bool bClosed;
	};
	TArray<FWireData> Wires;
	
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem);
		if (Type != EVexKit_PrimitiveType::POLYLINE && Type != EVexKit_PrimitiveType::POLYGON) return;
		
		TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
		if (Pts.Num() < 2) return;
		
		FWireData Data;
		Data.PrimId = VCI.SourceElem;
		Data.Points = Pts;
		Data.Positions = GetP_Batch(VCI, Pts);
		Data.bClosed = (Type == EVexKit_PrimitiveType::POLYGON) || (Pts.Num() > 2 && Pts[0] == Pts.Last());
		
		// 获取半径缩放属性
		UE::TScopeLock ScopeLock(Lock);
		Wires.Add(MoveTemp(Data));
	});
	Ctx.Reset();

	// 清除原有几何体并创建管状几何体
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		// 删除原有prims
		for (const FWireData& Wire : Wires)
			RemovePrim(VCI, Wire.PrimId, true);
		
		const int32 Divs = Param.Divisions;
		const double Radius = Param.WireRadius;
		const double AngleStep = 2.0 * PI / Divs;
		
		for (const FWireData& Wire : Wires)
		{
			const int32 NumPts = Wire.Positions.Num();
			if (NumPts < 2) continue;
			
			// 计算每个点的方向和up向量
			TArray<FVector> Tangents;
			TArray<FVector> Normals;
			TArray<FVector> Binormals;
			Tangents.SetNum(NumPts);
			Normals.SetNum(NumPts);
			Binormals.SetNum(NumPts);
			
			for (int32 I = 0; I < NumPts; I++)
			{
				FVector T;
				if (Wire.bClosed)
				{
					int32 Prev = (I - 1 + NumPts) % NumPts;
					int32 Next = (I + 1) % NumPts;
					T = (Wire.Positions[Next] - Wire.Positions[Prev]).GetSafeNormal();
				}
				else
				{
					if (I == 0)
						T = (Wire.Positions[1] - Wire.Positions[0]).GetSafeNormal();
					else if (I == NumPts - 1)
						T = (Wire.Positions[NumPts - 1] - Wire.Positions[NumPts - 2]).GetSafeNormal();
					else
						T = (Wire.Positions[I + 1] - Wire.Positions[I - 1]).GetSafeNormal();
				}
				
				if (T.IsNearlyZero()) T = FVector::ForwardVector;
				Tangents[I] = T;
				
				// 计算初始法线
				FVector Up = FVector::UpVector;
				if (FMath::Abs(FVector::DotProduct(T, Up)) > 0.99)
					Up = FVector::ForwardVector;
				
				Normals[I] = FVector::CrossProduct(T, Up).GetSafeNormal();
				Binormals[I] = FVector::CrossProduct(T, Normals[I]).GetSafeNormal();
			}
			
			// 最小化扭转（parallel transport）
			for (int32 I = 1; I < NumPts; I++)
			{
				FVector T0 = Tangents[I - 1];
				FVector T1 = Tangents[I];
				FVector Axis = FVector::CrossProduct(T0, T1);
				
				if (Axis.SizeSquared() > SMALL_NUMBER)
				{
					Axis.Normalize();
					double Angle = FMath::Acos(FMath::Clamp(FVector::DotProduct(T0, T1), -1.0, 1.0));
					FQuat Rot(Axis, Angle);
					Normals[I] = Rot.RotateVector(Normals[I - 1]);
					Binormals[I] = FVector::CrossProduct(Tangents[I], Normals[I]).GetSafeNormal();
				}
				else
				{
					Normals[I] = Normals[I - 1];
					Binormals[I] = Binormals[I - 1];
				}
			}
			
			// 计算关节缩放（防止锐角塌陷）
			TArray<double> JointScales;
			JointScales.SetNum(NumPts);
			for (int32 I = 0; I < NumPts; I++)
			{
				JointScales[I] = 1.0;
				if (Param.bPreventJointBuckling && NumPts > 2)
				{
					int32 Prev = (I - 1 + NumPts) % NumPts;
					int32 Next = (I + 1) % NumPts;
					
					if (!Wire.bClosed && (I == 0 || I == NumPts - 1))
					{
						JointScales[I] = 1.0;
					}
					else
					{
						FVector D1 = (Wire.Positions[I] - Wire.Positions[Prev]).GetSafeNormal();
						FVector D2 = (Wire.Positions[Next] - Wire.Positions[I]).GetSafeNormal();
						double Dot = FVector::DotProduct(D1, D2);
						double Angle = FMath::Acos(FMath::Clamp(Dot, -1.0, 1.0));
						double Scale = 1.0 / FMath::Max(FMath::Cos(Angle * 0.5), 0.1);
						JointScales[I] = FMath::Min(Scale, Param.MaxJointScale);
					}
				}
			}
			
			// 创建管状顶点
			TArray<TArray<int64>> RingPoints; // [SegmentIndex][DivisionIndex]
			RingPoints.SetNum(NumPts);
			
			for (int32 I = 0; I < NumPts; I++)
			{
				RingPoints[I].SetNum(Divs);
				double R = Radius * JointScales[I];
				
				// 检查是否有半径缩放属性
				if (!Param.RadiusScaleAttrib.IsEmpty())
				{
					double Scale = GetPointAttrib<double>(VCI, Param.RadiusScaleAttrib, Wire.Points[I]);
					if (Scale > 0) R *= Scale;
				}
				
				for (int32 J = 0; J < Divs; J++)
				{
					double Angle = J * AngleStep;
					FVector Offset = Normals[I] * FMath::Cos(Angle) + Binormals[I] * FMath::Sin(Angle);
					FVector Pos = Wire.Positions[I] + Offset * R;
					RingPoints[I][J] = AddPoint(VCI, Pos);
				}
			}
			
			// 创建管壁面（注意顶点顺序确保法线朝外）
			int32 LoopEnd = Wire.bClosed ? NumPts : NumPts - 1;
			for (int32 I = 0; I < LoopEnd; I++)
			{
				int32 Next = (I + 1) % NumPts;
				for (int32 J = 0; J < Divs; J++)
				{
					int32 JNext = (J + 1) % Divs;
					// 顶点顺序：逆时针确保法线朝外
					TArray<int64> QuadPts = {
						RingPoints[I][J],
						RingPoints[Next][J],
						RingPoints[Next][JNext],
						RingPoints[I][JNext]
					};
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, QuadPts);
				}
			}
			
			// 封闭端点
			if (Param.bCapEnds && !Wire.bClosed)
			{
				// 起始端
				int64 StartCenter = AddPoint(VCI, Wire.Positions[0]);
				for (int32 J = 0; J < Divs; J++)
				{
					int32 JNext = (J + 1) % Divs;
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {StartCenter, RingPoints[0][JNext], RingPoints[0][J]});
				}
				
				// 末端
				int64 EndCenter = AddPoint(VCI, Wire.Positions.Last());
				for (int32 J = 0; J < Divs; J++)
				{
					int32 JNext = (J + 1) % Divs;
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {EndCenter, RingPoints.Last()[J], RingPoints.Last()[JNext]});
				}
			}
		}
	});
	
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
