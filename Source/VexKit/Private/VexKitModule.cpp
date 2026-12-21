#include "VexKitModule.h"

DEFINE_LOG_CATEGORY(LogVexKit);

#define LOCTEXT_NAMESPACE "FVexKitModule"

void FVexKitModule::StartupModule()
{
}

void FVexKitModule::ShutdownModule()
{
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FVexKitModule, VexKit)
