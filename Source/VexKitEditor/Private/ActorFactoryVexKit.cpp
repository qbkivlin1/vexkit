// Fill out your copyright notice in the Description page of Project Settings.


#include "UActorFactoryVexKit.h"
#include "VexKitAsset.h"
#include "VexKitMeshActor.h"
#include "VexKitMeshComponent.h"

UActorFactoryVexKit::UActorFactoryVexKit()
{
	DisplayName = FText::FromName(TEXT("VexKitAsset"));
	NewActorClass = AVexKitMeshActor::StaticClass();
	bUseSurfaceOrientation = true;
}

bool UActorFactoryVexKit::CanCreateActorFrom(const FAssetData& AssetData, FText& OutErrorMsg)
{
	if ( !AssetData.IsValid() || !AssetData.IsInstanceOf( UVexKitAsset::StaticClass() ) )
	{
		OutErrorMsg = NSLOCTEXT("CanCreateActor", "NoStaticMesh", "A valid VexKit asset must be specified.");
		return false;
	}

	return true;
}

void UActorFactoryVexKit::PostSpawnActor(UObject* Asset, AActor* NewActor)
{
	UVexKitAsset* VexKitAsset = CastChecked<UVexKitAsset>(Asset);

	// Change properties
	AVexKitMeshActor* VexKitMeshActor = CastChecked<AVexKitMeshActor>( NewActor );
	UVexKitMeshComponent* VexKitMeshComponent = VexKitMeshActor->GetVexKitMeshComponent();
	check(VexKitMeshComponent);

	// VexKitMeshComponent->UnregisterComponent();
	VexKitMeshComponent->SetAsset(VexKitAsset);

	// Init Component
	// VexKitMeshComponent->RegisterComponent();
}

UObject* UActorFactoryVexKit::GetAssetFromActorInstance(AActor* ActorInstance)
{
	check(ActorInstance->IsA(NewActorClass));
	AVexKitMeshActor* Actor = CastChecked<AVexKitMeshActor>(ActorInstance);

	check(Actor->GetVexKitMeshComponent());
	return Actor->GetVexKitMeshComponent()->GetAsset();
}

FQuat UActorFactoryVexKit::AlignObjectToSurfaceNormal(const FVector& InSurfaceNormal,
	const FQuat& ActorRotation) const
{
	return FindActorAlignmentRotation(ActorRotation, FVector(0.f, 0.f, 1.f), InSurfaceNormal);
}
