#pragma once

#include "CoreMinimal.h"
#include "Subsystems/EngineSubsystem.h"
#include "VexKitNode/VexKitNodeBase.h"
#include "VexKitAssetSubsystem.generated.h"
UCLASS()
class VEXKIT_API UVexKitAssetSubsystem : public UEngineSubsystem
{
	GENERATED_BODY()

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
public:
	TArray<TSharedPtr<FVexKitDataNode>>& GetTemplateDataNodes();
	void AddAssetRHIUpdateTask(TFunction<void(FRHICommandListImmediate& RHICmdList)>&& Task);
	// LiveCoding 后刷新节点模板列表
	void RefreshTemplateDataNodes();
protected:
	TArray<TSharedPtr<FVexKitDataNode>> TemplateDataNodes;
	void InitTemplateDataNodes();

	void InitAssetRHIUpdate();
	void DeinitAssetRHIUpdate();
	void OnAssetRHIUpdate(FRDGBuilder& GraphBuilder);
	TQueue<TFunction<void(FRHICommandListImmediate& RHICmdList)>> AssetRHIUpdateQueue;
	FDelegateHandle AssetRHIUpdateDelegateHandle;
};
