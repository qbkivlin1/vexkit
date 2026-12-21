// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "VexKitAsset.h"
#include "VexKitDrawSettings.h"
#include "Components/MeshComponent.h"
#include "VexKitMeshComponent.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class VEXKIT_API UVexKitMeshComponent : public UMeshComponent
{
	GENERATED_BODY()
private:
	UPROPERTY(EditAnywhere, Category="Settings", meta=(AllowPrivateAccess))
	TObjectPtr<UVexKitAsset> Asset;
public:
	UPROPERTY(EditAnywhere, Category="Settings")
	FVexKitDrawSettings DrawSettings;

public:
	UVexKitMeshComponent();
	void SetAsset(const TObjectPtr<UVexKitAsset>& InAsset);
	const TObjectPtr<UVexKitAsset>& GetAsset() const { return Asset; };
	const TObjectPtr<UVexKitAsset>& GetAsset() { return Asset; };
	
	// 获取Volume Texture用于材质采样
	UFUNCTION(BlueprintCallable, Category="VexKit")
	UVolumeTexture* GetVolumeTexture(int32 Index = 0) const;
	
	UFUNCTION(BlueprintCallable, Category="VexKit")
	int32 GetNumVolumeTextures() const;
	
	// 获取Volume的世界空间边界信息用于材质中的UV计算
	UFUNCTION(BlueprintCallable, Category="VexKit")
	bool GetVolumeBounds(int32 Index, FVector& OutOrigin, FVector& OutSize) const;

private:
	virtual FPrimitiveSceneProxy* CreateSceneProxy() override;
	virtual FBoxSphereBounds CalcBounds(const FTransform& LocalToWorld) const override;
#if WITH_EDITOR
	virtual void PostEditChangeProperty(struct FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
};
