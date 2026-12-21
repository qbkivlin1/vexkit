// Fill out your copyright notice in the Description page of Project Settings.

#include "VexKitNode/VexKitNodeAttribExpression.h"
#include "VexKitScriptSubsystem.h"
#include "VexKitFunctionInternal.h"
#include "Utils/VexKitUtils.h"
#include "VexKitNode/VexKitNodeAttribWrangle.h"

bool UVexKitNodeAttribExpression::Cook(FVexKitDataNode& InNode)
{
	using namespace VexKit_Func::Topology;
	using namespace VexKit_Func::Attribute;
	using namespace VexKit_Utils;
	
	const FVexKitNodeAttribExpressionParameter& Parameter = InNode.Parameter.Get<FVexKitNodeAttribExpressionParameter>();

	// 构建VEX代码
	// 将表达式包装成完整的VEX语句
	FString VexCode;
	for (const FVexKit_AttribExpression& AttributeExpression : Parameter.AttributeExpressions)
	{
		VexCode += FString::Printf(TEXT("{ @%s = %s; }\n"), *AttributeExpression.AttributeName, *AttributeExpression.VEXExpression);
	}

	FVexKitNodeAttribWrangleParameter WrangleParameter;
	WrangleParameter.Group = Parameter.Group;
	WrangleParameter.VexExpression = VexCode;
	WrangleParameter.RunOver = Parameter.AttributeClass;

	FVexKitDataNode NodeWrangle;
	NodeWrangle.Parameter = FInstancedStruct::Make(WrangleParameter);
	NodeWrangle.GeoInput = InNode.GeoInput;

	UVexKitNodeAttributeWrangle* WrangleCDO = Cast<UVexKitNodeAttributeWrangle>(UVexKitNodeAttributeWrangle::StaticClass()->ClassDefaultObject);
	const bool bCookSuccess = WrangleCDO->Cook(NodeWrangle);

	// 提交修改
	InNode.GeoInput.Outputs = NodeWrangle.GeoInput.Outputs;
	
	return bCookSuccess;
}
