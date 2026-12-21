#include "VexKitNode/VexKitNodeGroupRename.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeGroupRename::Cook(FVexKitDataNode& InNode)
{
	const auto& Param = InNode.Parameter.Get<FVexKitNodeGroupRenameParameter>();
	InNode.GeoInput.CopyInputsToOutputs();
	if (InNode.GeoInput.Outputs.Num() == 0) return true;

	FVexKit_Geo& Geo = InNode.GeoInput.Outputs[0];

	auto GetGroupOwner = [](EVexKit_GroupType T) -> EVexKit_AttribOwner {
		switch (T) {
		case EVexKit_GroupType::Points: return EVexKit_AttribOwner::POINT_GROUP;
		case EVexKit_GroupType::Primitives: return EVexKit_AttribOwner::PRIMITIVE_GROUP;
		case EVexKit_GroupType::Vertices: return EVexKit_AttribOwner::VERTEX_GROUP;
		default: return EVexKit_AttribOwner::EDGE_GROUP;
		}
	};

	for (const auto& Rule : Param.Renames)
	{
		if (Rule.GroupName.IsEmpty() || Rule.NewName.IsEmpty()) continue;
		if (Rule.GroupName == Rule.NewName) continue;

		EVexKit_AttribOwner GroupOwner = GetGroupOwner(Rule.GroupType);
		FVexKit_AttributeDict& Dict = Geo.Attributes.Get(GroupOwner);

		TArray<FName> ToRename;
		for (const auto& Pair : Dict.Data)
		{
			if (Pair.Key.ToString().MatchesWildcard(Rule.GroupName))
				ToRename.Add(Pair.Key);
		}

		for (const FName& OldName : ToRename)
		{
			FString NewNameStr = Rule.NewName;
			if (Rule.GroupName.Contains(TEXT("*")))
			{
				// 简单通配符替换
				FString OldStr = OldName.ToString();
				int32 StarIdx = Rule.GroupName.Find(TEXT("*"));
				if (StarIdx != INDEX_NONE)
				{
					FString Prefix = Rule.GroupName.Left(StarIdx);
					FString Suffix = Rule.GroupName.Mid(StarIdx + 1);
					FString Match = OldStr;
					if (!Prefix.IsEmpty()) Match = Match.Mid(Prefix.Len());
					if (!Suffix.IsEmpty()) Match = Match.Left(Match.Len() - Suffix.Len());
					NewNameStr = Rule.NewName.Replace(TEXT("*"), *Match);
				}
			}

			if (Dict.Data.Contains(OldName))
			{
				FVexKit_Attribute Attr = Dict.Data[OldName];
				Dict.Data.Remove(OldName);
				Dict.Data.Add(FName(*NewNameStr), MoveTemp(Attr));
			}
		}
	}

	return true;
}
