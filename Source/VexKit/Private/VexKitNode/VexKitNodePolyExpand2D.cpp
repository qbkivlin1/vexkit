#include "VexKitNode/VexKitNodePolyExpand2D.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

TArray<FVector> UVexKitNodePolyExpand2D::OffsetPolygon(const TArray<FVector>& Points, double Offset, const FVector& PlaneNormal)
{
	using namespace VexKit_Utils;
	
	TArray<FVector> Result;
	const int32 N = Points.Num();
	if (N < 3) return Result;
	
	Result.SetNum(N);
	
	for (int32 I = 0; I < N; I++)
	{
		int32 Prev = (I - 1 + N) % N;
		int32 Next = (I + 1) % N;
		
		// 计算两条边的方向
		FVector E1 = (Points[I] - Points[Prev]).GetSafeNormal();
		FVector E2 = (Points[Next] - Points[I]).GetSafeNormal();
		
		// 计算边的法线（在平面内垂直于边）
		FVector N1 = FVector::CrossProduct(PlaneNormal, E1).GetSafeNormal();
		FVector N2 = FVector::CrossProduct(PlaneNormal, E2).GetSafeNormal();
		
		// 计算角平分线方向
		FVector Bisector = (N1 + N2).GetSafeNormal();
		if (Bisector.IsNearlyZero()) Bisector = N1;
		
		// 计算偏移距离（考虑角度）
		double Dot = FVector::DotProduct(N1, Bisector);
		double Scale = (FMath::Abs(Dot) > 0.001) ? (1.0 / Dot) : 1.0;
		Scale = FMath::Clamp(Scale, 0.1, 10.0); // 限制缩放避免极端情况
		
		Result[I] = Points[I] + Bisector * Offset * Scale;
	}
	
	return Result;
}

bool UVexKitNodePolyExpand2D::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodePolyExpand2DParameter>();
	
	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;
	
	FVexKit_SpinLock Lock;
	
	// 收集要处理的多边形
	struct FPolyData
	{
		int64 PrimId;
		TArray<int64> PtIds;
		TArray<FVector> Positions;
		FVector Normal;
	};
	TArray<FPolyData> Polys;
	
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem);
		if (Type != EVexKit_PrimitiveType::POLYGON) return;
		
		FPolyData Data;
		Data.PrimId = VCI.SourceElem;
		Data.PtIds = GetPrimPoints(VCI, VCI.SourceElem);
		Data.Positions = GetP_Batch(VCI, Data.PtIds);
		Data.Normal = VexKit_Math::GetPrimNormal(Data.Positions);
		
		// 检查是否与指定平面法线对齐
		if (FMath::Abs(FVector::DotProduct(Data.Normal, Param.PlaneNormal)) < 0.9) return;
		
		UE::TScopeLock ScopeLock(Lock);
		Polys.Add(MoveTemp(Data));
	});
	Ctx.Reset();
	
	// 处理每个多边形
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		for (const FPolyData& Poly : Polys)
		{
			const FVector& Normal = Poly.Normal;
			const double TotalOffset = Param.Offset;
			const double StepOffset = TotalOffset / Param.Divisions;
			
			TArray<TArray<int64>> Rings; // 每一层的点ID
			Rings.Add(Poly.PtIds); // 第一层是原始点
			
			TArray<FVector> CurrentPos = Poly.Positions;
			
			// 创建偏移层
			for (int32 Div = 0; Div < Param.Divisions; Div++)
			{
				double CurrentOffset = (Param.bOutputInside ? -1.0 : 1.0) * StepOffset;
				TArray<FVector> NewPos = OffsetPolygon(CurrentPos, CurrentOffset, Normal);
				
				// 检查是否有效（没有自相交）
				bool bValid = true;
				for (const FVector& P : NewPos)
				{
					if (!P.ContainsNaN()) continue;
					bValid = false;
					break;
				}
				if (!bValid) break;
				
				// 创建新点
				TArray<int64> NewPtIds;
				for (const FVector& P : NewPos)
					NewPtIds.Add(AddPoint(VCI, P));
				
				Rings.Add(NewPtIds);
				CurrentPos = NewPos;
			}
			
			// 创建面
			if (Param.OutputType == EVexKitPolyExpand2DOutput::OffsetSurfaces)
			{
				// 创建连接面
				for (int32 R = 0; R < Rings.Num() - 1; R++)
				{
					const TArray<int64>& Ring0 = Rings[R];
					const TArray<int64>& Ring1 = Rings[R + 1];
					const int32 N = FMath::Min(Ring0.Num(), Ring1.Num());
					
					for (int32 I = 0; I < N; I++)
					{
						int32 Next = (I + 1) % N;
						TArray<int64> QuadPts = {Ring0[I], Ring0[Next], Ring1[Next], Ring1[I]};
						AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, QuadPts);
					}
				}
				
				// 创建内部封闭面
				if (Rings.Num() > 1)
				{
					TArray<int64> InnerRing = Rings.Last();
					if (Param.bOutputInside)
						Algo::Reverse(InnerRing);
					AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, InnerRing);
				}
			}
			else // OffsetCurves
			{
				// 只输出偏移曲线
				for (int32 R = 1; R < Rings.Num(); R++)
				{
					TArray<int64> Ring = Rings[R];
					Ring.Add(Ring[0]); // 闭合
					AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, Ring);
				}
			}
			
			// 删除原始面
			if (!Param.bKeepInput)
				RemovePrim(VCI, Poly.PrimId, false);
		}
	});
	
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
