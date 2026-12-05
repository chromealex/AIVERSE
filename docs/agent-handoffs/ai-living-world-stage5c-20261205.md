# Universal AI Living World — Stage 5c: collective native route execution

Branch: feature/universal-ai-living-world-20261205
Parent: d89aab0f7e3af611bf441c5d457f120eb701aa41
Planning commit: fe1089cf120da32b62bfa5fb1b32b16becaea94f
Collective owner adapter: 973f5438c5eeef5dec481761d450f6cb20faf3c2
GameCore wiring: e58361b3957c39485c666b6ecd4536e76109d90a
Configuration and fixture: 4e8f92de5c8d15b697fb143b2aa0af7f2fba0291
Stacked dependency: Universal AI PR #309.

## Delivered
- Opt-in livingWorld configuration in existing waypoint module; three same-seat planner actors share one ECS group plan using existing blackboard membership and group budget. Each task identifies an authored lane. The assignment changes the actual destination; demo preferences favor reverse lane order. Same task owner RouteProgress and canonical GameCore movement, no second movement or task state.
- Distinct authored demo personality profiles and memory attraction feed motivation before the existing planner. First-milestone and expedition goals map to existing definitions; HTN/BT retain reactive authored behavior. Learned agent remains independent.
- Group first-arrival barrier gates the second order until every member physically arrives at the first waypoint. Command admission rechecks current assignment and exact destination. Observed arrival advances existing milestone progress.
- Optional canonical world LOD configuration, authoritative placed observer and cell distance. Missing observer fails hot; moving agents critical. Existing hard shared credits unchanged in mechanism; example reserves 3360 credits for five participants (672 per visit).
- Existing GameCore fixture source checks both legacy and collective configurations, reversed destinations, leader, goal differences, first-arrival barrier, cold tier, deterministic peers and binary restore.

## Changed paths
- examples/native/universal_ai/native/CollectiveRoute.h
- examples/native/universal_ai/native/WaypointModule.cpp
- examples/native/universal_ai/rules.json
- examples/native/universal_ai/ai/waypoints.json
- tests/ecs_ai_waypoints_gamecore_test.cpp
- examples/native/universal_ai/README.md
- skills/ai/aiverse-behavior/SKILL.md
- libraries/catalog.json
- docs/features/ai-living-world.json
- docs/genre-mechanics-roadmap.md
- docs/agent-handoffs/ai-living-world-stage5c-20261205.md

## Evidence and limits
Source uploaded through GitHub. The first batched write failed internally and was replaced by smaller commits. No native build, CTest, real movement observation, save/restore, COW, catalog generation, Studio WebView, visual capture, Mac or scale benchmark executed. All acceptance NOT RUN. Example traits and lane preferences are project-specific defaults, not automatic personality drift or general-purpose role authoring. Group membership is fixed for this lab; loss/expiry of its plan blocks new grouped orders, not already queued orders, and there is no regrouping. LOD only changes decision grant cadence, not physics or unloaded-world simulation. No main integration or release readiness claim.

## Next
Stage 5d: expose living-world configuration and current owner projections through Studio/MCP, with native validation and existing project asset ownership; add authoring and safe edit fixtures. Then real visual demo, integration QA and performance. Parent PR must be accepted and stacked dependency reconciled before main.
