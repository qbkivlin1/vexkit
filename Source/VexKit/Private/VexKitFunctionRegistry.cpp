// Copyright VexKit. All Rights Reserved.
#include "VexKitFunctionRegistry.h"

void FVexFuncRegistry::Initialize() {
	if (bInitialized) return;
	bInitialized = true;
	
	// 执行所有静态注册器
	for (auto Func : StaticRegistrars) {
		Func(*this);
	}
}
