# PULSE integration, 2026-12-15

Owner agents, feature/aiv20261215_pulse, implementation 423a19853e1ee3fa87fca8704cef292c45e2fd38.
Substage sources and results are in pulse-recorder.md, pulse-client.md and pulse-analysis.md.
Integration changes CMakeLists.txt, apps/editor/core/{Workspace.cpp,PulseOps.h}, tools/pulse/{query,analyze}.py,
tools/mcp/audit_registry.py, tools/layers/engine_tiers.json, tests/pulse/{test_analysis,pipeline}.py,
tools/skills/catalog.py, skills/catalog.json, skills/verification/aiverse-pulse/SKILL.md, all nine README
translations including English, docs/pulse.md and docs/features/pulse.json. No save or network change.
The new contrast compares matching labels to in-budget peers sharing region, cell and yaw. It only reports
associations. Workspace passes bounded integers to a fixed isolated Python script. Operators explicitly
select their own local captures. No raw player payload, device identity or path is needed in reports.

Ran on Mac arm64 with the external build root, Python bytecode off. Focused Debug configuration with desktop
tests enabled, tools, client, Studio and template fetching off, targets aiverse_pulse_recorder_test and
aiverse_pulse_client_test. Ran bash ./run-tests.sh --no-build --build-dir "$BUILD_ROOT/focused" --filter '^pulse_'
on the integrated SHA. All four passed (pulse_recorder, pulse_client, pulse_analysis, pulse_pipeline).
Synthetic --emit through the CLI showed frame 3, river, rain and sim 37 vs 3 ms, unknown GPU.
The pipeline without an MCP executable skips the server case. The separate Release tree builds the server and client.
Pre-change registry smoke audit on an existing binary listed 699 operations in the baseline.
python3 tools/skills/catalog.py check, python3 tools/skills/audit.py --strict, python3 tests/skills/catalog_test.py,
python3 tools/layers/check_layers.py, python3 tools/readme/check.py, python3.12 tools/site/build.py check,
python3 tools/agents/check_feature.py docs/features/pulse.json and git diff --cached --check passed.
Next check the rebuilt aiversemcp with tools/list, mcp_registry and tools/call, run the game with Metal timings,
and update evidence. Platform matrix, merged-tree Mac quick gate and CI NOT RUN. No release or publication.
