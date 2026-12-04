# Universal AI — stage 1 handoff (2026-12-04)

Branch: `feature/universal-ai-20261204`; base: `211700c46472e46d05490609c39d9052c7059e8d`. Code/test commits: GOAP+BT `791b2c889652a59234940b3f93a443b8569a8e40`, ECS adapter `1a2ea38b95a2e5273e1dab52793c2958d0a56eda`, HTN `34336c93da235a32a4939a0aed6f065c4ae810dc`, pure regression fixture `78e75ad9ac86995bfecb3b3fe3488472ce351b2a`, native fixture `5ae8da084b6aba47a82df424d76ddb79e67e220a`. Documentation integration through `d8035a09a9764ffb30195c3951924e9ecc99347f`.

## Delivered

Extended existing behavior owner, no new genre module. Pure C++20 policies: `BehaviorPlanning.h` (GOAP uniform-cost search, reactive BT), `BehaviorHtn.h` (ordered method decomposition and backtracking). Opt-in `BehaviorEcs.h` declares persistent inputs/intents with explicit tick and v1 schemas; no hidden action execution, secondary facts owner or RNG. Native test fixture uses two independent host types, registered role tags, persistent ECS save/load and COW replay. Standalone and root CTest registrations. Existing FSM/utility API unchanged.

## Changed paths

- libraries/include/aiverselib/BehaviorPlanning.h, BehaviorHtn.h, BehaviorEcs.h
- tests/libraries/behavior_planning_tests.cpp, tests/libraries/CMakeLists.txt
- tests/ecs_ai_planning_test.cpp, CMakeLists.txt
- libraries/catalog.json, skills/catalog.json, skills/ai/aiverse-behavior/SKILL.md
- docs/ecs-mechanic-composition.md, docs/genre-mechanics-roadmap.md, docs/features/universal-ai.json
- docs/evidence/universal-ai-stage1-policy-20261204.md

## Verification

PASS: exact committed policy source bytes compiled and ran on Linux GCC 14.2, Clang 17, GCC ASan/UBSan. See [focused evidence](../evidence/universal-ai-stage1-policy-20261204.md). NOT RUN: native ECS integration, entire build/CTest, full skill catalog generation/check, editor/MCP, merged-tree Mac quick gate. No main merge.

## Remaining block and risks

- Authoritative BT/HTN integration, blackboard, immutable definition content identity, command permission and stale intent handling, recurring work scheduler and global performance budget; no claim of native production readiness.
- Reuse existing tasks/reservations, perception/navigation, SOCIETY and diplomacy instead of duplicating them for Smart Objects, EQS, influence, social and negotiation policies. Implement director/adaptation and deterministic offline-learning import with replayable frozen weights.
- Add validated project data, graph authoring, Studio/MCP, examples, real host gameplay, save/restore/rollback and multi-worker/platform acceptance. Regenerate catalog and run the complete mandatory feature gate and Mac merged-tree quick test before squash to main.

The repository is accessible through the GitHub integration; local checkout/network DNS and Mac hardware are unavailable in this execution environment. Treat the branch as incomplete. No merge or release publication.
