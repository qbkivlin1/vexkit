#include "VexKitNode/VexKitNodeGroupTransfer.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeGroupTransfer::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeGroupTransferParameter>();

	InNode.GeoInput.CopyInputsToOutputs();
	if (InNode.GeoInput.Inputs.Num() < 2 || InNode.GeoInput.Outputs.Num() == 0) return true;

	FVexKit_VexContext Ctx;
	Ctx.GeoInput = InNode.GeoInput;

	FVexKit_Geo& SrcGeo = InNode.GeoInput.Inputs[1];
	FVexKit_Geo& DstGeo = Ctx.GeoInput.Outputs[0];

	// 收集源几何体点位置用于最近点查找
	TArray<FVector> SrcPoints;
	int64 SrcNumPt = SrcGeo.GetNumPoint();
	SrcPoints.Reserve(SrcNumPt);
	for (int64 I = 0; I < SrcNumPt; I++)
		SrcPoints.Add(SrcGeo.P[I].Get<FVector>());

	// 传递点组
	FVexKit_AttributeDict& SrcPtGroups = SrcGeo.Attributes.Get(EVexKit_AttribOwner::POINT_GROUP);
	for (auto& Pair : SrcPtGroups.Data)
	{
		if (!MatchPattern(Pair.Key.ToString(), Param.PointGroups)) continue;

		FString GroupNewName = Param.PointGroupPrefix + Pair.Key.ToString();
		FVexKit_AttributeDict& DstDict = DstGeo.Attributes.Get(EVexKit_AttribOwner::POINT_GROUP);

		if (DstDict.Data.Contains(FName(*GroupNewName)))
		{
			switch (Param.ConflictResolution)
			{
			case EVexKit_GroupNameConflict::Skip: continue;
			case EVexKit_GroupNameConflict::AddSuffix:
				for (int32 Suffix = 2; Suffix < 1000; Suffix++)
				{
					FString TryName = FString::Printf(TEXT("%s%d"), *GroupNewName, Suffix);
					if (!DstDict.Data.Contains(FName(*TryName))) { GroupNewName = TryName; break; }
				}
				break;
			default: break;
			}
		}

		FString CapturedName = GroupNewName;
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&, CapturedName](FVexKit_VexContextInstance& VCI)
		{
			FVector P = GetP(VCI, VCI.SourceElem);
			double MinDist = Param.DistanceThreshold;
			int64 ClosestSrc = -1;

			for (int64 I = 0; I < SrcNumPt; I++)
			{
				double Dist = FVector::Dist(P, SrcPoints[I]);
				if (Dist < MinDist) { MinDist = Dist; ClosestSrc = I; }
			}

			int64 Val = 0;
			if (ClosestSrc >= 0 && Pair.Value.IsValidIndex(ClosestSrc))
				Val = Pair.Value[ClosestSrc].Get<int64>();

			SetPointGroup(VCI, CapturedName, VCI.SourceElem, Val);
		});
		Ctx.Reset();
	}

	// 传递Prim组
	TArray<FVector> SrcPrimCenters;
	int64 SrcNumPrim = SrcGeo.GetNumPrim();
	SrcPrimCenters.Reserve(SrcNumPrim);
	for (int64 I = 0; I < SrcNumPrim; I++)
	{
		TArray<FVector> Pts;
		if (SrcGeo.Topology.PrimitiveToVertex.IsValidIndex(I))
		{
			int64 VtxStart = SrcGeo.Topology.PrimitiveToVertex[I].Get<int64>();
			if (VtxStart >= 0 && SrcGeo.Topology.VertexToPoint.IsValidIndex(VtxStart))
			{
				int64 Pt = SrcGeo.Topology.VertexToPoint[VtxStart].Get<int64>();
				if (Pt >= 0 && SrcGeo.P.IsValidIndex(Pt))
					Pts.Add(SrcGeo.P[Pt].Get<FVector>());
			}
		}
		SrcPrimCenters.Add(Pts.Num() > 0 ? VexKit_Utils::VexKit_Math::GetCenterPoint(Pts) : FVector::ZeroVector);
	}

	FVexKit_AttributeDict& SrcPrimGroups = SrcGeo.Attributes.Get(EVexKit_AttribOwner::PRIMITIVE_GROUP);
	for (auto& Pair : SrcPrimGroups.Data)
	{
		if (!MatchPattern(Pair.Key.ToString(), Param.PrimitiveGroups)) continue;

		FString GroupNewName = Param.PrimitiveGroupPrefix + Pair.Key.ToString();
		FVexKit_AttributeDict& DstDict = DstGeo.Attributes.Get(EVexKit_AttribOwner::PRIMITIVE_GROUP);

		if (DstDict.Data.Contains(FName(*GroupNewName)))
		{
			switch (Param.ConflictResolution)
			{
			case EVexKit_GroupNameConflict::Skip: continue;
			case EVexKit_GroupNameConflict::AddSuffix:
				for (int32 Suffix = 2; Suffix < 1000; Suffix++)
				{
					FString TryName = FString::Printf(TEXT("%s%d"), *GroupNewName, Suffix);
					if (!DstDict.Data.Contains(FName(*TryName))) { GroupNewName = TryName; break; }
				}
				break;
			default: break;
			}
		}

		FString CapturedName = GroupNewName;
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&, CapturedName](FVexKit_VexContextInstance& VCI)
		{
			FVector Center = VexKit_Utils::VexKit_Math::GetCenterPoint(GetP_Batch(VCI, GetPrimPoints(VCI, VCI.SourceElem)));
			double MinDist = Param.DistanceThreshold;
			int64 ClosestSrc = -1;

			for (int64 I = 0; I < SrcNumPrim; I++)
			{
				double Dist = FVector::Dist(Center, SrcPrimCenters[I]);
				if (Dist < MinDist) { MinDist = Dist; ClosestSrc = I; }
			}

			int64 Val = 0;
			if (ClosestSrc >= 0 && Pair.Value.IsValidIndex(ClosestSrc))
				Val = Pair.Value[ClosestSrc].Get<int64>();

			SetPrimGroup(VCI, CapturedName, VCI.SourceElem, Val);
		});
		Ctx.Reset();
	}

	Ctx.Commit();
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	InNode.FetchLog(Ctx);
	return true;
}

bool UVexKitNodeGroupTransfer::MatchPattern(const FString& GrpName, const FString& Pattern)
{
	if (Pattern.IsEmpty() || Pattern == TEXT("*")) return true;
	TArray<FString> Patterns;
	Pattern.ParseIntoArray(Patterns, TEXT(" "), true);
	for (const FString& P : Patterns)
	{
		if (P == TEXT("*") || GrpName.MatchesWildcard(P)) return true;
	}
	return false;
}
