# Universal AI — stage 8a handoff (2026-12-04)

Branch: `feature/universal-ai-20261204`; prior HEAD: `6e4b952d6907a646b81c44b53a915567164dc833`. Roadmap stage plan `fdc11d9c5344f7585b6bffb009428dfc9e046388`; project-local policy/native module through `9a6476f4b0d20f03e37d07512f540488fe889906`; game/rules/map through `1712839d5a1e7ebc2eaafeffb3ebdfbf550954bc`; native/policy tests through `b45f5777f735e7dcc5290ecc2f490f7f2db53096`; CMake tests through `a0b1b4f08a1453aabbdc2cc42be250b1284e9b11`; example README `4da1e438a55babaccc8b3f5f556e2f7212c9ce0d`; skill/docs through `13ae12e2f059c8947811c4524423f36643404b66`.

## Delivered

Opt-in project `examples/native/universal_ai`: three agents use authored GOAP, reactive HTN and BT definitions to reach two distinct points. All use one shared planning budget and existing GameCore orders/movement/pathfinding. Native setup binds explicit placed actor indices to generation-safe entities and validates definitions, seat ownership and destination cells. Project data suppresses competing builtin bot via scripted AI. The module refuses human-controlled, possessed, dead, off-map or otherwise ineligible units; reads actual position, idle orders and movement; updates persistent task progress on actual idle arrival. The command adapter uses shared dispatch/revision admission, calls existing GameCore command owner, and checks resulting Move order. It never writes transform/path or submits external input from inside simulation ticks. Accepted-order count is not arrival. Project-local task progress uses one ECS component; planner effects remain hypothetical. This planar sample does not limit the reusable AI library to a genre or host.

Example ships a rules-inline graph (one source), map with three lanes/blocked cells, native module registration and README. It is not automatically bound to Studio saved graph assets. No automatic training capture. The actual GameCore regression uses the same module and project data, independent peers, route completion, native binary save/load/COW rollback and human-seat refusal. Registered in CTest, NOT RUN.

## Changed paths

- examples/native/universal_ai/game.json
- examples/native/universal_ai/rules.json
- examples/native/universal_ai/maps/waypoints.json
- examples/native/universal_ai/native/CMakeLists.txt
- examples/native/universal_ai/native/WaypointPolicy.h
- examples/native/universal_ai/native/WaypointModule.h
- examples/native/universal_ai/native/WaypointModule.cpp
- examples/native/universal_ai/README.md
- tests/libraries/behavior_waypoint_policy_tests.cpp
- tests/ecs_ai_waypoints_gamecore_test.cpp
- CMakeLists.txt, tests/libraries/CMakeLists.txt
- skills/ai/aiverse-behavior/SKILL.md, docs/genre-mechanics-roadmap.md, docs/ecs-mechanic-composition.md, docs/features/universal-ai.json
- docs/evidence/universal-ai-stage8a-waypoints-20261204.md

## Verification

PASS: actual isolated GCC 14.2, Clang 17 and Clang ASan/UBSan test runs; two exact matching blobs. [Evidence](../evidence/universal-ai-stage8a-waypoints-20261204.md). NOT RUN: actual NativeModule/GameCore compile/runtime, project-native client/headless build, full CTest, Studio/MCP, actual movement/pathfinding, save/load/COW, screenshots, web build, performance and merged-tree Mac quick gate. Local checkout DNS failure confirmed. PR #309 stays draft, no merge.

## Remaining

Stage 8b: prioritize actual native compilation and address integration errors. Extend real production navigation/perception, interactions/reservation lifecycle, encounter/director and diplomacy command owners and verified capture. This demo only wires movement; no full 12-mechanic gameplay parity. Saved graph history and graph-linked live execution trace/breakpoints remain open. Real Studio and web demo captures, full native/Studio/MCP tests, actual performance/platform checks and full feature manifest readiness followed by merged-tree Mac quick gate are required before squash. No production-completion claim.
