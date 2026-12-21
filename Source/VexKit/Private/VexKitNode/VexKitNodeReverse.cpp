#include "VexKitNode/VexKitNodeReverse.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeReverse::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeReverseParameter>();

	TArray<FVexKit_GroupPatternData> Patterns;
	if (!ParseGroup(Param.Group, Patterns, InNode.Log)) return false;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;
	Ctx.GroupPatternDatas = Patterns;

	TSet<int64> AffectedPoints, AffectedVertices;
	FVexKit_SpinLock SetLock;

	if (Param.bReverseVertexOrder)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
			int64 PrimNum = VCI.SourceElem;
			TArray<int64> PrimPoints = GetPrimPoints(VCI, PrimNum);
			if (PrimPoints.Num() >= 2) { Algo::Reverse(PrimPoints); SetPrimPoints(VCI, PrimNum, PrimPoints);
				UE::TScopeLock ScopeLock(SetLock); for (int64 Pt : PrimPoints) AffectedPoints.Add(Pt); }
			TArray<int64> PrimVertices = GetPrimVertices(VCI, PrimNum);
			{ UE::TScopeLock ScopeLock(SetLock); for (int64 Vtx : PrimVertices) AffectedVertices.Add(Vtx); }
		});
		Ctx.Commit();
	}

	if (Param.bReverseNormals && !Param.NormalAttribute.IsEmpty())
	{
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs; Ctx.GeoInput.CopyInputsToOutputs();
		FVexKit_Geo& Geo = Ctx.GeoInput.Outputs[0];
		FName NormalName = FName(Param.NormalAttribute);

		FVexKit_Attribute* PrimNormalAttrib = Geo.GetAttrib(EVexKit_AttribOwner::PRIMITIVE, NormalName);
		if (PrimNormalAttrib && PrimNormalAttrib->TypeTermBase == VexKit_Static::TypeTermBase::Vec30)
			Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) { SetPrimAttrib(VCI, Param.NormalAttribute, VCI.SourceElem, -GetPrimAttrib<FVector>(VCI, Param.NormalAttribute, VCI.SourceElem)); });

		FVexKit_Attribute* PointNormalAttrib = Geo.GetAttrib(EVexKit_AttribOwner::POINT, NormalName);
		if (PointNormalAttrib && PointNormalAttrib->TypeTermBase == VexKit_Static::TypeTermBase::Vec30) {
			if (Param.bReverseVertexOrder && AffectedPoints.Num() > 0)
				Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { if (AffectedPoints.Contains(VCI.SourceElem)) SetPointAttrib(VCI, Param.NormalAttribute, VCI.SourceElem, -GetPointAttrib<FVector>(VCI, Param.NormalAttribute, VCI.SourceElem)); });
			else Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { SetPointAttrib(VCI, Param.NormalAttribute, VCI.SourceElem, -GetPointAttrib<FVector>(VCI, Param.NormalAttribute, VCI.SourceElem)); });
		}

		FVexKit_Attribute* VertexNormalAttrib = Geo.GetAttrib(EVexKit_AttribOwner::VERTEX, NormalName);
		if (VertexNormalAttrib && VertexNormalAttrib->TypeTermBase == VexKit_Static::TypeTermBase::Vec30) {
			if (Param.bReverseVertexOrder && AffectedVertices.Num() > 0)
				Ctx.Wrangle(EVexKit_AttribOwner::VERTEX, [&](FVexKit_VexContextInstance& VCI) { if (AffectedVertices.Contains(VCI.SourceElem)) SetVertexAttrib(VCI, Param.NormalAttribute, VCI.SourceElem, -GetVertexAttrib<FVector>(VCI, Param.NormalAttribute, VCI.SourceElem)); });
			else Ctx.Wrangle(EVexKit_AttribOwner::VERTEX, [&](FVexKit_VexContextInstance& VCI) { SetVertexAttrib(VCI, Param.NormalAttribute, VCI.SourceElem, -GetVertexAttrib<FVector>(VCI, Param.NormalAttribute, VCI.SourceElem)); });
		}
		Ctx.Commit();
	}

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
