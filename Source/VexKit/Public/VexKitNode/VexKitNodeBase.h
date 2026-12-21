#pragma once

#include "CoreMinimal.h"
#include "InstancedStruct.h"
#include "VexKitType.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "StructUtils/InstancedStruct.h"
#include "VexKitNodeBase.generated.h"

/**
 * Pattern Type 枚举 - 定义属性调整的模式类型
 */
UENUM(BlueprintType)
enum class EVexKit_AttribAdjustPatternType : uint8
{
	CONSTANT,   // 常量模式：使用固定值
	RANDOM,     // 随机模式：生成随机值
	NOISE,      // 噪声模式：基于位置生成噪声值
	ATTRIBUTE,  // 属性模式：从其他属性读取值
};

UENUM(BlueprintType)
enum class EVexKit_AttributeClass : uint8
{
	VERTEX,
	POINT,
	PRIMITIVE,
	GLOBAL,
};

UENUM(BlueprintType)
enum class EVexKit_AttributeType : uint8
{
	FLOAT,
	VECTOR,
};

USTRUCT()
struct FVexKitNodeParameter
{
	GENERATED_BODY();
	UPROPERTY()
	int32 InputCount;
	UPROPERTY()
	bool bInputVariadic = false;
	UPROPERTY()
	int32 OutputCount;
	UPROPERTY()
	bool bOutputVariadic = false;
	UPROPERTY()
	uint64 Version = 0;
};

UCLASS(MinimalAPI)
class UVexKitNodeBase : public UObject
{
	GENERATED_BODY()
public:
	UPROPERTY()
	FName Category;
	UPROPERTY()
	FName Name;
	UPROPERTY()
	FName Icon;
public:
	virtual bool Cook(FVexKitDataNode& InNode) { return false; };
	virtual UScriptStruct* GetParameterType() { return FVexKitNodeParameter::StaticStruct(); };
	virtual bool OnParameterChanged(const FPropertyChangedEvent& InEvent, FVexKitDataNode& InNode);
protected:
	static bool ParseGroup(const FString& InGroup, TArray<FVexKit_GroupPatternData>& OutGroupPatternData, FString& OutLog);
	static bool ParseEdgeGroup(const FString& InGroup, TArray<FVexKit_EdgePatternData>& OutEdgePatternData, FString& OutLog);
	static TSet<FVexKit_Edge> FilterEdgesByPattern(FVexKit_VexContextInstance& VCI, const TArray<FVexKit_EdgePatternData>& Patterns, int64 Geometry = 0);
	static TSet<FVexKit_Edge> CollectAllEdges(FVexKit_VexContextInstance& VCI, int64 Geometry = 0);
	// Convenience function: filters edges by edge pattern string (e.g., "0 p1 2e0 p3-4")
	// Returns all edges if pattern is empty
	static TSet<FVexKit_Edge> FilterEdges(FVexKit_VexContextInstance& VCI, const FString& EdgePattern, FString& OutLog, int64 Geometry = 0);
};

USTRUCT()
struct FVexKitDataNodeLink
{
	GENERATED_BODY()
	UPROPERTY()
	FGuid Guid;
	UPROPERTY()
	int32 Index;
};

USTRUCT()
struct FVexKitDataNodePin
{
	GENERATED_BODY()
	UPROPERTY()
	TArray<FVexKitDataNodeLink> LinkedTo;
};

USTRUCT()
struct VEXKIT_API FVexKitDataNode
{
	GENERATED_BODY()
public:
	UPROPERTY()
	FGuid Guid;
	UPROPERTY()
	FInstancedStruct Parameter;
	UPROPERTY()
	TObjectPtr<UClass> Klass;
	UPROPERTY()
	FName DefaultName;
	UPROPERTY()
	FText InstanceName;
	UPROPERTY()
	FName DefaultIcon;
	UPROPERTY()
	FName DefaultCategory;
	UPROPERTY()
	bool bTemplate = false;
	UPROPERTY()
	bool bDisplay = false;
	UPROPERTY()
	bool bLock = false;
	UPROPERTY()
	bool bBypass = false;
	UPROPERTY()
	TArray<FVexKitDataNodePin> InputPins;
	UPROPERTY()
	TArray<FVexKitDataNodePin> OutputPins;
	UPROPERTY()
	FVector2D Position;
	UPROPERTY(Transient)
	FVexKit_GeoInput GeoInput;
	UPROPERTY(Transient)
	uint32 CookHash = -1;
	UPROPERTY(Transient)
	FDateTime CookTime;
	UPROPERTY(VisibleAnywhere, Category="Info", meta=(MultiLine=true))
	FString Log;
	UPROPERTY()
	FString LogParameterChanged;

	// 所属 Asset（Transient，不序列化）
	UPROPERTY(Transient)
	TWeakObjectPtr<class UVexKitAsset> OwnerAsset;

	bool Cook();
	uint32 CalcCookHash();
	void FetchLog(FVexKit_VexContext& InVexContext);
};
