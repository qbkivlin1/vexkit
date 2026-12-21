#include "VexKitNode/VexKitNodePolyLoft.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

int32 UVexKitNodePolyLoft::FindBestStartIndex(const TArray<FVector>& Source, const TArray<FVector>& Dest)
{
	if (Source.Num() == 0 || Dest.Num() == 0) return 0;
	
	double MinDist = TNumericLimits<double>::Max();
	int32 BestIdx = 0;
	
	for (int32 I = 0; I < Dest.Num(); I++)
	{
		double TotalDist = 0;
		const int32 N = FMath::Min(Source.Num(), Dest.Num());
		for (int32 J = 0; J < N; J++)
		{
			int32 DestIdx = (I + J) % Dest.Num();
			TotalDist += FVector::DistSquared(Source[J], Dest[DestIdx]);
		}
		if (TotalDist < MinDist)
		{
			MinDist = TotalDist;
			BestIdx = I;
		}
	}
	return BestIdx;
}

bool UVexKitNodePolyLoft::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	
	const auto& Param = InNode.Parameter.Get<FVexKitNodePolyLoftParameter>();
	
	TArray<FVexKit_GroupPatternData> Patterns;
	if (!Param.Group.IsEmpty() && !ParseGroup(Param.Group, Patterns, InNode.Log)) return false;
	
	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;
	
	FVexKit_SpinLock Lock;
	
	// 收集所有曲线
	struct FCurveData
	{
		int64 PrimId;
		TArray<int64> PtIds;
		TArray<FVector> Positions;
		bool bClosed;
	};
	TArray<FCurveData> Curves;
	
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
	{
		EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem);
		if (Type != EVexKit_PrimitiveType::POLYLINE && Type != EVexKit_PrimitiveType::POLYGON) return;
		
		FCurveData Data;
		Data.PrimId = VCI.SourceElem;
		Data.PtIds = GetPrimPoints(VCI, VCI.SourceElem);
		Data.Positions = GetP_Batch(VCI, Data.PtIds);
		Data.bClosed = (Type == EVexKit_PrimitiveType::POLYGON) || 
			(Data.PtIds.Num() > 2 && Data.PtIds[0] == Data.PtIds.Last());
		
		UE::TScopeLock ScopeLock(Lock);
		Curves.Add(MoveTemp(Data));
	});
	Ctx.Reset();
	
	if (Curves.Num() < 2)
	{
		InNode.Log.Append(TEXT("PolyLoft requires at least 2 curves"));
		InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
		return true;
	}
	
	// 按位置排序曲线（简单按中心Z坐标）
	Curves.Sort([](const FCurveData& A, const FCurveData& B)
	{
		FVector CenterA = FVector::ZeroVector, CenterB = FVector::ZeroVector;
		for (const FVector& P : A.Positions) CenterA += P;
		for (const FVector& P : B.Positions) CenterB += P;
		CenterA /= A.Positions.Num();
		CenterB /= B.Positions.Num();
		return CenterA.Z < CenterB.Z;
	});
	
	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
	{
		// 删除原始曲线
		if (!Param.bKeepPrimitives)
		{
			for (const FCurveData& Curve : Curves)
				RemovePrim(VCI, Curve.PrimId, false);
		}
		
		// 在相邻曲线之间创建放样面
		for (int32 C = 0; C < Curves.Num() - 1; C++)
		{
			const FCurveData& Curve0 = Curves[C];
			const FCurveData& Curve1 = Curves[C + 1];
			
			TArray<int64> Pts0 = Curve0.PtIds;
			TArray<int64> Pts1 = Curve1.PtIds;
			TArray<FVector> Pos0 = Curve0.Positions;
			TArray<FVector> Pos1 = Curve1.Positions;
			
			// 找到最佳起始点
			if (Param.bConnectClosestEnds)
			{
				int32 BestStart = FindBestStartIndex(Pos0, Pos1);
				if (BestStart > 0)
				{
					TArray<int64> RotatedPts;
					TArray<FVector> RotatedPos;
					for (int32 I = 0; I < Pts1.Num(); I++)
					{
						int32 Idx = (I + BestStart) % Pts1.Num();
						RotatedPts.Add(Pts1[Idx]);
						RotatedPos.Add(Pos1[Idx]);
					}
					Pts1 = RotatedPts;
					Pos1 = RotatedPos;
				}
			}
			
			const int32 N0 = Pts0.Num();
			const int32 N1 = Pts1.Num();
			
			// 使用三角形缝合不同点数的曲线
			int32 I0 = 0, I1 = 0;
			while (I0 < N0 - 1 || I1 < N1 - 1)
			{
				int32 Next0 = FMath::Min(I0 + 1, N0 - 1);
				int32 Next1 = FMath::Min(I1 + 1, N1 - 1);
				
				// 决定是前进I0还是I1
				bool bAdvance0 = true;
				if (I0 >= N0 - 1)
					bAdvance0 = false;
				else if (I1 >= N1 - 1)
					bAdvance0 = true;
				else
				{
					// 选择产生更短对角线的方向
					double Dist0 = FVector::DistSquared(Pos0[Next0], Pos1[I1]);
					double Dist1 = FVector::DistSquared(Pos0[I0], Pos1[Next1]);
					bAdvance0 = (Dist0 < Dist1);
				}
				
				// 检查共线性
				auto IsCollinear = [&](const FVector& A, const FVector& B, const FVector& C) -> bool
				{
					FVector AB = (B - A).GetSafeNormal();
					FVector AC = (C - A).GetSafeNormal();
					return FMath::Abs(FVector::DotProduct(AB, AC)) > (1.0 - Param.CollinearityTolerance);
				};
				
				if (bAdvance0)
				{
					// 创建三角形 (I0, Next0, I1) - 顺时针顺序确保法线朝外
					if (!IsCollinear(Pos0[I0], Pos0[Next0], Pos1[I1]))
						AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Pts0[I0], Pts1[I1], Pts0[Next0]});
					I0 = Next0;
				}
				else
				{
					// 创建三角形 (I0, Next1, I1) - 顺时针顺序确保法线朝外
					if (!IsCollinear(Pos0[I0], Pos1[Next1], Pos1[I1]))
						AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Pts0[I0], Pts1[I1], Pts1[Next1]});
					I1 = Next1;
				}
			}
			
			// U方向闭合
			if (Param.bUWrap && Curve0.bClosed && Curve1.bClosed)
			{
				// 连接最后一个点到第一个点
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Pts0.Last(), Pts0[0], Pts1[0], Pts1.Last()});
			}
		}
		
		// V方向闭合
		if (Param.bVWrap && Curves.Num() > 2)
		{
			const FCurveData& First = Curves[0];
			const FCurveData& Last = Curves.Last();
			
			TArray<int64> Pts0 = Last.PtIds;
			TArray<int64> Pts1 = First.PtIds;
			
			const int32 N = FMath::Min(Pts0.Num(), Pts1.Num());
			for (int32 I = 0; I < N - 1; I++)
				AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, {Pts0[I], Pts0[I+1], Pts1[I+1], Pts1[I]});
		}
	});
	
	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
