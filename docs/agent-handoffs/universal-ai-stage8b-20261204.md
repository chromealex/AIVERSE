# Universal AI — stage 8b handoff (2026-12-04)

Branch: `feature/universal-ai-20261204`; prior HEAD: `f676abe86755ee73800eab49b62ab27606e91ca7`. Roadmap plan `7221b211bd0ef5b8d06764986f1614735d41a585`; canonical availability `1b1d1b80c8893af014b00c0ad3a26128ec2547bc`; smart ranking `e661fc635193e2a885ee9d6c8a5ac538e5146f94`; live perception `452dacda1889f9d903b11cdd0712514b1abf74f8`; ECS discovery `837b32e4bb060911e2b37a3866c089db57c16603`; isolated regression `cc1de5af26ac3921c4959611e080b31c0f4c59f8`; native fixture/CMake through `276fbfb608c3449cfe52f5e8019d2b0aab56698a`; catalog/docs through `9715f095b6972bebf3b2f22d5ecbb9741fcdd4b3`.

## Delivered

Behavior 0.11.0 and reservations 0.2.0. Extracted the existing new-ticket capacity predicate into `systems::canReserve` and reused it from reserve; duplicate/conflict semantics unchanged. `queryAvailableSmartObjects` filters full or unavailable slots with the same authority and bounds ticket inspections. `queryEcsSmartSlots` accepts explicit live generation-safe entity references; excludes stale objects and unauthorized actions, requires owner path/utility measurement and checks canonical key/tags. No parallel occupancy/interaction/nav solver and no reservation allocation during discovery. Commit still requires live authorization and capacity revalidation.

`sampleCurrentAiPerception` requires observation tick equality and owner authorization before measurement; older memory-based exploration retains separate existing semantics. Invalid/future or over-budget memory refuses before callbacks. Existing context native fixture now uses live sampling and tests free/reserved/released slots, denied measurement, stale generation and cleanup. Production GameCore observers and encounter/diplomacy consumers are NOT wired by this stage.

## Changed paths

- engine/systems/Reservations.h
- libraries/include/aiverselib/BehaviorSmartObjects.h, BehaviorPerception.h, BehaviorEnvironmentEcs.h
- tests/libraries/behavior_owner_query_tests.cpp, tests/libraries/CMakeLists.txt, tests/ecs_ai_context_test.cpp
- libraries/catalog.json
- skills/ai/aiverse-behavior/SKILL.md, skills/gameplay/aiverse-reservations/SKILL.md
- docs/ecs-mechanic-composition.md, docs/genre-mechanics-roadmap.md, docs/features/universal-ai.json
- docs/evidence/universal-ai-stage8b-owner-queries-20261204.md

## Verification

PASS: actual isolated GCC 14.2, Clang 17 and Clang ASan/UBSan builds/runs, six matching blobs, 252 capacity parity combinations. See [evidence](../evidence/universal-ai-stage8b-owner-queries-20261204.md). Previous stage-8a CI run 47399075012: layer dependency check success, all other jobs cancelled. This does not verify current HEAD. Local full checkout unavailable due to DNS. NOT RUN: ECS fixture/native integration, production gameplay bindings, CMake/CTest, Studio/MCP, catalog generator/check, performance and merged-tree Mac acceptance. PR #309 stays draft, no merge.

## Next step

Prioritize a real native build from a stable branch HEAD; do not treat cancelled CI or isolated tests as full acceptance. Bind production visibility/navigation and interaction owners, encounter/director and diplomacy command owners, and verified receipt capture. Saved asset history, graph-linked execution tracing, real playable demo/Studio/web captures, complete native tests, performance/platform acceptance and full feature gate are still required. Merge only after the mandatory merged-tree Mac quick gate. No production-completion claim.
