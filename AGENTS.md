# Repository Guidelines

## Project Structure & Module Organization
- `Source/VexKit/`: Core runtime module (node implementations, data types).
- `Source/VexKitEditor/`: Editor-only UI and tooling.
- `Source/VexKitMCP/`: MCP server, tool handlers, and bridge scripts.
- `Agent/Tools/scripts/`: Automation utilities (MCP calls, health checks, smoke tests).
- `Agent/Tests/Nodes/`: Per-node JSON test case definitions.
- `Resources/`: Editor icons and plugin resources.
- `Content/`: Plugin assets (generated test assets live under `/Game/...`).

## Build, Test, and Development Commands
- Build editor + shaders: `Agent/Tools/scripts/Compile.bat`
- Start UE: `<UE_ENGINE_ROOT>\Engine\Binaries\Win64\UnrealEditor.exe <PROJECT_ROOT>\<ProjectName>.uproject`
- UE health check: `python Agent/Tools/scripts/ue_health.py`
- MCP smoke tests (single graph): `python Agent/Tools/scripts/run_node_smoke_tests.py`
- MCP per-asset smoke tests: `python Agent/Tools/scripts/run_node_asset_smoke_tests.py --reset-existing`
- Direct MCP call: `python Agent/Tools/scripts/mcp_call.py vexkit_list_nodes`

## Coding Style & Naming Conventions
- C++ follows Unreal style: tabs for indentation, braces on new lines, `U`/`F`/`A`/`E` prefixes, and `b` prefix for bools.
- Use `TEXT("...")` for string literals in C++.
- Python scripts use 4-space indentation and avoid non-ASCII unless necessary.
- Node and asset names should be stable and readable (e.g., `CopyToPoints`, `Volume FFT`).

## Testing Guidelines
- Node coverage lives in `Agent/Tests/Nodes/*.json`.
- Smoke tests must create nodes, connect required inputs, cook, and validate with `vexkit_inspect_geo`.
- Store test outputs in `Agent/Tools/mcp_outputs/` (ignored by git).
- If UE crashes, inspect `Saved/Crashes/` and `Saved/Logs/<ProjectName>.log`.

## Commit & Pull Request Guidelines
- Commit messages use short, imperative sentences (e.g., “Harden MCP port selection”).
- PRs should include: summary, test commands run, and crash logs or screenshots when relevant.
- Link related issues and note any data migrations or asset changes.

## Configuration Notes
- MCP port discovery uses `Saved/VexKitMCP/port.txt` or `VEXKIT_MCP_PORT`.
- Avoid committing generated assets, logs, or MCP output JSON.
