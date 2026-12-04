# Universal AI Living World — Stage 3: group intelligence

Branch: feature/universal-ai-living-world-20261205
Parent: 2d6f8f8b358ec5acabf8de7a80238b1285ac2baf
Planning commit: 4a2173cadee4800bbe3af30aaa45f939af563f32
Implementation commit: 3301da0a0e70b6894aba4e1723a2badbaab1d90d
Stacked dependency: Universal AI PR #309.

## Delivered
- BehaviorGroup.h: bounded coordinator election with incumbent hysteresis, stable packed Entity IDs (zero supported), owner-supplied leadership, role eligibility and suitability. Up to 32 members and 16 distinct required task IDs; augmenting-path matching can reassign earlier choices to complete the allocation. Edge inspections explicitly bounded; stable preference ordering, no partial proposal on invalid, infeasible or budget exhaustion. This is feasible matching, not a global maximum-utility optimizer.
- Shared group goal and assignments have compare-and-swap revision, publication tick, exclusive expiry and explicit cancellation. Only complete proposals publish.
- BehaviorGroupEcs.h: opt-in persistent ai.group.plan v1 on existing AiBlackboardComponent entity, reusing AiBlackboardRefComponent membership scope. Owner must authorize membership, goal, task identities, eligibility, suitability and budget. Reads return detached copy and refuse expired plan or dead/departed member references. No second membership graph, task claim or resource reservation store.
- Existing Tasks and ReservationBook remain authoritative; host must revalidate current claims and action permissions. A leader may also hold a role. No automatic task execution or implicit leadership control of other entities.
- Registered library_behavior_group policy regression for reassignment, hysteresis, ID zero, budget, infeasible matching, invalid masks, no-leader, stale revisions, expiration and invalid duplicate assignments.

## Changed paths
- libraries/include/aiverselib/BehaviorGroup.h
- libraries/include/aiverselib/BehaviorGroupEcs.h
- tests/libraries/behavior_group_tests.cpp
- tests/libraries/CMakeLists.txt
- libraries/catalog.json
- skills/ai/aiverse-behavior/SKILL.md
- docs/features/ai-living-world.json
- docs/genre-mechanics-roadmap.md
- docs/agent-handoffs/ai-living-world-stage3-20261205.md

## Evidence and limits
Committed source blobs inspected via GitHub. Native compilation, policy tests, archive roundtrip, COW/rollback, Mac, Studio/MCP, actual task/reservation owner integration and performance NOT RUN; owner requested feature work before full QA in prior workflow. Shared budget grants are not yet wired to this new policy; edge budget is per-call only and does not include bounded sorting or world lookup. A failed refresh leaves the previous plan unchanged until expiration or owner cancellation; owners must validate live task conditions before use. Group membership here is existing blackboard reference scope, not formal organization hierarchy. No production readiness or merge claim.

## Next
Stage 4: AI Simulation LOD using existing shared work budget and world simulation LOD owners, with deterministic cadence, priority and promotion rules independent of local presentation camera. Then unify actual gameplay bindings, authoring, Studio/MCP, examples, catalog verification and native/platform acceptance. Preserve PR #309 and reconcile stacked dependency before integration.
