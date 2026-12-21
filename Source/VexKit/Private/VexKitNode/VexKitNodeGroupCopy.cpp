#include "VexKitNode/VexKitNodeGroupCopy.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeGroupCopy::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeGroupCopyParameter>();

	InNode.GeoInput.CopyInputsToOutputs();
	if (InNode.GeoInput.Inputs.Num() < 2 || InNode.GeoInput.Outputs.Num() == 0) return true;

	FVexKit_VexContext Ctx;
	Ctx.GeoInput = InNode.GeoInput;

	// 从第二个输入复制组到第一个输入
	FVexKit_Geo& SrcGeo = InNode.GeoInput.Inputs[1];

	auto CopyGroupsOfType = [&](EVexKit_AttribOwner GroupOwner, EVexKit_AttribOwner ElemOwner, const FString& Pattern, const FString& Prefix)
	{
		FVexKit_AttributeDict& SrcDict = SrcGeo.Attributes.Get(GroupOwner);
		for (auto& Pair : SrcDict.Data)
		{
			if (!MatchPattern(Pair.Key.ToString(), Pattern)) continue;

			FString GroupNewName = Prefix + Pair.Key.ToString();
			FVexKit_Geo& DstGeo = Ctx.GeoInput.Outputs[0];
			FVexKit_AttributeDict& DstDict = DstGeo.Attributes.Get(GroupOwner);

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

			// 检查是否为空组
			if (!Param.bCopyEmptyGroups)
			{
				bool bHasMembers = false;
				int64 SrcNum = 0;
				switch (GroupOwner)
				{
				case EVexKit_AttribOwner::POINT_GROUP: SrcNum = SrcGeo.GetNumPoint(); break;
				case EVexKit_AttribOwner::PRIMITIVE_GROUP: SrcNum = SrcGeo.GetNumPrim(); break;
				case EVexKit_AttribOwner::VERTEX_GROUP: SrcNum = SrcGeo.GetNumVertex(); break;
				default: break;
				}
				for (int64 I = 0; I < SrcNum && !bHasMembers; I++)
				{
					if (Pair.Value.IsValidIndex(I) && Pair.Value[I].Get<int64>() != 0) bHasMembers = true;
				}
				if (!bHasMembers) continue;
			}

			FString CapturedName = GroupNewName;
			Ctx.Wrangle(ElemOwner, [&, CapturedName](FVexKit_VexContextInstance& VCI)
			{
				int64 I = VCI.SourceElem;
				int64 Val = 0;
				if (Pair.Value.IsValidIndex(I)) Val = Pair.Value[I].Get<int64>();
				SetGroup(VCI, GroupOwner, CapturedName, I, Val);
			});
			Ctx.Reset();
		}
	};

	CopyGroupsOfType(EVexKit_AttribOwner::POINT_GROUP, EVexKit_AttribOwner::POINT, Param.PointGroups, Param.PointGroupPrefix);
	CopyGroupsOfType(EVexKit_AttribOwner::PRIMITIVE_GROUP, EVexKit_AttribOwner::PRIMITIVE, Param.PrimitiveGroups, Param.PrimitiveGroupPrefix);
	CopyGroupsOfType(EVexKit_AttribOwner::VERTEX_GROUP, EVexKit_AttribOwner::VERTEX, Param.VertexGroups, Param.VertexGroupPrefix);

	Ctx.Commit();
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	InNode.FetchLog(Ctx);
	return true;
}

bool UVexKitNodeGroupCopy::MatchPattern(const FString& GrpName, const FString& Pattern)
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
