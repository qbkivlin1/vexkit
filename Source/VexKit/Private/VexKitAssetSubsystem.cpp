#include "VexKitAssetSubsystem.h"

#include "RenderGraphBuilder.h"
#include "VexKitNode/VexKitNodeBase.h"

void UVexKitAssetSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	InitTemplateDataNodes();
	InitAssetRHIUpdate();
}

void UVexKitAssetSubsystem::Deinitialize()
{
	Super::Deinitialize();
	TemplateDataNodes.Reset();
	DeinitAssetRHIUpdate();
}

void UVexKitAssetSubsystem::InitAssetRHIUpdate()
{
	AssetRHIUpdateDelegateHandle = GEngine->GetPostRenderDelegateEx().AddUObject(this, &UVexKitAssetSubsystem::OnAssetRHIUpdate);
}
void UVexKitAssetSubsystem::DeinitAssetRHIUpdate()
{
	GEngine->GetPostRenderDelegateEx().Remove(AssetRHIUpdateDelegateHandle);
}
void UVexKitAssetSubsystem::OnAssetRHIUpdate(FRDGBuilder& GraphBuilder)
{
	while(!AssetRHIUpdateQueue.IsEmpty())
	{
		TFunction<void(FRHICommandListImmediate&)> Task;
		AssetRHIUpdateQueue.Dequeue(Task);
		Task(GraphBuilder.RHICmdList);
	}
}

void UVexKitAssetSubsystem::AddAssetRHIUpdateTask(TFunction<void(FRHICommandListImmediate& RHICmdList)>&& Task)
{
	AssetRHIUpdateQueue.Enqueue(Task);
}

TArray<TSharedPtr<FVexKitDataNode>>& UVexKitAssetSubsystem::GetTemplateDataNodes()
{
	return TemplateDataNodes;
}

void UVexKitAssetSubsystem::RefreshTemplateDataNodes()
{
	TemplateDataNodes.Reset();
	InitTemplateDataNodes();
	UE_LOG(LogTemp, Log, TEXT("[VexKitAssetSubsystem] Refreshed %d template nodes"), TemplateDataNodes.Num());
}

void UVexKitAssetSubsystem::InitTemplateDataNodes()
{
	TArray<UClass*> DerivedClasses;
	GetDerivedClasses(UVexKitNodeBase::StaticClass(), DerivedClasses, true);

	for (UClass*& DerivedClass : DerivedClasses)
	{
		UPackage* Outer = DerivedClass->GetOuterUPackage();
		if(!Outer) continue;
		if(!Outer->IsFullyLoaded()) { Outer->FullyLoad(); };

		UVexKitNodeBase* NodeCDO = Cast<UVexKitNodeBase>(DerivedClass->ClassDefaultObject);
		if(!IsValid(NodeCDO)) continue;

		const UScriptStruct* NodeContextStruct = NodeCDO->GetParameterType();
		if(!IsValid(NodeContextStruct)) continue;

		TSharedPtr<FVexKitDataNode> DataNode = MakeShared<FVexKitDataNode>();
		DataNode->Klass = DerivedClass;
		DataNode->Parameter.InitializeAs(NodeContextStruct);
		DataNode->DefaultName = NodeCDO->Name;
		DataNode->InstanceName = FText::FromName(NodeCDO->Name);
		DataNode->DefaultIcon = NodeCDO->Icon;
		DataNode->DefaultCategory = NodeCDO->Category;
		const FVexKitNodeParameter& VexKitNodeContextBase = DataNode->Parameter.Get<FVexKitNodeParameter>();
		DataNode->InputPins.SetNum(VexKitNodeContextBase.InputCount);
		DataNode->OutputPins.SetNum(VexKitNodeContextBase.OutputCount);

		TemplateDataNodes.Push(MoveTemp(DataNode));
	}
}
