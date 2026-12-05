# LivePatch Stage 34 — logic edits as generated C++ modules, carry-over automation (implemented, Mac run pending)

Branch feature/livepatch-dec05, commit 5f520d9f0, on top of Stage 33 (c278bc8d7, handoff 70c668bf4).

## What changed
- tools/agent_bridge/native_module.py (new) writes `native/<id>/` (CMake plus `<Name>Module.cpp`) and adds the rules.json `nativeModules` entry. Comments and layout are kept, and an existing entry is not duplicated.
  - Parameters can be int, fixed, bool, type or resource, with a default and an optional minimum. They are validated and kept in NativeState as `cfg.<name>`.
  - The module implements liveConfig, so parameters can be changed live through the Stage 33 target `native:<id>`.
  - The agent writes the logic between the LOGIC markers; regeneration keeps those regions.
  - `--bundle` writes the project patch for livepatch_record_project_patch.
- tools/agent_bridge/carry_over.py (new):
  - Checks the bundle with the bridge rules and refuses a dirty tree.
  - Creates branch `livepatch/<patch>`, runs `git apply --check` and then applies the patch.
  - Verifies the sha256 and size of every manifest file, then commits.
  - Runs the build/test command: exit 0 marks the patch carried_over with a build id; otherwise it stays applied.
  - Optionally records the result in a local store. It never pushes.
- store.py now has get_project_patch, and server.py has the MCP tool livepatch_get_project_patch.
- engine/game/Native.{h,cpp}: the fold of `native:<id>` validates through the module (liveConfig on a copy of NativeState), so staging refuses an invalid config.
- Tests:
  - tests/agent_bridge/test_native_module.py: the golden file, regeneration, rules insertion, refusals, store → carry-over → carried_over in a temporary git repo, and the failed-build and refusal paths.
  - tests/livepatch/native_module.cpp plus the golden tests/livepatch/generated/PulseModule.cpp (CMake livepatch_native): GameCore on mushrooms, the generated tick logic, a live config reload with refusals, migration, loadedConfiguration and loadState rollback, replay and save load.
- Docs: docs/livepatch.md Stage 34, docs/agent-bridge.md, docs/native-modules.md, the hot-reload skill and the feature manifest (mcp_tools listed).

## Evidence (real)
- `python3 -m pytest tests/agent_bridge`: 24 passed.
- `g++ -fsyntax-only` is clean for PulseModule.cpp, native_module.cpp and Native.cpp.
- check_layers, the skills catalog and check_feature are OK.
- No C++ test has run yet. The queued Mac job was renamed to 47-livepatch-stage33-34.sh and now covers both stages. It fetches the branch tip, adds livepatch_native to the Stage 33 set, and builds the net server and the Debug bridge client.

## Limits
- The agent still writes the logic itself, and the developer reviews and merges the carry-over branch.
- The device build of that commit goes through aiversebuild or Mac jobs.
- If the lua-to-cpp branch lands first, its Native.h/.cpp changes may conflict textually with the liveConfig additions; both are additive.

## Next
Stage 35: desktop C++ hot reload through a shared library.
