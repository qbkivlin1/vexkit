#include "VexKitNode/VexKitNodeGroupDelete.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeGroupDelete::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeGroupDeleteParameter>();
	InNode.GeoInput.CopyInputsToOutputs();
	if (InNode.GeoInput.Outputs.Num() == 0) return true;

	FVexKit_Geo& Geo = InNode.GeoInput.Outputs[0];

	for (const auto& Rule : Param.Deletions)
	{
		if (!Rule.bEnable) continue;
		switch (Rule.GroupType)
		{
		case EVexKit_GroupDeleteType::Points:
			DeleteGroups(Geo, EVexKit_AttribOwner::POINT_GROUP, Rule.GroupNames, Param.bDeleteUnusedGroups);
			break;
		case EVexKit_GroupDeleteType::Primitives:
			DeleteGroups(Geo, EVexKit_AttribOwner::PRIMITIVE_GROUP, Rule.GroupNames, Param.bDeleteUnusedGroups);
			break;
		case EVexKit_GroupDeleteType::Edges:
			DeleteGroups(Geo, EVexKit_AttribOwner::EDGE_GROUP, Rule.GroupNames, Param.bDeleteUnusedGroups);
			break;
		case EVexKit_GroupDeleteType::Vertices:
			DeleteGroups(Geo, EVexKit_AttribOwner::VERTEX_GROUP, Rule.GroupNames, Param.bDeleteUnusedGroups);
			break;
		default:
			DeleteGroups(Geo, EVexKit_AttribOwner::POINT_GROUP, Rule.GroupNames, Param.bDeleteUnusedGroups);
			DeleteGroups(Geo, EVexKit_AttribOwner::PRIMITIVE_GROUP, Rule.GroupNames, Param.bDeleteUnusedGroups);
			DeleteGroups(Geo, EVexKit_AttribOwner::EDGE_GROUP, Rule.GroupNames, Param.bDeleteUnusedGroups);
			DeleteGroups(Geo, EVexKit_AttribOwner::VERTEX_GROUP, Rule.GroupNames, Param.bDeleteUnusedGroups);
			break;
		}
	}
	return true;
}

void UVexKitNodeGroupDelete::DeleteGroups(FVexKit_Geo& Geo, EVexKit_AttribOwner GroupOwner, const FString& Pattern, bool bDeleteUnused)
{
	FVexKit_AttributeDict& Dict = Geo.Attributes.Get(GroupOwner);
	TArray<FName> ToRemove;

	for (auto& Pair : Dict.Data)
	{
		if (MatchPattern(Pair.Key.ToString(), Pattern))
		{
			ToRemove.Add(Pair.Key);
		}
		else if (bDeleteUnused)
		{
			bool bHasMembers = false;
			int64 Num = static_cast<int64>(Pair.Value.PageArray.Num() * GVexKit_PageSize);
			for (int64 I = 0; I < Num && !bHasMembers; I++)
			{
				if (Pair.Value.IsValidIndex(I) && Pair.Value[I].Get<int64>() != 0) bHasMembers = true;
			}
			if (!bHasMembers) ToRemove.Add(Pair.Key);
		}
	}

	for (const FName& GrpName : ToRemove) Dict.Data.Remove(GrpName);
}

bool UVexKitNodeGroupDelete::MatchPattern(const FString& GrpName, const FString& Pattern)
{
	if (Pattern.IsEmpty()) return false;
	TArray<FString> Patterns;
	Pattern.ParseIntoArray(Patterns, TEXT(" "), true);
	for (const FString& P : Patterns)
	{
		if (P == TEXT("*") || GrpName.MatchesWildcard(P)) return true;
	}
	return false;
}
