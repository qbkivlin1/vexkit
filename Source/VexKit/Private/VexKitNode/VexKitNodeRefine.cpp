#include "VexKitNode/VexKitNodeRefine.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

void UVexKitNodeRefine::GetSegmentAtU(const TArray<FVector>& Points, double U, bool bClosed, int32& OutSegmentIndex, double& OutT)
{
	if (Points.Num() < 2) { OutSegmentIndex = 0; OutT = 0.0; return; }
	TArray<double> ArcLengths; ArcLengths.Add(0.0);
	const int32 NumSegments = bClosed ? Points.Num() : Points.Num() - 1;
	double TotalLength = 0.0;
	for (int32 I = 0; I < NumSegments; I++) { TotalLength += FVector::Dist(Points[I], Points[(I + 1) % Points.Num()]); ArcLengths.Add(TotalLength); }
	if (TotalLength <= 0.0) { OutSegmentIndex = 0; OutT = 0.0; return; }
	const double TargetLength = FMath::Clamp(U, 0.0, 1.0) * TotalLength;
	OutSegmentIndex = 0;
	for (int32 I = 1; I < ArcLengths.Num(); I++) { if (ArcLengths[I] >= TargetLength - SMALL_NUMBER) { OutSegmentIndex = I - 1; break; } }
	const double SegmentLength = ArcLengths[OutSegmentIndex + 1] - ArcLengths[OutSegmentIndex];
	OutT = SegmentLength > SMALL_NUMBER ? (TargetLength - ArcLengths[OutSegmentIndex]) / SegmentLength : 0.0;
}

FVector UVexKitNodeRefine::GetPointAtU(const TArray<FVector>& Points, double U, bool bClosed)
{
	if (Points.Num() == 0) return FVector::ZeroVector;
	if (Points.Num() == 1) return Points[0];
	int32 SegmentIndex; double T;
	GetSegmentAtU(Points, U, bClosed, SegmentIndex, T);
	return FMath::Lerp(Points[SegmentIndex], Points[(SegmentIndex + 1) % Points.Num()], T);
}

TArray<FVector> UVexKitNodeRefine::RefineCurve(const TArray<FVector>& Points, double FirstU, double SecondU, int32 Divisions, EVexKit_RefineMethod Method, bool bClosed)
{
	TArray<FVector> Result;
	if (Points.Num() < 2 || Divisions < 1) return Points;
	if (FirstU > SecondU) Swap(FirstU, SecondU);
	
	// 计算累积弧长
	TArray<double> ArcLengths; ArcLengths.Add(0.0);
	const int32 NumSegments = bClosed ? Points.Num() : Points.Num() - 1;
	double TotalLength = 0.0;
	for (int32 I = 0; I < NumSegments; I++) { TotalLength += FVector::Dist(Points[I], Points[(I + 1) % Points.Num()]); ArcLengths.Add(TotalLength); }
	if (TotalLength <= 0.0) return Points;

	// 获取细化区间的线段索引
	int32 StartSeg, EndSeg; double StartT, EndT;
	GetSegmentAtU(Points, FirstU, bClosed, StartSeg, StartT);
	GetSegmentAtU(Points, SecondU, bClosed, EndSeg, EndT);

	// 构建结果
	for (int32 I = 0; I < Points.Num(); I++)
	{
		Result.Add(Points[I]);
		
		// 检查是否在细化区间内
		if (I < NumSegments)
		{
			bool bInRange = (I >= StartSeg && I <= EndSeg);
			if (!bInRange) continue;
			
			// 计算此线段需要插入的点
			double SegStart = (I == StartSeg) ? StartT : 0.0;
			double SegEnd = (I == EndSeg) ? EndT : 1.0;
			if (SegEnd <= SegStart) continue;
			
			const FVector& P0 = Points[I];
			const FVector& P1 = Points[(I + 1) % Points.Num()];
			
			if (Method == EVexKit_RefineMethod::UNIFORM_DOMAIN)
			{
				// 均匀参数细分
				for (int32 J = 1; J < Divisions; J++)
				{
					double T = SegStart + (SegEnd - SegStart) * static_cast<double>(J) / Divisions;
					Result.Add(FMath::Lerp(P0, P1, T));
				}
			}
			else // UNIFORM_ARC
			{
				// 均匀弧长细分
				double SegLen = FVector::Dist(P0, P1) * (SegEnd - SegStart);
				double Step = SegLen / Divisions;
				for (int32 J = 1; J < Divisions; J++)
				{
					double T = SegStart + (SegEnd - SegStart) * static_cast<double>(J) / Divisions;
					Result.Add(FMath::Lerp(P0, P1, T));
				}
			}
		}
	}
	
	return Result;
}

TArray<FVector> UVexKitNodeRefine::UnrefineCurve(const TArray<FVector>& Points, double Tolerance, bool bClosed)
{
	TArray<FVector> Result;
	if (Points.Num() < 3) return Points;
	
	Result.Add(Points[0]);
	for (int32 I = 1; I < Points.Num() - 1; I++)
	{
		// 检查移除此点后的偏差
		const FVector& Prev = Result.Last();
		const FVector& Curr = Points[I];
		const FVector& Next = Points[I + 1];
		
		// 计算点到线段的距离
		FVector Dir = (Next - Prev).GetSafeNormal();
		FVector ToCurr = Curr - Prev;
		FVector Projected = Prev + Dir * (ToCurr | Dir);
		double Dist = FVector::Dist(Curr, Projected);
		
		if (Dist > Tolerance) Result.Add(Curr);
	}
	Result.Add(Points.Last());
	
	return Result;
}

bool UVexKitNodeRefine::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeRefineParameter>();

	TArray<FVexKit_GroupPatternData> GroupPatternDatas;
	if (!ParseGroup(Param.Group, GroupPatternDatas, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = GroupPatternDatas;

	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		EVexKit_PrimitiveType PrimType = GetPrimType(VCI, VCI.SourceElem);
		if (PrimType != EVexKit_PrimitiveType::POLYLINE && PrimType != EVexKit_PrimitiveType::BEZIER &&
			!(Param.bTreatPolygonsAsCurves && PrimType == EVexKit_PrimitiveType::POLYGON)) return;

		TArray<int64> PrimPointIndices = GetPrimPoints(VCI, VCI.SourceElem);
		TArray<FVector> PrimPoints = GetP_Batch(VCI, PrimPointIndices);
		bool bClosed = (PrimType == EVexKit_PrimitiveType::POLYGON);

		TArray<FVector> NewPoints;
		if (Param.bUnrefine) NewPoints = UnrefineCurve(PrimPoints, Param.UnrefineTolerance, bClosed);
		else NewPoints = RefineCurve(PrimPoints, Param.FirstU, Param.SecondU, Param.Divisions, Param.Method, bClosed);

		if (NewPoints.Num() >= 2 && NewPoints.Num() != PrimPoints.Num())
		{
			RemovePrim(VCI, VCI.SourceElem);
			TArray<int64> NewPtIds; for (auto& P : NewPoints) NewPtIds.Add(AddPoint(VCI, P));
			if (bClosed && NewPtIds.Num() > 0) NewPtIds.Add(NewPtIds[0]);
			AddPrim(VCI, PrimType, NewPtIds);
		}
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
