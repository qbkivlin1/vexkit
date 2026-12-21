#include "VexKitNode/VexKitNodeSkin.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"
#include "Utils/VexKitMath.h"

TArray<FVector> UVexKitNodeSkin::ResampleCurve(const TArray<FVector>& Points, int32 Count, bool bClosed)
{
	TArray<FVector> Result;
	if (Points.Num() < 2 || Count < 2) return Points;

	// 计算累积弧长
	TArray<double> ArcLengths; ArcLengths.Add(0.0);
	const int32 NumSegments = bClosed ? Points.Num() : Points.Num() - 1;
	double TotalLength = 0.0;
	for (int32 I = 0; I < NumSegments; I++)
	{
		TotalLength += FVector::Dist(Points[I], Points[(I + 1) % Points.Num()]);
		ArcLengths.Add(TotalLength);
	}
	if (TotalLength <= 0.0) return Points;

	// 等间距采样
	const double Step = TotalLength / (bClosed ? Count : Count - 1);
	for (int32 I = 0; I < Count; I++)
	{
		const double TargetLength = I * Step;
		int32 SegmentIndex = 0;
		for (int32 J = 1; J < ArcLengths.Num(); J++) { if (ArcLengths[J] >= TargetLength) { SegmentIndex = J - 1; break; } }
		const double SegmentLength = ArcLengths[SegmentIndex + 1] - ArcLengths[SegmentIndex];
		const double T = SegmentLength > SMALL_NUMBER ? (TargetLength - ArcLengths[SegmentIndex]) / SegmentLength : 0.0;
		Result.Add(FMath::Lerp(Points[SegmentIndex], Points[(SegmentIndex + 1) % Points.Num()], T));
	}
	return Result;
}

bool UVexKitNodeSkin::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeSkinParameter>();

	TArray<FVexKit_GroupPatternData> UPatterns, VPatterns;
	if (!ParseGroup(Param.UCrossSections, UPatterns, InNode.Log)) return false;
	ParseGroup(Param.VCrossSections, VPatterns, InNode.Log); // V可选

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// 收集U方向截面曲线
	struct FCurveData { int64 PrimId; TArray<FVector> Points; bool bClosed; };
	TArray<FCurveData> UCurves;
	FVexKit_SpinLock Lock;

	Ctx.GroupPatternDatas = UPatterns;
	Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
		EVexKit_PrimitiveType Type = GetPrimType(VCI, VCI.SourceElem);
		if (Type != EVexKit_PrimitiveType::POLYLINE && Type != EVexKit_PrimitiveType::POLYGON) return;
		FCurveData Data; Data.PrimId = VCI.SourceElem;
		Data.Points = GetP_Batch(VCI, GetPrimPoints(VCI, VCI.SourceElem));
		Data.bClosed = (Type == EVexKit_PrimitiveType::POLYGON);
		UE::TScopeLock ScopeLock(Lock); UCurves.Add(MoveTemp(Data));
	});

	if (UCurves.Num() < 2) { Ctx.Commit(); InNode.FetchLog(Ctx); InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs; return true; }

	// 按Z坐标排序截面（假设沿Z轴放样）
	UCurves.Sort([](const FCurveData& A, const FCurveData& B) {
		FVector CenterA = FVector::ZeroVector, CenterB = FVector::ZeroVector;
		for (auto& P : A.Points) CenterA += P; if (A.Points.Num() > 0) CenterA /= A.Points.Num();
		for (auto& P : B.Points) CenterB += P; if (B.Points.Num() > 0) CenterB /= B.Points.Num();
		return CenterA.Z < CenterB.Z;
	});

	// 重采样所有曲线到相同点数
	TArray<TArray<FVector>> ResampledCurves;
	for (auto& Curve : UCurves) ResampledCurves.Add(ResampleCurve(Curve.Points, Param.ResampleCount, Curve.bClosed));

	// 生成蒙皮网格
	TArray<FVector> AllVertices;
	TArray<TArray<int64>> Faces;
	const int32 NumU = ResampledCurves.Num();
	const int32 NumV = Param.ResampleCount;

	// 收集所有顶点
	for (int32 U = 0; U < NumU; U++)
		for (int32 V = 0; V < NumV; V++)
			AllVertices.Add(ResampledCurves[U][V]);

	// 生成四边形面
	auto GetVertexIndex = [NumV](int32 U, int32 V) { return U * NumV + V; };
	
	const int32 MaxU = Param.bVWrap ? NumU : NumU - 1;
	for (int32 U = 0; U < MaxU; U++)
	{
		const int32 NextU = (U + 1) % NumU;
		bool bRowClosed = UCurves[U].bClosed;
		const int32 MaxV = bRowClosed ? NumV : NumV - 1;
		
		for (int32 V = 0; V < MaxV; V++)
		{
			const int32 NextV = (V + 1) % NumV;
			TArray<int64> Face;
			Face.Add(GetVertexIndex(U, V));
			Face.Add(GetVertexIndex(U, NextV));
			Face.Add(GetVertexIndex(NextU, NextV));
			Face.Add(GetVertexIndex(NextU, V));
			Faces.Add(Face);
		}
	}

	Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI) {
		if (!Param.bKeepPrimitives) for (auto& C : UCurves) RemovePrim(VCI, C.PrimId);
		
		// 添加所有顶点
		TArray<int64> VertexIds;
		for (auto& V : AllVertices) VertexIds.Add(AddPoint(VCI, V));
		
		// 添加面
		for (auto& Face : Faces)
		{
			TArray<int64> FacePtIds;
			for (int64 Idx : Face) FacePtIds.Add(VertexIds[Idx]);
			FacePtIds.Add(FacePtIds[0]); // 闭合
			AddPrim(VCI, EVexKit_PrimitiveType::POLYGON, FacePtIds);
		}
	});

	Ctx.Commit();
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
