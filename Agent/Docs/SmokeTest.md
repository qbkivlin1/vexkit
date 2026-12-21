# VexKit 冒烟测试规范

## 1. 测试目标

### 1.1 核心目标
- **节点创建验证**：确保所有200+节点类型可正常创建
- **崩溃清零**：消除所有节点创建、连接、执行过程中的崩溃
- **Houdini对齐**：参数名称、功能行为与Houdini SOP节点保持一致

### 1.2 测试范围
| 类别 | 数量 | 说明 |
|------|------|------|
| SOP节点 | ~180 | 几何操作节点 |
| VOP节点 | ~20 | 着色器/表达式节点 |
| 工具节点 | ~10 | 辅助工具节点 |

## 2. UE状态检测

### 2.1 检测脚本
```bash
# 独立检测
python Agent/Tools/scripts/ue_health.py

# MCP调用自动检测
python Agent/Tools/scripts/mcp_call.py <tool_name>
```

### 2.2 状态诊断码
| 诊断码 | 含义 | 处理方式 |
|--------|------|----------|
| `healthy` | UE正常运行 | 继续测试 |
| `not_running` | UE未启动 | 启动UE后重试 |
| `fatal_dialog` | Fatal弹窗 | 关闭弹窗，分析崩溃，修复后重启 |
| `not_responding` | UE挂起 | 强制关闭，分析日志，修复后重启 |
| `crashed_recently` | 最近崩溃 | 分析Crashes目录，修复后重启 |

### 2.3 MCP调用错误码
| 错误码 | 含义 |
|--------|------|
| `ue_not_running` | UE未启动 |
| `ue_fatal_dialog` | UE显示Fatal弹窗 |
| `ue_not_responding` | UE进程挂起 |
| `ue_crashed` | UE最近崩溃 |
| `ue_hung_during_call` | MCP调用期间UE挂起 |
| `ue_crashed_during_call` | MCP调用期间UE崩溃 |
| `mcp_timeout` | MCP超时但UE正常 |

## 3. 测试流程

### 3.1 冒烟测试步骤
```
1. 启动UE Editor
2. 运行ue_health.py确认状态healthy
3. 创建测试用VexKitAsset
4. 遍历所有节点类型执行创建测试
5. 记录失败节点和错误信息
6. 分析崩溃日志（如有）
7. 生成测试报告
```

### 3.2 单节点测试
```python
# 调用vexkit_create_node
args = {
    "GraphPath": "/Game/Test/SmokeTest.SmokeTest",
    "NodeType": "box"
}
result = call_mcp("vexkit_create_node", args)

# 验证结果
if result.get("data", {}).get("error"):
    # 失败
else:
    # 成功
```

## 4. 崩溃处理

### 4.1 崩溃分析流程
```
1. 读取 Saved/Logs/<ProjectName>.log 获取崩溃前日志
2. 检查 Saved/Crashes/ 目录找到最新minidump
3. 分析CrashContext.runtime-xml获取错误信息
4. 定位崩溃代码位置
5. 添加UE_LOG调试（如需要）
6. 修复并验证
```

### 4.2 常见崩溃类型
| 错误信息 | 原因 | 解决方案 |
|----------|------|----------|
| `EXCEPTION_ACCESS_VIOLATION` | 空指针/野指针 | 添加空指针检查 |
| `container element already comes from container` | TArray迭代器失效 | 使用索引遍历或复制后遍历 |
| `Stack overflow` | 无限递归 | 检查递归终止条件 |
| `Pure virtual function call` | 虚函数表损坏 | 检查对象生命周期 |

### 4.3 崩溃修复后验证
```
1. 编译通过（LiveCoding或Compile.bat）
2. 重启UE
3. 重新执行导致崩溃的操作
4. 确认无崩溃
5. 继续冒烟测试
```

## 5. Houdini对齐

### 5.1 对齐检查流程
```
1. 获取Houdini文档：https://www.sidefx.com/docs/houdini/nodes/sop/<node_name>.html
2. 读取VexKit节点参数定义：Source/VexKit/Public/VexKitNode/VexKitNode<Name>.h
3. 对比参数列表，标记缺失/差异
4. 评估功能完整度
5. 生成对齐报告
```

### 5.2 参数对齐检查项
| 检查项 | 说明 |
|--------|------|
| 参数名称 | 与Houdini参数名一致（驼峰转换） |
| 参数类型 | float/int/vector/enum等类型匹配 |
| 默认值 | 与Houdini默认值相同 |
| 参数范围 | ClampMin/ClampMax与Houdini一致 |
| 参数分组 | Category与Houdini Tab对应 |

### 5.3 功能对齐检查项
| 检查项 | 说明 |
|--------|------|
| 输入数量 | InputCount与Houdini一致 |
| 输出数量 | OutputCount与Houdini一致 |
| 核心算法 | 几何处理逻辑与Houdini一致 |
| 属性传递 | 点/面/顶点属性传递规则一致 |
| Group支持 | 支持Group过滤 |
| 边界处理 | 空输入、异常参数处理一致 |

### 5.4 对齐等级定义
| 等级 | 参数覆盖率 | 功能覆盖率 | 说明 |
|------|-----------|-----------|------|
| A | ≥90% | ≥90% | 完全对齐 |
| B | ≥70% | ≥70% | 基本对齐，缺少高级功能 |
| C | ≥50% | ≥50% | 部分对齐，核心功能可用 |
| D | <50% | <50% | 严重不足，需要补充 |

### 5.5 已知对齐差距示例

#### Clip节点 (等级B)
| Houdini参数 | VexKit | 状态 |
|------------|--------|------|
| Group | Group | ✅ |
| Clip Attribute | - | ❌缺失 |
| Keep | Keep | ✅ |
| Orient Plane with | - | ❌缺失Transform模式 |
| Origin | Origin | ✅ |
| Direction | Direction | ✅ |
| Distance | Distance | ✅ |
| Snapping Tolerance | SnapTolerance | ✅ |
| Fill Polygons | bFillClipPlane | ✅ |
| Split Connectivity | - | ❌缺失 |
| Clipped Edges Group | ClippedEdgesGroup | ✅ |
| Above/Below Primitives Group | - | ❌缺失 |

#### PolyExtrude节点 (等级D)
| Houdini参数 | VexKit | 状态 |
|------------|--------|------|
| Group | - | ❌缺失 |
| Distance | ExtrudeDistance | ✅ |
| Inset | - | ❌缺失 |
| Twist | - | ❌缺失 |
| Divisions | - | ❌缺失 |
| Extrusion Mode | - | ❌缺失 |
| Output Groups | - | ❌缺失 |
| Normals | - | ❌缺失 |
| UV | - | ❌缺失 |

### 5.6 参考文档
- Houdini官方文档：`https://www.sidefx.com/docs/houdini/nodes/sop/<node_name>.html`
- 实现节点前必须查阅对应文档
- 对齐检查工具：`Agent/Tools/scripts/param_align_check.py`

## 6. 验收标准

### 6.1 冒烟测试通过标准
- [ ] 所有节点类型创建成功率 100%
- [ ] 无崩溃（Fatal Error = 0）
- [ ] 无挂起（Hang = 0）
- [ ] MCP响应时间 < 5s

### 6.2 功能验收标准
- [ ] 参数名称与Houdini一致
- [ ] 核心功能行为与Houdini一致
- [ ] 边界情况处理正确
- [ ] 错误信息清晰可理解

### 6.3 代码质量标准
- [ ] 无编译警告
- [ ] 无内存泄漏
- [ ] 代码风格统一
- [ ] 关键路径有日志

## 7. 测试报告格式

### 7.1 报告模板
```markdown
## VexKit 冒烟测试报告

**测试时间**: YYYY-MM-DD HH:MM
**测试环境**: UE 5.5 / Windows 11

### 测试结果
- 节点总数: N
- 成功: X (XX%)
- 失败: Y (YY%)
- 崩溃: Z

### 失败节点
| 节点 | 错误类型 | 错误信息 |
|------|----------|----------|
| xxx | crash | ... |

### 待修复问题
1. ...
2. ...

### 下一步计划
1. ...
```

### 7.2 报告时机
- 冒烟测试完成后
- 发现重大问题时
- 修复完成后验证通过时

## 8. 测试脚本位置

```
Plugins/VexKit/Agent/
├── Tools/
│   ├── scripts/
│   │   ├── mcp_call.py      # MCP调用脚本
│   │   ├── ue_health.py     # UE健康检测
│   │   ├── Compile.bat      # 离线编译
│   │   └── live_debug.py    # 调试辅助
│   ├── mcp_outputs/         # MCP调用结果
│   └── temp/                # 临时文件
└── Docs/
    └── SmokeTest.md         # 本文档
```

## 9. 历史记录

### 2025-12-17
- 冒烟测试 200/200 节点创建通过（无崩溃）
- 移除自动保存功能（导致D3D12RHI崩溃）
- 新增UE健康检测脚本
- **发现问题**：冒烟测试只验证节点创建，未验证参数/功能对齐
- **待办**：需要进行Houdini参数对齐检查

---
*文档维护: AI Agent*
*最后更新: 2025-12-17*
