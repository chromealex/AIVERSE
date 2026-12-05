# Universal AI — stage 7b handoff (2026-12-04)

Branch: `feature/universal-ai-20261204`; prior HEAD: `63894eab97f6116aafbfebee37e25fe3a360a329`. Authored settings `08b5efd32899e1766b603ce8e2167951d610e298`; explicit native setup `458e3f8e4d9ea1418d9767be67f059f00a64c1a5`; generic graph facade `9805737dc5aef2d28bd832843a01cbc4d06985a9`; schema `44d83d5cab260ddca559be17efad9aafd15a6f23`; TS settings and panel wiring through `304006d04ca5d577020390be2c1664b364aa03c9`; common graph MCP regression `71308350e803fef6006e61904b8ae3e4f144d517`; authored ECS fixture/CTest through `46d93ed13f7127ac31f86d118859efee365e7d24`; loader/schema regressions through `5e50ddc41049fe8b6e75b915cd150c82b59c64f2`; catalog/docs through `37a88488b9664c81c3b357c351bbd0f66f32444a`.

## Delivered

Behavior package 0.9.0. Optional sharedBudget and capture fields in existing schema-1 authored planning assets, no new configuration owner. Aggregate credits, planning work caps, influence and learned adapter minima, unique sorted label vocabulary and recording capacity validated. Existing documents without fields retain standalone planning/no capture. `installAiAuthoredRuntime` validates before registration and requires explicit owner authorization for capture; installs existing budget/planning/capture after host observation stages and before other decision channels. No automatic live recording, graph apply or production game host migration. Existing shared ECS fixture now reads authored example and checks unauthorized capture refusal.

Studio settings controls use shared UI and strict draft adapter, native pre/post validation and existing draft history. Common graph facade registers domain ai (sixth), catalog/list/get/node catalog/validate/diagnostics/dependencies/edit/save. Edits add/replace/delete definitions by stable ID; saves delegate to canonical owner with explicit project lifetime and original graph/null. Dependencies describe authored relationships, not execution or filesystem closure. Generic property/asset-dependency and live probe not advertised. Existing dedicated graph ops remain authoritative.

Saved graph history was investigated but NOT implemented: ProjectHistoryPersistence requires fixed manifest/rules baseline and stageHistoryStep expects exactly those dependencies. Asset history is another owner. Do not mix AI files into that journal; integrate with the correct asset owner later. No separate Undo store added, draft Undo/Redo and original-document CAS retained.

## Changed paths

- libraries/include/aiverselib/BehaviorData.h, BehaviorAuthoredEcs.h
- docs/schemas/ai-authoring.schema.json, examples/libraries/behavior/shared-planning.json, examples/libraries/behavior/README.md
- apps/editor/core/GraphOps.h
- apps/studio-web/src/graphs/aiRuntimeSettings.ts, apps/studio-web/src/panels/AiRuntimeSettings.tsx, apps/studio-web/src/panels/AiGraphPanel.tsx
- apps/studio-web/tests/aiRuntimeSettings.test.mjs, apps/studio-web/package.json
- tests/ecs_ai_shared_channels_test.cpp, tests/libraries/behavior_data_tests.cpp, tests/tools/behavior_schema_test.py, tests/vfx_graph_ops_test.cpp, tests/ai_graph_mcp_test.py, CMakeLists.txt
- libraries/catalog.json, skills/catalog.json, skills/ai/aiverse-behavior/SKILL.md, docs/genre-mechanics-roadmap.md, docs/ecs-mechanic-composition.md, docs/features/universal-ai.json
- docs/evidence/universal-ai-stage7b-settings-20261204.md

## Verification

PASS: strict isolated TypeScript and Node 4/4; two exact Git hashes. See [evidence](../evidence/universal-ai-stage7b-settings-20261204.md). NOT RUN: C++ loader/setup, expanded schema preflight, native all-channel fixture, generic graph facade/MCP, complete Studio build and WebView, catalog generator/check, Mac merged-tree gate. GitHub connector writes work; local full checkout failed DNS. PR #309 stays draft, no merge.

## Next step

Stage 7c: actual saved graph history through the shared asset owner, richer GOAP/HTN visual editing, live AI diagnostics via existing runtime inspector/graph telemetry, project-native gameplay owner wiring and demo scenes. Run all native/Studio/MCP and previous tests, validate performance and platform acceptance, full feature gate and Mac merged-tree quick test before squash. No production-completion claim.
