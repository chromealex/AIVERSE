# Universal AI Living World — Stage 5d: Studio and MCP profile authoring

Branch: feature/universal-ai-living-world-20261205
Parent: 0513c2d28d1b921adc522bd70e61b706915b2736
Planning: 178dda4cb644bedfd3d9d1beacdd3c17630a944a
Native profile schema: 20a25ef898feb516cc3cbc7d477b309a0276f244
Native actor binding: c45bd84e5c652dc1840c5e85b588b34218dc2997
Studio source: 6b8a7b2d17e1fb72473967c154f465fe233a9e5b
Stacked dependency: Universal AI PR #309.

## Delivered
- Optional livingProfiles in existing AI graph document; up to 256 unique positive IDs, six bounded traits, recovery rate and bounded memory configuration. Strict native validation rejects duplicate IDs, malformed types, unknown fields and runtime state. Canonical export sorts by ID. Existing documents without profiles remain valid.
- Explicit actor profile ID binding in existing native waypoint module. Initializes the existing memory and personality ECS components at setup; missing profile rejected. Example graph and embedded rules include matching profiles.
- Studio AI Graph visual profile fields, add/remove and native-validated draft application, existing local Undo/Redo and guarded Save / Asset History path. Changes are not live mutations.
- Studio Runtime read-only formatted personality, emotion, memory, planner goal, current group plan, decision LOD and global credit projection from existing studio.gameInspect, with raw native fields still accessible.
- Existing MCP ai_graph_catalog/validate/get/set/list and history path accept profile docs. No new asset owner or live state mutation. Existing stdio fixture extended for validation, invalid profile refusal without writes, guarded save and reopen. Native/schema/setup fixture sources extended.

## Changed paths
- docs/genre-mechanics-roadmap.md
- docs/features/ai-living-world.json
- libraries/include/aiverselib/BehaviorData.h
- docs/schemas/ai-authoring.schema.json
- apps/editor/core/AiGraphOps.h
- examples/native/universal_ai/native/WaypointModule.cpp
- examples/native/universal_ai/native/CollectiveRoute.h
- examples/native/universal_ai/rules.json
- examples/native/universal_ai/ai/waypoints.json
- apps/studio-web/src/panels/AiGraphPanel.tsx
- apps/studio-web/src/panels/AiLivingProfiles.tsx
- apps/studio-web/src/panels/AiLivingDiagnostics.tsx
- apps/studio-web/src/panels/generated/RuntimePanel.tsx
- tests/libraries/behavior_data_tests.cpp
- tests/ecs_ai_waypoints_gamecore_test.cpp
- tests/ai_graph_mcp_test.py
- tests/tools/behavior_schema_test.py
- examples/native/universal_ai/README.md
- skills/ai/aiverse-behavior/SKILL.md
- libraries/catalog.json
- docs/agent-handoffs/ai-living-world-stage5d-20261205.md

## Limits and verification
All source changes committed through GitHub. No native build, CTest, TypeScript build, WebView, stdio MCP, schema/catalog checks or visual capture executed in this stage. No runtime or performance PASS. Existing MCP operations handle setup-profile authoring; a dedicated live MCP inspector is not implemented. Existing runtime inspector is read-only. External graph asset save does not automatically replace the demo's embedded planning config: use existing project rules owner to copy the validated config and restart. No live NPC mutation, generic goal/role authoring or automatic regrouping. The stage is an authoring/inspection slice, not complete release acceptance.

## Next
Stage 5e: complete safe project binding workflow and real Living World visual demonstration; add live MCP diagnostic access through the existing authenticated runtime path if available, then full build, tests, Mac/Metal acceptance and performance benchmark. Reconcile stacked dependency after PR #309 acceptance before main.
