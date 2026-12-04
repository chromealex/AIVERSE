# Universal AI — stage 2 handoff (2026-12-04)

Branch: `feature/universal-ai-20261204`; prior stage HEAD: `513cdf762d38e8f6cbb70e3d2183a44c0be6f885`. Context policies `9857e1c0d8add84b0a20987a865cd1fd898b2a38`, smart slot reservation adapter `e5ff73e74726a67f5e81081e93d728d7fb16c8d8`, blackboard ECS `bc8804c76d81cf17cc0546d6de1fcf0650589d6d`, environment ECS `ae426427061ef4a9b57cbcb84d0bd65be26886af`, focused fixture `265559a7cf77b78ea368fe9cc3a0405fd6db3f04`, native fixture `746b2af413a5d77e52545e169149650d3b580ffc`, CTest registration through `b458a1fe71df38146b35655df2a057ea59ff98e4`, catalog/skill/docs through `f9a1bc4de734e99444eebe2e7a81707d37e5eadf`.

## Delivered

Existing behavior package 0.4.0: bounded integer Blackboard with exclusive expiry and CAS revisions; EQS deterministic filtering/weighted ranking with stable IDs; signed Influence Map aggregation over owner-provided distance/cost links; Smart Objects slot selection and claim via existing ReservationBook. No new spatial/LOS/path solver, booking state or social knowledge owner. Persistent ECS board/ref, query/response and slot components; read-only providers, stale-result invalidation, generation-safe object and board references, command authorization hooks. Existing planning API unchanged. Native fixture covers cross-host save/restore, COW, expiry, stale refs and contention admission, but is not yet compiled.

## Changed paths

- libraries/include/aiverselib/BehaviorContext.h, BehaviorSmartObjects.h, BehaviorBlackboardEcs.h, BehaviorEnvironmentEcs.h
- tests/libraries/behavior_context_tests.cpp, tests/ecs_ai_context_test.cpp
- CMakeLists.txt, tests/libraries/CMakeLists.txt
- libraries/catalog.json, skills/catalog.json, skills/ai/aiverse-behavior/SKILL.md
- docs/ecs-mechanic-composition.md, docs/genre-mechanics-roadmap.md, docs/features/universal-ai.json
- docs/evidence/universal-ai-stage2-policy-20261204.md

## Verification

PASS: exact committed policy source bytes compiled and ran on Linux GCC 14.2, Clang 17 and GCC ASan/UBSan, four matching git blob hashes. See [focused evidence](../evidence/universal-ai-stage2-policy-20261204.md). NOT RUN: ECS adapter compile/runtime, all CTest, catalog generator/check, full native consumer, navigation/spatial integration, Studio/MCP, Mac merged-tree gate. GitHub connector can write the branch; local full checkout is unavailable. PR #309 stays draft, no merge.

## Remaining block and next step

Stage 3: director/adaptive difficulty, SOCIETY knowledge integration, diplomacy/negotiation, bounded deterministic learning/frozen policy import. Then complete BT/HTN runtime integration, canonical intent dispatch/revalidation, global recurring work budgets, real provider bindings and reservation lifecycle, JSON validation and Studio/MCP graph authoring. Full native/combined-mechanics tests, actual gameplay fixtures, catalog generation, performance, merged-tree Mac quick gate before squash. Policy tests do not establish production runtime readiness. Do not copy a reservation book or social memory into AI. No genre-specific code.
