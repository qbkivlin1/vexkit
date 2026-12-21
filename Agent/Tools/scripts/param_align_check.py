"""
VexKit参数对齐检查工具
对比VexKit节点参数与Houdini文档，生成对齐报告
"""
import os, re, json, subprocess
from pathlib import Path
from datetime import datetime

PLUGIN_ROOT = Path(__file__).resolve().parents[3]
VEXKIT_NODE_DIR = PLUGIN_ROOT / "Source/VexKit/Public/VexKitNode"
OUTPUT_DIR = PLUGIN_ROOT / "Agent/Tools/mcp_outputs"

def parse_vexkit_params(node_name: str) -> dict:
    """解析VexKit节点参数定义"""
    header_file = VEXKIT_NODE_DIR / f"VexKitNode{node_name}.h"
    if not header_file.exists():
        # 尝试其他命名模式
        for f in VEXKIT_NODE_DIR.glob(f"*{node_name}*.h"):
            header_file = f
            break
    if not header_file.exists():
        return {"error": f"Header not found: {header_file}"}
    
    content = header_file.read_text(encoding='utf-8', errors='ignore')
    
    # 提取参数结构体
    param_pattern = r'struct\s+(\w*Parameter)\s*:\s*public\s+FVexKitNodeParameter\s*\{([^}]+(?:\{[^}]*\}[^}]*)*)\}'
    match = re.search(param_pattern, content, re.DOTALL)
    if not match:
        return {"error": "Parameter struct not found", "file": str(header_file)}
    
    struct_name = match.group(1)
    struct_body = match.group(2)
    
    # 提取UPROPERTY参数
    params = []
    uprop_pattern = r'UPROPERTY\([^)]*\)\s*(\w+)\s+(\w+)\s*(?:=\s*([^;]+))?;'
    for m in re.finditer(uprop_pattern, struct_body):
        param_type, param_name, default_value = m.groups()
        params.append({
            "name": param_name,
            "type": param_type,
            "default": default_value.strip() if default_value else None
        })
    
    return {
        "node": node_name,
        "struct": struct_name,
        "file": str(header_file),
        "params": params,
        "param_count": len(params)
    }

def compare_params(vexkit_params: list, houdini_params: list) -> dict:
    """对比参数列表"""
    vexkit_names = {p["name"].lower() for p in vexkit_params}
    houdini_names = {p.lower() for p in houdini_params}
    
    matched = vexkit_names & houdini_names
    vexkit_only = vexkit_names - houdini_names
    houdini_only = houdini_names - vexkit_names
    
    coverage = len(matched) / len(houdini_names) * 100 if houdini_names else 0
    
    return {
        "matched": list(matched),
        "vexkit_only": list(vexkit_only),
        "houdini_only": list(houdini_only),
        "coverage_percent": round(coverage, 1),
        "grade": "A" if coverage >= 90 else "B" if coverage >= 70 else "C" if coverage >= 50 else "D"
    }

def check_node(node_name: str, houdini_params: list = None) -> dict:
    """检查单个节点的参数对齐情况"""
    result = {
        "node": node_name,
        "timestamp": datetime.now().isoformat(),
        "houdini_doc": f"https://www.sidefx.com/docs/houdini/nodes/sop/{node_name.lower()}.html"
    }
    
    # 解析VexKit参数
    vexkit = parse_vexkit_params(node_name)
    result["vexkit"] = vexkit
    
    if "error" in vexkit:
        result["status"] = "error"
        return result
    
    # 如果提供了Houdini参数列表，进行对比
    if houdini_params:
        comparison = compare_params(vexkit["params"], houdini_params)
        result["comparison"] = comparison
        result["status"] = "checked"
    else:
        result["status"] = "vexkit_only"
    
    return result

def batch_check(node_list: list) -> dict:
    """批量检查多个节点"""
    results = []
    for node in node_list:
        if isinstance(node, str):
            results.append(check_node(node))
        elif isinstance(node, dict):
            results.append(check_node(node["name"], node.get("houdini_params")))
    
    # 统计
    total = len(results)
    errors = sum(1 for r in results if r.get("status") == "error")
    checked = sum(1 for r in results if r.get("status") == "checked")
    
    return {
        "timestamp": datetime.now().isoformat(),
        "total": total,
        "errors": errors,
        "checked": checked,
        "results": results
    }

def list_all_nodes() -> list:
    """列出所有VexKit节点"""
    nodes = []
    for f in VEXKIT_NODE_DIR.glob("VexKitNode*.h"):
        name = f.stem.replace("VexKitNode", "")
        if name and name != "Base":
            nodes.append(name)
    return sorted(nodes)

if __name__ == "__main__":
    import sys
    
    if len(sys.argv) < 2:
        print("Usage:")
        print("  python param_align_check.py list              # 列出所有节点")
        print("  python param_align_check.py check <node>      # 检查单个节点")
        print("  python param_align_check.py batch <nodes...>  # 批量检查")
        sys.exit(0)
    
    cmd = sys.argv[1]
    
    if cmd == "list":
        nodes = list_all_nodes()
        print(f"Found {len(nodes)} nodes:")
        for n in nodes:
            print(f"  - {n}")
    
    elif cmd == "check" and len(sys.argv) >= 3:
        node = sys.argv[2]
        result = check_node(node)
        print(json.dumps(result, indent=2, ensure_ascii=False))
    
    elif cmd == "batch":
        nodes = sys.argv[2:] if len(sys.argv) > 2 else list_all_nodes()[:10]
        result = batch_check(nodes)
        
        # 保存结果
        output_file = OUTPUT_DIR / f"param_align_{datetime.now().strftime('%Y%m%d_%H%M%S')}.json"
        output_file.write_text(json.dumps(result, indent=2, ensure_ascii=False), encoding='utf-8')
        print(f"Report saved to: {output_file}")
        print(f"Total: {result['total']}, Errors: {result['errors']}, Checked: {result['checked']}")
