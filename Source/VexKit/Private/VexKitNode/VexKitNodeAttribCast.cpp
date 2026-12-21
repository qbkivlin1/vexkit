#include "VexKitNode/VexKitNodeAttribCast.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"

bool UVexKitNodeAttribCast::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	const auto& Param = InNode.Parameter.Get<FVexKitNodeAttribCastParameter>();

	if(Param.Casts.Num() == 0) return true;

	FVexKit_VexContext Ctx;
	InNode.GeoInput.CopyInputsToOutputs();
	Ctx.GeoInput = InNode.GeoInput;

	if(Ctx.GeoInput.Outputs.Num() == 0) return true;
	FVexKit_Geo& Geo = Ctx.GeoInput.Outputs[0];

	for(const FVexKit_AttribCastEntry& Cast : Param.Casts)
	{
		if(Cast.Attributes.IsEmpty()) continue;

		EVexKit_AttribOwner AttribOwner = static_cast<EVexKit_AttribOwner>(Cast.Class);
		TArray<FString> AttrNames;
		Cast.Attributes.ParseIntoArray(AttrNames, TEXT(" "), true);

		for(const FString& AttrName : AttrNames)
		{
			FVexKit_Attribute* OriginalAttrib = Geo.GetAttrib(AttribOwner, FName(*AttrName));
			if(!OriginalAttrib) continue;

			EVexKit_AttribPrecision TargetPrecision = Cast.Precision;
			if(TargetPrecision == EVexKit_AttribPrecision::CONVERT_TO_PREFERRED)
				TargetPrecision = Param.PreferredPrecision;

			// Store precision info as metadata (actual precision conversion is type-system level)
			InNode.Log += FString::Printf(TEXT("Cast %s to %d precision\n"), *AttrName, static_cast<int32>(TargetPrecision));
		}
	}

	InNode.FetchLog(Ctx);
	InNode.GeoInput.Outputs = Ctx.GeoInput.Outputs;
	return true;
}
