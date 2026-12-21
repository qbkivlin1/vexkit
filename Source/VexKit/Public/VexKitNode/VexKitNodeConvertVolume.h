#pragma once
#include "VexKitNode.h"

// Convert Volume - Volume到多边形的转换
class VEXKIT_API FVexKitNodeConvertVolume : public FVexKitNode
{
public:
	VEXKIT_NODE_HEADER(ConvertVolume)

	// 转换模式
	enum class EConvertMode : uint8
	{
		IsoSurface,  // 等值面（Marching Cubes）
		Points,      // 转为点云
		Boxes        // 转为体素盒子
	};

	EConvertMode ConvertMode = EConvertMode::IsoSurface;
	double IsoValue = 0.0;           // 等值面阈值
	bool bComputeNormals = true;     // 计算法线
	double PointDensity = 1.0;       // 点云密度（0-1）
	double BoxThreshold = 0.0;       // 盒子显示阈值
	FString VolumeName = TEXT("*");  // Volume名称过滤

private:
	void ConvertToIsoSurface(FVexKit_Geo& OutGeo, FVexKit_Volume* Vol);
	void ConvertToPoints(FVexKit_Geo& OutGeo, FVexKit_Volume* Vol);
	void ConvertToBoxes(FVexKit_Geo& OutGeo, FVexKit_Volume* Vol);
	
	// Marching Cubes辅助
	double SampleVolume(FVexKit_Volume* Vol, int32 X, int32 Y, int32 Z);
	FVector3d InterpolateVertex(const FVector3d& P1, const FVector3d& P2, double V1, double V2);
};
