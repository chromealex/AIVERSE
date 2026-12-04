# Universal AI Living World — Stage 1: personal episodic memory

Branch: feature/universal-ai-living-world-20261205
Stacked dependency: Universal AI PR #309, d38437dfb7dc57ee7b92789189c37e4a42244329.
Planning commit: 67e561d023f11756653d8a7680cbf550e11ae108
Implementation commit: a88b2464d3e3acea09dfb2d4828ac2093e070301

## Delivered
- BehaviorMemory.h: bounded 1–64 personal historical episodes, immutable historical subject/source IDs, experienced/witnessed/reported provenance, integer confidence decay and importance-weighted retention. Deterministic newest-ID ties, subject/topic recall, revision CAS and monotonically consumed event IDs (even rejected-by-retention events cannot be replayed).
- BehaviorMemoryEcs.h: opt-in persistent ai.episodic_memory v1, validated bounded Archive IO, generation-safe component access, canonical simulation tick, authorized event intake and read-only recall. No duplicate Perception/SOCIETY knowledge or automatic sharing, no direct action dispatch.
- Registered library_behavior_memory regression, skill/catalog and living-world manifest. Roadmap establishes Personality, Group Intelligence and Simulation LOD as next stages.

## Changed paths
- libraries/include/aiverselib/BehaviorMemory.h
- libraries/include/aiverselib/BehaviorMemoryEcs.h
- tests/libraries/behavior_memory_tests.cpp
- tests/libraries/CMakeLists.txt
- skills/ai/aiverse-behavior/SKILL.md
- libraries/catalog.json
- docs/genre-mechanics-roadmap.md
- docs/agent-handoffs/ai-living-world-stage1-20261205.md
- docs/features/ai-living-world.json

## Evidence
Source was retrieved from the committed GitHub objects and API signatures inspected. No native compiler, CTest, Archive roundtrip, COW/rollback, integration or performance run performed in this stage. All acceptance NOT RUN. The original Universal AI PR is still undergoing CI; this stacked branch does not advance that PR's head.

## Limits / next
Owner must provide authorized monotonic IDs per observer, historical IDs must never be treated as live handles, and budget/LOD integration is still pending. Recall is bounded but has per-query vector allocation and scan; benchmark before large-scale claims. Native fixture and real observation/receipt host binding are next, then Personality and existing shared planner integration, group coordination, simulation LOD, Studio/MCP, examples and full acceptance. After PR #309 is accepted, reconcile this stacked branch with main without bringing its individual stage commits into main. No merge before mandatory merged-tree Mac gate.
