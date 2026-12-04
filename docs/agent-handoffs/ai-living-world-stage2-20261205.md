# Universal AI Living World — Stage 2: personality and motivation

Branch: feature/universal-ai-living-world-20261205
Parent: 36f9657e176a76117da78e080397477175679470
Planning commit: 11c24f83d44cabfb39dba480093ea8850b560038
Implementation commit: ecbdc1d502ea45b4bcb5b388289e87e9c128e395
Stacked dependency: Universal AI PR #309.

## Delivered
- Six integer personality traits: caution, sociability, ambition, curiosity, compassion, discipline; four bounded affect channels: fear, anger, joy, sadness.
- Owner-authorized signed affect impulses scaled by confidence, revision CAS and monotonic event watermark. Lazy recovery depends on simulation time, not query frequency.
- Memory-informed advisory ranking of at most 128 sorted unique owner-admitted goals. Signed trait/affect and memory weights, deterministic tie break and explicit episode-scan budget. No heap allocation in the ranking path; no parallel needs or planner owner.
- Persistent opt-in ai.personality v1, validated Archive IO, generation-safe access and read-only ranking with the actor's optional ai.episodic_memory. Owner maps the selected goal to its existing GOAP/HTN/BT definition and uses its existing command admission path. No direct dispatch or implicit state mutation from recall.
- Policy regression covers affect recovery, event replay, stale revision, memory-driven aversion, budget refusal, eligibility and tie breaking. Registered CTest library_behavior_personality.

## Changed paths
- libraries/include/aiverselib/BehaviorPersonality.h
- libraries/include/aiverselib/BehaviorPersonalityEcs.h
- tests/libraries/behavior_personality_tests.cpp
- tests/libraries/CMakeLists.txt
- libraries/catalog.json
- skills/ai/aiverse-behavior/SKILL.md
- docs/features/ai-living-world.json
- docs/genre-mechanics-roadmap.md
- docs/agent-handoffs/ai-living-world-stage2-20261205.md

## Evidence and limits
Committed source blobs inspected via GitHub. Native compilation, policy tests, archive roundtrip, COW/rollback, Mac, Studio/MCP, actual gameplay owner bindings and performance NOT RUN. Traits are authored and stable; automatic long-term personality drift is not implemented. The host must authorize receipts and supply goal utility including existing need state; no independent needs owner. The ECS recording and memory recording APIs are separate; an atomic multi-component event owner binding remains future work. Goal suggestions do not yet feed the live planner automatically. No release readiness or merge claim.

## Next
Stage 3: group intelligence with shared plans and roles over existing task/reservation owners, no duplicate booking or social graph. Then shared-budget simulation LOD, authored settings/Studio/MCP and real gameplay demonstration, native and platform verification. Preserve prior PR CI and reconcile the stacked branch only after the parent is accepted.
