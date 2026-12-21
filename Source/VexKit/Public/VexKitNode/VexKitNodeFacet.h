#pragma once
#include "CoreMinimal.h"
#include "VexKitNodeBase.h"
#include "VexKitNodeFacet.generated.h"

UENUM(BlueprintType)
enum class EVexKitFacetConsolidate : uint8
{
	NoConsolidate,       // 不合并
	ConsolidatePoints,   // 合并点
	ConsolidateNormals   // 合并法线
};

USTRUCT(BlueprintType)
struct FVexKitNodeFacetParameter : public FVexKitNodeParameter
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Parameter")
	FString Group;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Normals")
	bool bPreComputeNormals = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Normals")
	bool bMakeNormalsUnitLength = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Points")
	bool bUniquePoints = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Points")
	EVexKitFacetConsolidate Consolidate = EVexKitFacetConsolidate::NoConsolidate;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Points", meta=(ClampMin="0.0", EditCondition="Consolidate!=EVexKitFacetConsolidate::NoConsolidate"))
	double Distance = 0.001;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cusp")
	bool bCuspPolygons = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cusp", meta=(ClampMin="0.0", ClampMax="180.0", EditCondition="bCuspPolygons"))
	double CuspAngle = 60.0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cleanup")
	bool bRemoveDegenerate = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Cleanup")
	bool bOrientPolygons = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Normals")
	bool bPostComputeNormals = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Normals")
	bool bReverseNormals = false;
	
	FVexKitNodeFacetParameter() { InputCount = 1; OutputCount = 1; }
};

UCLASS()
class VEXKIT_API UVexKitNodeFacet : public UVexKitNodeBase
{
	GENERATED_BODY()
	UVexKitNodeFacet() : UVexKitNodeBase() { Category = TEXT("Polygon"); Name = TEXT("Facet"); Icon = TEXT("VexKitEditor.NodeIcons.SOP.facet"); }
public:
	virtual bool Cook(FVexKitDataNode& InNode) override;
	virtual UScriptStruct* GetParameterType() override { return FVexKitNodeFacetParameter::StaticStruct(); }
};
