#include "VexKitNode/VexKitNodeError.h"
#include "VexKitFunctionInternal.h"

bool UVexKitNodeError::Cook(FVexKitDataNode& InNode)
{
	const auto& Param = InNode.Parameter.Get<FVexKitNodeErrorParameter>();
	InNode.GeoInput.CopyInputsToOutputs();
	
	if (Param.bEnable && !Param.Message.IsEmpty())
	{
		FString Prefix;
		switch (Param.Severity)
		{
		case EVexKit_ErrorSeverity::Message: Prefix = TEXT("Message: "); break;
		case EVexKit_ErrorSeverity::Warning: Prefix = TEXT("Warning: "); break;
		case EVexKit_ErrorSeverity::Error: Prefix = TEXT("Error: "); break;
		}
		InNode.Log += Prefix + Param.Message + TEXT("\n");
		
		if (Param.Severity == EVexKit_ErrorSeverity::Error) return false;
	}
	return true;
}
