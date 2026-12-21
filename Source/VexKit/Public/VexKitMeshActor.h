#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VexKitMeshActor.generated.h"

UCLASS()
class VEXKIT_API AVexKitMeshActor : public AActor
{
	GENERATED_BODY()
private:
	UPROPERTY(Category = VexKitMeshActor, VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UVexKitMeshComponent> VexKitMeshComponent;

public:
	AVexKitMeshActor();

	class UVexKitMeshComponent* GetVexKitMeshComponent() const { return VexKitMeshComponent; }
};
