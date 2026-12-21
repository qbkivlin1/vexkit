#pragma once
#include "CoreMinimal.h"
#include "VexKitModule.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeEdit.generated.h"

UENUM(BlueprintType)
enum class EVexKit_NodeEditCmdType : uint8 { None, AddPoint, RemovePoint, AddPrim, RemovePrim };

USTRUCT(BlueprintType)
struct FVexKit_NodeEditCommand
{
	GENERATED_BODY()
	UPROPERTY()
	EVexKit_NodeEditCmdType CmdType = EVexKit_NodeEditCmdType::None;
	FVexKit_NodeEditCommand() = default;
	FVexKit_NodeEditCommand(EVexKit_NodeEditCmdType InCmdType) : CmdType(InCmdType) {}
};

USTRUCT(BlueprintType)
struct FVexKit_NodeEditCommand_AddPoint : public FVexKit_NodeEditCommand
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	TArray<FVector> Points;
	FVexKit_NodeEditCommand_AddPoint() : FVexKit_NodeEditCommand(EVexKit_NodeEditCmdType::AddPoint) {}
};

USTRUCT(BlueprintType)
struct FVexKit_NodeEditCommand_RemovePoint : public FVexKit_NodeEditCommand
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	TArray<int64> PointIndices;
	FVexKit_NodeEditCommand_RemovePoint() : FVexKit_NodeEditCommand(EVexKit_NodeEditCmdType::RemovePoint) {}
};

USTRUCT(BlueprintType)
struct FVexKit_NodeEditCommand_AddPrim : public FVexKit_NodeEditCommand
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	TArray<int64> PointIndices;
	FVexKit_NodeEditCommand_AddPrim() : FVexKit_NodeEditCommand(EVexKit_NodeEditCmdType::AddPrim) {}
};

USTRUCT(BlueprintType)
struct FVexKit_NodeEditCommand_RemovePrim : public FVexKit_NodeEditCommand
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	TArray<int64> PrimIndices;
	FVexKit_NodeEditCommand_RemovePrim() : FVexKit_NodeEditCommand(EVexKit_NodeEditCmdType::RemovePrim) {}
};

USTRUCT(BlueprintType)
struct FVexKitNodeEditParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	TArray<TInstancedStruct<FVexKit_NodeEditCommand>> Commands;
	FVexKitNodeEditParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeEdit : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeEdit() : UVexKitNodeBase() { Category = TEXT("Manipulate"); Name = "Edit"; Icon = TEXT("VexKitEditor.NodeIcons.SOP.edit"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeEditParameter::StaticStruct(); }
};
