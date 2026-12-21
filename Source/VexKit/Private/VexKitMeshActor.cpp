#include "VexKitMeshActor.h"
#include "VexKitMeshComponent.h"

AVexKitMeshActor::AVexKitMeshActor()
{
	VexKitMeshComponent = CreateDefaultSubobject<UVexKitMeshComponent>(TEXT("VexKitMeshComponent0"));
	RootComponent = VexKitMeshComponent;
}


