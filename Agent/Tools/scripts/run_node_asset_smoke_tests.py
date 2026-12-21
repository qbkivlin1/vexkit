import argparse
import json
import re
import sys
import time
from pathlib import Path


def load_cases(cases_dir: Path):
    cases = []
    for path in sorted(cases_dir.glob("*.json")):
        if path.name == "_index.json":
            continue
        try:
            data = json.loads(path.read_text(encoding="utf-8"))
            data["_case_path"] = path
            cases.append(data)
        except Exception as exc:
            print(f"Failed to read {path}: {exc}")
    return cases


def canonical(text: str) -> str:
    return "".join(ch.lower() for ch in text if ch.isalnum())


def extract_payload(result: dict):
    if isinstance(result, dict) and "data" in result and isinstance(result["data"], dict):
        return result["data"]
    return result


def extract_error(result: dict):
    if not isinstance(result, dict):
        return "Unknown error"
    if result.get("error"):
        return result.get("error")
    payload = extract_payload(result)
    if isinstance(payload, dict):
        for key in ("error", "Error"):
            if payload.get(key):
                return payload.get(key)
        status = payload.get("status") or payload.get("Status")
        if isinstance(status, str) and status.lower() == "error":
            return status
    return ""


def string_error(err):
    if not err:
        return ""
    if isinstance(err, dict):
        return err.get("message") or err.get("Message") or str(err)
    return str(err)


def safe_asset_name(name: str, fallback_index: int) -> str:
    safe = re.sub(r"[^A-Za-z0-9_]+", "_", name).strip("_")
    if not safe:
        safe = f"Node_{fallback_index:03d}"
    if not safe[0].isalpha():
        safe = f"Node_{safe}"
    if len(safe) > 50:
        safe = safe[:50].rstrip("_")
        if not safe:
            safe = f"Node_{fallback_index:03d}"
    return safe


def unique_name(base: str, used: dict) -> str:
    count = used.get(base, 0)
    if count == 0:
        used[base] = 1
        return base
    count += 1
    used[base] = count
    return f"{base}_{count}"


def main() -> int:
    parser = argparse.ArgumentParser(description="Create per-node VexKitAssets and run cook/inspect via MCP")
    parser.add_argument("--cases-dir", default=None, help="Directory containing node test cases")
    parser.add_argument("--asset-root", default="/Game/Tests/NodeAssets", help="Root path for generated assets")
    parser.add_argument("--reset-existing", action="store_true", help="Delete existing assets before recreating")
    parser.add_argument("--limit", type=int, default=0, help="Limit number of nodes to test")
    parser.add_argument("--resume", default=None, help="Resume after node name (case-sensitive)")
    parser.add_argument("--report", default=None, help="Write JSON report to this path")
    args = parser.parse_args()

    script_path = Path(__file__).resolve()
    plugin_root = script_path.parents[3]
    cases_dir = Path(args.cases_dir).resolve() if args.cases_dir else plugin_root / "Agent" / "Tests" / "Nodes"
    if not cases_dir.exists():
        print(f"Cases dir not found: {cases_dir}")
        return 1

    sys.path.append(str(script_path.parent))
    try:
        import mcp_call
    except Exception as exc:
        print(f"Failed to import mcp_call: {exc}")
        return 1

    def call(tool, call_args=None, timeout=60):
        return mcp_call.call_mcp(tool, call_args or {}, timeout)

    cases = load_cases(cases_dir)
    if not cases:
        print("No cases found")
        return 1

    skipped_cases = []
    resolved_names = {}
    list_resp = call("vexkit_list_nodes", {}, timeout=30)
    list_err = extract_error(list_resp)
    if not list_err:
        payload = extract_payload(list_resp)
        node_items = []
        if isinstance(payload, dict):
            node_items = payload.get("Nodes") or payload.get("nodes") or []
        for item in node_items:
            if not isinstance(item, dict):
                continue
            name = item.get("Name") or item.get("name")
            if not name:
                continue
            key = canonical(name)
            if key and key not in resolved_names:
                resolved_names[key] = name
        if resolved_names:
            filtered = []
            for case in cases:
                key = canonical(case.get("name", ""))
                resolved = resolved_names.get(key)
                if not resolved:
                    skipped_cases.append(case)
                    continue
                case["_resolved_name"] = resolved
                filtered.append(case)
            cases = filtered

    if args.resume:
        resume_key = args.resume
        trimmed = []
        found = False
        for case in cases:
            if found:
                trimmed.append(case)
                continue
            if case.get("name") == resume_key:
                found = True
                continue
        cases = trimmed

    if args.limit and args.limit > 0:
        cases = cases[: args.limit]

    base_by_profile = {
        "geo": "Box",
        "curve": "Line",
        "volume": "Volume",
    }

    special_inputs = {
        "copytopoints": ["Box", "PointGenerate"],
    }

    results = {
        "assetRoot": args.asset_root,
        "startTime": time.strftime("%Y-%m-%dT%H:%M:%S"),
        "total": len(cases) + len(skipped_cases),
        "runTotal": len(cases),
        "skipped": len(skipped_cases),
        "skippedNames": [c.get("name") for c in skipped_cases],
        "passed": 0,
        "failed": 0,
        "crashed": 0,
        "details": [],
    }

    used_names = {}

    for index, case in enumerate(cases, start=1):
        name = case.get("name")
        resolved_name = case.get("_resolved_name") or name
        category = case.get("category", "")
        profile = case.get("profile", "geo")
        input_count = int(case.get("inputCount", 0) or 0)

        asset_base = safe_asset_name(name or f"Node_{index:03d}", index)
        asset_name = unique_name(asset_base, used_names)
        asset_root = args.asset_root.rstrip("/")
        asset_path = f"{asset_root}/{asset_name}"

        print(f"[{index:03d}/{len(cases):03d}] {name} -> {asset_path}", end=" ", flush=True)

        case_result = {
            "name": name,
            "resolvedName": resolved_name,
            "category": category,
            "profile": profile,
            "inputCount": input_count,
            "assetPath": asset_path,
            "status": "unknown",
            "errors": [],
            "warnings": [],
            "nodes": {},
            "geo": {},
        }

        if args.reset_existing:
            call("vexkit_delete_asset", {"AssetPath": asset_path}, timeout=30)
            time.sleep(0.2)

        create_resp = call("vexkit_create_asset", {"AssetPath": asset_path}, timeout=30)
        create_err = extract_error(create_resp)
        if create_err and "exists" not in string_error(create_err).lower():
            case_result["status"] = "create_asset_failed"
            case_result["errors"].append(string_error(create_err))
            results["failed"] += 1
            results["details"].append(case_result)
            print("CREATE_ASSET_FAILED")
            continue
        if create_err and "exists" in string_error(create_err).lower():
            case_result["warnings"].append("asset_exists")

        key = canonical(name or "")
        input_types = special_inputs.get(key)
        if input_types is None:
            base_type = base_by_profile.get(profile, "Box")
            input_types = [base_type] * input_count

        input_node_ids = []
        for input_index, node_type in enumerate(input_types):
            create_resp = call(
                "vexkit_create_node",
                {
                    "NodeType": node_type,
                    "GraphPath": asset_path,
                    "Position": {"X": 0 + input_index * 250, "Y": 0},
                },
                timeout=30,
            )
            create_err = extract_error(create_resp)
            payload = extract_payload(create_resp)
            node_id = payload.get("nodeId") or payload.get("NodeId")
            if create_err or not node_id:
                case_result["status"] = "create_failed"
                case_result["errors"].append(f"input {input_index}: {string_error(create_err)}")
                break
            input_node_ids.append(node_id)

        if case_result["status"] == "create_failed":
            results["failed"] += 1
            results["details"].append(case_result)
            print("CREATE_FAILED")
            continue

        target_resp = call(
            "vexkit_create_node",
            {
                "NodeType": resolved_name,
                "GraphPath": asset_path,
                "Position": {"X": 600, "Y": 0},
            },
            timeout=30,
        )
        target_err = extract_error(target_resp)
        payload = extract_payload(target_resp)
        target_id = payload.get("nodeId") or payload.get("NodeId")
        if target_err or not target_id:
            case_result["status"] = "create_failed"
            case_result["errors"].append(f"target: {string_error(target_err)}")
            results["failed"] += 1
            results["details"].append(case_result)
            print("CREATE_FAILED")
            continue

        case_result["nodes"]["target"] = target_id

        for input_index, input_id in enumerate(input_node_ids):
            conn_resp = call(
                "vexkit_connect",
                {
                    "GraphPath": asset_path,
                    "FromNode": input_id,
                    "ToNode": target_id,
                    "FromPin": 0,
                    "ToPin": input_index,
                },
                timeout=30,
            )
            conn_err = extract_error(conn_resp)
            if conn_err:
                case_result["status"] = "connect_failed"
                case_result["errors"].append(f"connect {input_index}: {string_error(conn_err)}")
                break

        if case_result["status"] == "connect_failed":
            results["failed"] += 1
            results["details"].append(case_result)
            print("CONNECT_FAILED")
            continue

        save_resp = call("vexkit_save_asset", {"AssetPath": asset_path}, timeout=60)
        save_err = extract_error(save_resp)
        if save_err:
            case_result["warnings"].append(f"save_failed: {string_error(save_err)}")

        cook_resp = call("vexkit_cook", {"GraphPath": asset_path, "NodeId": target_id}, timeout=120)
        cook_err = extract_error(cook_resp)
        cook_payload = extract_payload(cook_resp)
        if cook_err:
            err_str = string_error(cook_err)
            case_result["status"] = "cook_failed"
            case_result["errors"].append(err_str)
            if "ue_not_responding" in err_str or "ue_crashed" in err_str:
                case_result["status"] = "crashed"
                results["crashed"] += 1
                results["details"].append(case_result)
                print("CRASHED")
                break
            results["failed"] += 1
            results["details"].append(case_result)
            print("COOK_FAILED")
            continue

        if not cook_payload.get("bSuccess") and str(cook_payload.get("status", "")).lower() != "success":
            case_result["status"] = "cook_failed"
            case_result["errors"].append("Cook returned bSuccess=false")
            results["failed"] += 1
            results["details"].append(case_result)
            print("COOK_FAILED")
            continue

        geo_resp = call("vexkit_inspect_geo", {"GraphPath": asset_path, "NodeId": target_id}, timeout=30)
        geo_err = extract_error(geo_resp)
        geo_payload = extract_payload(geo_resp)
        if geo_err:
            case_result["geo"]["error"] = string_error(geo_err)
        else:
            case_result["geo"] = {
                "points": geo_payload.get("pointCount") or geo_payload.get("PointCount") or 0,
                "prims": geo_payload.get("primCount") or geo_payload.get("PrimCount") or 0,
                "verts": geo_payload.get("vertexCount") or geo_payload.get("VertexCount") or 0,
            }

        case_result["status"] = "passed"
        results["passed"] += 1
        results["details"].append(case_result)
        pts = case_result["geo"].get("points", 0)
        prims = case_result["geo"].get("prims", 0)
        print(f"OK (pts={pts}, prims={prims})")

    results["endTime"] = time.strftime("%Y-%m-%dT%H:%M:%S")

    report_path = Path(args.report) if args.report else plugin_root / "Agent" / "Tools" / "mcp_outputs" / f"node_asset_smoke_{time.strftime('%Y%m%d_%H%M%S')}.json"
    report_path.write_text(json.dumps(results, indent=2, ensure_ascii=False), encoding="utf-8")
    print(f"\nReport: {report_path}")
    print(f"Passed: {results['passed']} Failed: {results['failed']} Crashed: {results['crashed']} Skipped: {results.get('skipped', 0)}")
    print(f"Run total: {results.get('runTotal', 0)} / {results.get('total', 0)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
