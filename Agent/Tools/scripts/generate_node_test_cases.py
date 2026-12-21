import argparse
import json
import re
from pathlib import Path


def canonical_key(value: str) -> str:
    return re.sub(r"[^a-z0-9]", "", value.lower())


def extract_constructor_body(text: str, class_name: str) -> str:
    ctor_match = re.search(rf"\b{re.escape(class_name)}\s*\([^)]*\)", text, re.S)
    if not ctor_match:
        return ""
    start = text.find("{", ctor_match.end())
    if start == -1:
        return ""
    depth = 0
    for i in range(start, len(text)):
        ch = text[i]
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
            if depth == 0:
                return text[start + 1 : i]
    return ""


def parse_header(header_path: Path) -> list[dict]:
    text = header_path.read_text(encoding="utf-8", errors="ignore")
    if header_path.stem == "VexKitNodeBase":
        return []

    class_matches = list(
        re.finditer(
            r"\bclass\s+(?:\w+\s+)*?(UVexKitNode\w+)\s*:\s*public\s+UVexKitNode\w+",
            text,
        )
    )
    if not class_matches:
        return []

    metas: list[dict] = []
    for class_match in class_matches:
        class_name = class_match.group(1)
        if class_name == "UVexKitNodeBase":
            continue

        ctor_body = extract_constructor_body(text, class_name)
        name_match = re.search(r"\bName\s*=\s*(?:TEXT\()?\"([^\"]+)\"\)?", ctor_body)
        category_match = re.search(r"\bCategory\s*=\s*(?:TEXT\()?\"([^\"]+)\"\)?", ctor_body)

        fallback_name = class_name.replace("UVexKitNode", "")
        name = name_match.group(1) if name_match else fallback_name
        category = category_match.group(1) if category_match else ""

        input_count = None
        output_count = None
        input_variadic = False
        output_variadic = False

        param_struct = f"FVexKitNode{fallback_name}Parameter"
        ctor_match = re.search(rf"{re.escape(param_struct)}\s*\(\)\s*\{{([^}}]*)\}}", text, re.S)
        if not ctor_match:
            ctor_match = re.search(r"FVexKitNode\w+Parameter\s*\(\)\s*\{([^}]*)\}", text, re.S)
        if ctor_match:
            param_body = ctor_match.group(1)
            m_in = re.search(r"InputCount\s*=\s*(\d+)", param_body)
            m_out = re.search(r"OutputCount\s*=\s*(\d+)", param_body)
            input_count = int(m_in.group(1)) if m_in else None
            output_count = int(m_out.group(1)) if m_out else None
            if re.search(r"bInputVariadic\s*=\s*true", param_body):
                input_variadic = True
            if re.search(r"bOutputVariadic\s*=\s*true", param_body):
                output_variadic = True

        metas.append(
            {
                "name": name,
                "category": category,
                "inputCount": input_count if input_count is not None else 0,
                "outputCount": output_count if output_count is not None else 1,
                "inputVariadic": input_variadic,
                "outputVariadic": output_variadic,
                "sourceHeader": str(header_path.as_posix()),
                "_key": canonical_key(name),
            }
        )

    return metas


def infer_profile(name: str, category: str) -> str:
    lname = name.lower()
    lcat = category.lower()
    if "volume" in lname or "volume" in lcat:
        return "volume"
    if "spline" in lname or "curve" in lname or "spline" in lcat or "curve" in lcat:
        return "curve"
    return "geo"


def main() -> int:
    parser = argparse.ArgumentParser(description="Generate per-node test case specs from VexKit headers")
    parser.add_argument("--plugin-root", default=None, help="Path to Plugins/VexKit root")
    parser.add_argument("--out-dir", default=None, help="Output directory for node cases")
    args = parser.parse_args()

    script_path = Path(__file__).resolve()
    plugin_root = Path(args.plugin_root).resolve() if args.plugin_root else script_path.parents[3]
    node_dir = plugin_root / "Source" / "VexKit" / "Public" / "VexKitNode"
    out_dir = Path(args.out_dir).resolve() if args.out_dir else plugin_root / "Agent" / "Tests" / "Nodes"
    out_dir.mkdir(parents=True, exist_ok=True)

    headers = sorted(node_dir.glob("VexKitNode*.h"))
    if not headers:
        print(f"No headers found in {node_dir}")
        return 1

    cases = []
    for header in headers:
        metas = parse_header(header)
        if not metas:
            continue
        for meta in metas:
            meta["profile"] = infer_profile(meta["name"], meta["category"])
            # Store path relative to plugin root for readability
            try:
                meta["sourceHeader"] = str(header.relative_to(plugin_root).as_posix())
            except ValueError:
                pass
            cases.append(meta)

    # Clean old cases
    for path in out_dir.glob("*.json"):
        if path.name != "_index.json":
            path.unlink(missing_ok=True)

    # Write per-node files
    written = 0
    for meta in cases:
        out_path = out_dir / f"{meta['name']}.json"
        record = {k: v for k, v in meta.items() if not k.startswith("_")}
        out_path.write_text(json.dumps(record, indent=2, ensure_ascii=False), encoding="utf-8")
        written += 1

    # Write index file
    index_path = out_dir / "_index.json"
    index_payload = {
        "count": len(cases),
        "nodes": [
            {"name": c["name"], "category": c["category"], "inputCount": c["inputCount"], "profile": c["profile"]}
            for c in cases
        ],
    }
    index_path.write_text(json.dumps(index_payload, indent=2, ensure_ascii=False), encoding="utf-8")

    print(f"Wrote {written} node cases to {out_dir}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
