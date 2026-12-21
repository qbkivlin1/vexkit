#include "VexKitNode/VexKitNodeGroupPromote.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeGroupPromote::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeGroupPromoteParameter>();

	InNode.GeoInput.CopyInputsToOutputs();
	if (Param.GroupName.IsEmpty()) return true;

	FVexKit_VexContext Ctx;
	Ctx.GeoInput = InNode.GeoInput;
	if (Ctx.GeoInput.Outputs.Num() == 0) return true;

	auto GetGroupOwner = [](EVexKit_GroupType T) -> EVexKit_AttribOwner {
		switch (T) {
		case EVexKit_GroupType::Points: return EVexKit_AttribOwner::POINT_GROUP;
		case EVexKit_GroupType::Primitives: return EVexKit_AttribOwner::PRIMITIVE_GROUP;
		case EVexKit_GroupType::Vertices: return EVexKit_AttribOwner::VERTEX_GROUP;
		default: return EVexKit_AttribOwner::EDGE_GROUP;
		}
	};
	auto GetElemOwner = [](EVexKit_GroupType T) -> EVexKit_AttribOwner {
		switch (T) {
		case EVexKit_GroupType::Points: return EVexKit_AttribOwner::POINT;
		case EVexKit_GroupType::Primitives: return EVexKit_AttribOwner::PRIMITIVE;
		case EVexKit_GroupType::Vertices: return EVexKit_AttribOwner::VERTEX;
		default: return EVexKit_AttribOwner::POINT;
		}
	};

	EVexKit_AttribOwner SrcGroupOwner = GetGroupOwner(Param.ConvertFrom);
	EVexKit_AttribOwner DstGroupOwner = GetGroupOwner(Param.ConvertTo);
	EVexKit_AttribOwner DstElemOwner = GetElemOwner(Param.ConvertTo);
	FString NewName = Param.NewName.IsEmpty() ? Param.GroupName : Param.NewName;

	TSet<int64> SrcMembers;
	FVexKit_SpinLock Lock;

	Ctx.Wrangle(GetElemOwner(Param.ConvertFrom), [&](FVexKit_VexContextInstance& VCI) {
		if (GetAttrib<int64>(VCI, SrcGroupOwner, Param.GroupName, VCI.SourceElem) != 0)
		{
			UE::TScopeLock ScopeLock(Lock);
			SrcMembers.Add(VCI.SourceElem);
		}
	});
	Ctx.Reset();

	// Point -> Prim
	if (Param.ConvertFrom == EVexKit_GroupType::Points && Param.ConvertTo == EVexKit_GroupType::Primitives)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) {
			TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
			bool bIn = Param.bIncludeOnlyContained;
			for (int64 Pt : Pts) {
				bool bPtIn = false;
				{
					UE::TScopeLock ScopeLock(Lock);
					bPtIn = SrcMembers.Contains(Pt);
				}
				bIn = Param.bIncludeOnlyContained ? (bIn && bPtIn) : (bIn || bPtIn);
			}
			SetGroup(VCI, DstGroupOwner, NewName, VCI.SourceElem, bIn ? 1LL : 0LL);
		});
	}
	// Prim -> Point
	else if (Param.ConvertFrom == EVexKit_GroupType::Primitives && Param.ConvertTo == EVexKit_GroupType::Points)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
			TArray<int64> Prims = GetPointPrims(VCI, VCI.SourceElem);
			bool bIn = Param.bIncludeOnlyContained;
			for (int64 Prim : Prims) {
				bool bPrimIn = false;
				{
					UE::TScopeLock ScopeLock(Lock);
					bPrimIn = SrcMembers.Contains(Prim);
				}
				bIn = Param.bIncludeOnlyContained ? (bIn && bPrimIn) : (bIn || bPrimIn);
			}
			SetGroup(VCI, DstGroupOwner, NewName, VCI.SourceElem, bIn ? 1LL : 0LL);
		});
	}
	// Point -> Vertex
	else if (Param.ConvertFrom == EVexKit_GroupType::Points && Param.ConvertTo == EVexKit_GroupType::Vertices)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::VERTEX, [&](FVexKit_VexContextInstance& VCI) {
			int64 Pt = GetVertexPoint(VCI, VCI.SourceElem);
			bool bIn = false;
			{
				UE::TScopeLock ScopeLock(Lock);
				bIn = SrcMembers.Contains(Pt);
			}
			SetGroup(VCI, DstGroupOwner, NewName, VCI.SourceElem, bIn ? 1LL : 0LL);
		});
	}
	// Vertex -> Point
	else if (Param.ConvertFrom == EVexKit_GroupType::Vertices && Param.ConvertTo == EVexKit_GroupType::Points)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) {
			TArray<int64> Vtxs = GetPointVertices(VCI, VCI.SourceElem);
			bool bIn = false;
			for (int64 Vtx : Vtxs)
			{
				UE::TScopeLock ScopeLock(Lock);
				if (SrcMembers.Contains(Vtx)) { bIn = true; break; }
			}
			SetGroup(VCI, DstGroupOwner, NewName, VCI.SourceElem, bIn ? 1LL : 0LL);
		});
	}
	// Same type copy
	else if (Param.ConvertFrom == Param.ConvertTo)
	{
		Ctx.Wrangle(DstElemOwner, [&](FVexKit_VexContextInstance& VCI) {
			bool bIn = false;
			{
				UE::TScopeLock ScopeLock(Lock);
				bIn = SrcMembers.Contains(VCI.SourceElem);
			}
			SetGroup(VCI, DstGroupOwner, NewName, VCI.SourceElem, bIn ? 1LL : 0LL);
		});
	}

	// 删除原组
	if (!Param.bKeepOriginalGroup && NewName != Param.GroupName)
	{
		FVexKit_Geo& Geo = Ctx.GeoInput.Outputs[0];
		Geo.Attributes.Get(SrcGroupOwner).Data.Remove(FName(*Param.GroupName));
	}

	Ctx.Commit();
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	InNode.FetchLog(Ctx);
	return true;
}
