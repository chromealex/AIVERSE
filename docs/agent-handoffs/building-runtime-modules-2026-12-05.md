# building-runtime-modules — stage handoffs (2026-12-05)

Owner: Building functional modules (ECS area). Branch `feature/building-runtime-modules-dec05` from main `d5e5397d67`.
Manifest: docs/features/building-runtime-modules.json. Roadmap: docs/devlog/systems.json system "world",
id `building-runtime-modules` (in-progress).

## Stage 1 — `509b89e3e3` (native core)
- Commands: `BuildingWorldRuntime::makeModuleCommand` (Command param 0/1/6, optional speed args[3]);
  toggle resolved at consumption in `BuildingDualLeafGameSession`; per-motion speed (`activeStep`).
- Canonical ECS: `BuildingEcsLeafState` + direction/speed, "building.scenes" v2 (v1 migration);
  "building.lockstep" v2 (toggle/speed/active speed, v1 migration).
- Events: `BuildingModuleEventLog` World resource rewritten per tick (`BuildingModuleTypes.h`).
- Queries: `moduleStates`, `moduleState`, `committedPoses`, `generatedResult`, `sceneStyle`;
  diagnostic channel "building.modules".
- Operable windows: `BuildingFeature/BuildingGraphSocket.operable`, graph sash (DoorLeaf, glass) + static upper
  pane, vertical `leafBounds` and presentation; legacy single-slab owner refuses them; reconcile invalidation
  covers vertical travel.
- `BuildingModuleRuntime.h`: gameplay/AI facade + headless sandbox on the real owners.
- Test `tests/building_modules_test.cpp` (CTest `building_functional_modules`), recipe
  `engine/assets/building-recipes/functional-modules.json`.

## Stage 2 — `20d32210ae` (tools)
- MCP `building_module_simulate`, `building_module_list` (apps/editor/core/BuildingModuleOps.cpp), audit group,
  stdio test `tools/mcp/test_building_modules_stdio.py`.
- Studio runtime modules section + operable checkbox (see docs/handoff/studio-html5/building-runtime-modules-2026-12-05.md).
- Skill `skills/world/aiverse-building-modules` (catalog regenerated).
- Capture tool `tools/buildings/building_modules_capture.cpp` (`aiverse_building_modules_capture`).

## Docs — `9c337a4385`
docs/building-functional-recipes.md "Runtime functional modules", docs/agents/ecs.md note.

## Evidence so far (real)
- Container syntax-only compiles (clang++ -fsyntax-only, g++): tests/building_modules_test.cpp,
  examples/world/runtime-building/main.cpp, apps/editor/core/BuildingModuleOps.cpp,
  tools/buildings/building_modules_capture.cpp — no errors. Not a build or a test run.
- studio-web: tsc PASS, vite build PASS, test:graphs 137/0.
- check_layers OK, genre registry OK, skills catalog check OK, contract routing OK.
- Mac: job `83-building-modules-stage1` queued (tests, aiversemcp stdio, Metal capture). NOT RUN yet.

## Next
Read done/83 log; fix failures; commit evidence + manifest; captures; then ready-to-squash message.
