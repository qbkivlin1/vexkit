#include "VexKitNode/VexKitNodeAdd.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeAdd::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;

	const auto& Param = InNode.Parameter.Get<FVexKitNodeAddParameter>();

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	// Add Points
	if (Param.Points.Num() > 0)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
		{
			for (const FVexKit_AddPoint& Pt : Param.Points)
			{
				int64 PtId = AddPoint(VCI, Pt.Position);
				if (Pt.Weight != 1.0) SetPointAttrib(VCI, TEXT("Pw"), PtId, Pt.Weight);
			}
		});
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}

	// Delete Geometry But Keep Points
	if (Param.bDeleteGeoButKeepPoints)
	{
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI) { RemovePrim(VCI, VCI.SourceElem); });
		Ctx.Commit();
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
	}

	// Add Primitives - By Pattern
	if (Param.PolyMode == EVexKitAddPolyMode::ByPattern && Param.Primitives.Num() > 0)
	{
		struct FAddPrimCtx { TArray<int64> Pts; bool bClose; };
		TQueue<FAddPrimCtx> Queue;
		
		for (const FVexKit_AddPrimitives& AddPrim : Param.Primitives)
		{
			TArray<FVexKit_GroupPatternData> Patterns;
			if (!ParseGroup(AddPrim.Pattern, Patterns, InNode.Log)) continue;
			
			TArray<int64> PrimPts;
			for (FVexKit_GroupPatternData& Pattern : Patterns)
			{
				Ctx.GroupPatternDatas = {Pattern};
				Ctx.bForceSingleThread = true;
				Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { PrimPts.Add(VCI.SourceElem); });
				Ctx.Reset();
			}
			if (PrimPts.Num()) Queue.Enqueue({PrimPts, AddPrim.bClosed});
		}

		if (!Queue.IsEmpty())
		{
			Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
			{
				FAddPrimCtx C;
				while (Queue.Dequeue(C)) AddPrim(VCI, C.bClose ? EVexKit_PrimitiveType::POLYGON : EVexKit_PrimitiveType::POLYLINE, C.Pts);
			});
			Ctx.Commit();
		}
	}
	// Add Primitives - By Group
	else if (Param.PolyMode == EVexKitAddPolyMode::ByGroup && !Param.Group.IsEmpty())
	{
		TArray<FVexKit_GroupPatternData> Patterns;
		if (ParseGroup(Param.Group, Patterns, InNode.Log))
		{
			TArray<int64> GroupPts;
			for (FVexKit_GroupPatternData& Pattern : Patterns)
			{
				Ctx.GroupPatternDatas = {Pattern};
				Ctx.bForceSingleThread = true;
				Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { GroupPts.Add(VCI.SourceElem); });
				Ctx.Reset();
			}

			// Connect by attribute - group points by attribute value
			if (!Param.ConnectByAttribute.IsEmpty() && GroupPts.Num() > 0)
			{
				TMap<FString, TArray<int64>> AttrGroups;
				Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
				{
					for (int64 PtId : GroupPts)
					{
						FString Val = GetPrimAttrib<FString>(VCI, *Param.ConnectByAttribute, PtId);
						AttrGroups.FindOrAdd(Val).Add(PtId);
					}
				});
				Ctx.Reset();

				Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
				{
					for (auto& Pair : AttrGroups)
					{
						if (Pair.Value.Num() > 1)
							AddPrim(VCI, Param.bClosedByGroup ? EVexKit_PrimitiveType::POLYGON : EVexKit_PrimitiveType::POLYLINE, Pair.Value);
					}
				});
				Ctx.Commit();
			}
			// Connect with step N
			else if (Param.N > 0 && GroupPts.Num() > 0)
			{
				Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
				{
					for (int32 i = 0; i + Param.N <= GroupPts.Num(); i += Param.N)
					{
						TArray<int64> SubPts;
						for (int32 j = 0; j < Param.N; ++j) SubPts.Add(GroupPts[i + j]);
						AddPrim(VCI, Param.bClosedByGroup ? EVexKit_PrimitiveType::POLYGON : EVexKit_PrimitiveType::POLYLINE, SubPts);
					}
				});
				Ctx.Commit();
			}
			// Connect all points in group
			else if (GroupPts.Num() > 1)
			{
				Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
				{
					AddPrim(VCI, Param.bClosedByGroup ? EVexKit_PrimitiveType::POLYGON : EVexKit_PrimitiveType::POLYLINE, GroupPts);
				});
				Ctx.Commit();
			}

			// Remove unused points
			if (Param.bRemoveUnusedPoints)
			{
				Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
				Ctx.GeoInput.CopyInputsToOutputs();
				TSet<int64> UsedPts(GroupPts);
				Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
				{
					if (!UsedPts.Contains(VCI.SourceElem)) RemovePoint(VCI, VCI.SourceElem);
				});
				Ctx.Commit();
			}
		}
	}
	
	// Particles - Add particle system
	if (Param.bAddParticleSystem)
	{
		Ctx.GeoInput.Inputs = Ctx.GeoInput.Outputs;
		Ctx.GeoInput.CopyInputsToOutputs();
		
		TArray<int64> ParticlePts;
		if (!Param.ParticleGroup.IsEmpty())
		{
			TArray<FVexKit_GroupPatternData> Patterns;
			if (ParseGroup(Param.ParticleGroup, Patterns, InNode.Log))
			{
				for (FVexKit_GroupPatternData& Pattern : Patterns)
				{
					Ctx.GroupPatternDatas = {Pattern};
					Ctx.bForceSingleThread = true;
					Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI) { ParticlePts.Add(VCI.SourceElem); });
					Ctx.Reset();
				}
			}
		}
		
		if (Param.bAddUnusedToParticle || ParticlePts.Num() == 0)
		{
			TSet<int64> UsedPts;
		Ctx.Wrangle(EVexKit_AttribOwner::PRIMITIVE, [&](FVexKit_VexContextInstance& VCI)
		{
			TArray<int64> Pts = GetPrimPoints(VCI, VCI.SourceElem);
			for (int64 P : Pts) UsedPts.Add(P);
		});
			Ctx.Reset();
			
			Ctx.Wrangle(EVexKit_AttribOwner::POINT, [&](FVexKit_VexContextInstance& VCI)
			{
				if (!UsedPts.Contains(VCI.SourceElem)) ParticlePts.Add(VCI.SourceElem);
			});
			Ctx.Reset();
		}
		
		if (ParticlePts.Num() > 0)
		{
			Ctx.Wrangle(EVexKit_AttribOwner::GLOBAL, [&](FVexKit_VexContextInstance& VCI)
			{
				AddPrim(VCI, EVexKit_PrimitiveType::POLYLINE, ParticlePts);
			});
			Ctx.Commit();
		}
	}
	
	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
