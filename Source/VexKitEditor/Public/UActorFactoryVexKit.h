#pragma once
#include "CoreMinimal.h"
#include "ActorFactories/ActorFactory.h"
#include "UActorFactoryVexKit.generated.h"

UCLASS()
class VEXKITEDITOR_API UActorFactoryVexKit : public UActorFactory
{
	GENERATED_BODY()
public:

	UActorFactoryVexKit();
	//~ Begin UActorFactory Interface
	virtual bool CanCreateActorFrom( const FAssetData& AssetData, FText& OutErrorMsg ) override;
	virtual void PostSpawnActor( UObject* Asset, AActor* NewActor) override;
	virtual UObject* GetAssetFromActorInstance(AActor* ActorInstance) override;
	virtual FQuat AlignObjectToSurfaceNormal(const FVector& InSurfaceNormal, const FQuat& ActorRotation) const override;
	//~ End UActorFactory Interface
};
