# Universal AI Living World — Stage 4: shared-budget AI decision Simulation LOD

Branch: feature/universal-ai-living-world-20261205
Parent: 36ae8a3c6a69f352635fad6ecd882b3d9231facc
Planning commit: 935c8059e8b9110489e8ebe57838c2ae7b72af89
Implementation commit: 4ec487c40644f493cf1fa0b52e236d0feb5948cf
Stacked dependency: Universal AI PR #309.

## Delivered
- BehaviorSimulationLod.h consumes the existing canonical world::SimulationLodConfig and distance tier/period policy. HOT/WARM/COLD cadence defaults to 1/4/16 ticks when enabled; world settings remain configurable. No second distance policy, clock, observer index or local render-camera dependency.
- Optional persistent ai.decision.lod v1 stores owner sample, last actual reserved grant and pending promotion. The authoritative observation owner supplies current nearest observer distance in canonical cells, stable identity and critical state before budget admission.
- Initial/unsampled/stale/invalid samples fail hot. Faster tier promotion requests work immediately and stays pending until a grant. For opted-in entities, elapsed ticks since the last grant keep missed work due instead of losing it to a one-tick modulo phase. This intentionally reuses world tiers/periods rather than the world modulo phase.
- Existing BehaviorBudgetEcs shared scheduler filters by due status and records grants; the same stable round-robin cursor, caps, tick and command admission remain authoritative. Legacy participants without the component retain their previous cadence. Critical or promoted actors request more often but cannot bypass hard caps or preempt all others.
- Existing native inspectAiRuntime exposes decisionLod tier, period, sample and last grant. No separate inspector owner.
- Registered library_behavior_simulation_lod policy test; extended existing ecs_ai_shared_channels_test source with mixed hot/cold grant selection, critical promotion, checksum-neutral inspection, binary save/restore and COW replay.

## Changed paths
- libraries/include/aiverselib/BehaviorSimulationLod.h
- libraries/include/aiverselib/BehaviorSimulationLodEcs.h
- libraries/include/aiverselib/BehaviorBudgetEcs.h
- libraries/include/aiverselib/BehaviorDiagnostics.h
- tests/libraries/behavior_simulation_lod_tests.cpp
- tests/ecs_ai_shared_channels_test.cpp
- tests/libraries/CMakeLists.txt
- libraries/catalog.json
- skills/ai/aiverse-behavior/SKILL.md
- docs/features/ai-living-world.json
- docs/genre-mechanics-roadmap.md
- docs/agent-handoffs/ai-living-world-stage4-20261205.md

## Evidence and limits
Committed source blobs inspected via GitHub. Native compile, CTest, binary/rollback/COW fixture, Studio WebView, actual gameplay owner sampling, skill/catalog checks and Mac gate NOT RUN. No measured scale or CPU claims. The existing shared scheduler still scans participants each tick and sorts due IDs; LOD reduces decision grants, not all observation work or system cost. Owners must not throttle physics, damage, ownership, expiry, command validation or required lifecycle work. Grants represent reserved credits, not proof of decision completion. The existing seven-channel budget is unchanged; personality/group policy work is not yet incorporated into that shared budget. No actual offloaded/event-driven cold-world simulation is implemented.

## Next
Stage 5: connect personal memory, affect, motivation, group advisory plans and cadence to a real native authoritative event/command owner and the existing planner/budget. Add authored data validation and setup, Studio/MCP inspection and editing, reusable examples and real demo; then full QA, scale benchmark and merged-tree Mac acceptance. Do not merge this stacked branch before parent PR #309 acceptance and reconciliation.
