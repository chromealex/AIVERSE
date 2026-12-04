# Universal AI — stage 4 handoff (2026-12-04)

Branch: `feature/universal-ai-20261204`; prior stage HEAD: `88436c2e508236db32a7fd45c587148277da1353`. Unified policies through `32a29c7eb7c6c2d3d792b2011c41b6f435189439`; ECS owner through `e5400df4e3fa30b8938a1f6a98801f48c2c73fb6`; isolated fixture `369c6e4433ca8594536058c2dc2e7d1a7a0acd00`; updated and mixed native fixtures through `92bd6025ad31854340ee5332c93e1dd5cdab09c0`; CTest registration through `22e3e9faf5b759f5e1a6a4c899c9702e3c5b7eee`; catalog/docs through `23a67d2ce347c1fda1ffdb215e9b1df7c58a7ffc`.

## Delivered

Behavior package 0.6.0. Common definition evaluator for GOAP, reactive HTN and BT, one planning ECS owner rather than another GOAP copy. Explicit action feedback, waiting flag and fresh observation tick. Existing work-budget policy supplies bounded recurring visits, stable packed-ID cursor and conservative per-visit credit reservation. The scheduler persists configuration identity, cursor and reserved credits; incompatible authored graphs/budgets fail the load validator. One dispatch attempt per actor's monotonic observation revision and actual Simulation tick; existing command owner atomically validates and commits permitted actions. Failed authorization consumes an attempt. Native schemas input/intent v2 replace unreleased draft v1; no migration is supplied.

## Changed paths

- libraries/include/aiverselib/BehaviorRuntime.h, BehaviorEcs.h
- tests/libraries/behavior_runtime_tests.cpp, tests/ecs_ai_planning_test.cpp, tests/ecs_ai_runtime_test.cpp
- CMakeLists.txt, tests/libraries/CMakeLists.txt
- libraries/catalog.json, skills/catalog.json, skills/ai/aiverse-behavior/SKILL.md
- docs/ecs-mechanic-composition.md, docs/genre-mechanics-roadmap.md, docs/features/universal-ai.json
- docs/evidence/universal-ai-stage4-policy-20261204.md

## Verification

PASS: actual isolated GCC 14.2, Clang 17 and GCC ASan/UBSan builds/runs of six exact matching source blobs. See [focused evidence](../evidence/universal-ai-stage4-policy-20261204.md). NOT RUN: native ECS fixtures, all CTest, catalog generator/check, real game/native consumer, Studio/MCP, performance and Mac merged-tree gate. Local full checkout remains unavailable. PR #309 stays draft, no main merge.

## Remaining block and next step

Stage 5: strict authored JSON definitions and graph validation, deterministic model/dataset import/export and native usage examples. Extend real gameplay bindings, command admission and scheduler across context/director/social/learned proposal channels; existing scheduler covers planning work credits only, not wall time or other AI systems. Add durable HTN task continuation if needed; current HTN recomputes from fresh facts. Bind navigation/perception, reservation lifecycle, encounter consumers and diplomacy; build Studio/MCP authoring, integrated game scenario, cross-platform tests and Mac merged-tree acceptance. Verify native tests and feature gate before squash. No production-completion claim.
