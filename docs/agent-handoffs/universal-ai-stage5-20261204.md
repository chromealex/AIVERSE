# Universal AI — stage 5 handoff (2026-12-04)

Branch: `feature/universal-ai-20261204`; prior stage HEAD: `b52ec8d6e665e3e720402fe899798efeb46d3153`. Strict readers/exporters through `93d8863896934e009b78508124b5360bef7f8781`; CLI and sample files through `65972b8ec4265ca62aeb53380b555f36b2a250f9`; schema `491750107bd5f393188eba3feff045126272dbe9`; native data regression `8ab0557c56247ba92c46e49252c903c5d45607d3`; CTest/fixture wiring through `75005899e6510e4de943ec74c863ff27f76c1c74`; example README/schema test through `4df85f77a5e9f9d40b71cdbbdc575dcd98d53a62`; catalog/docs through `56db2e6b5e71fd1460ec96261f600cdfc5b1da07`.

## Delivered

Behavior package 0.7.0. Shared `BehaviorData.h` reads strict versioned GOAP, HTN and BT definitions and schedule; exports canonical graph JSON. Exact decimal string masks and sample IDs preserve uint64 and JavaScript precision. Unknown/duplicate fields, invalid integer literals, conflicting masks, invalid graph links and budgets fail with path diagnostics. Model and labelled dataset import/export reuse existing frozen policy and imitation trainer. Director and EQS tuning readers reuse existing policy validators. The engine Json lexical parser is unchanged. HTN recursion is allowed within existing bounded runtime. Offline `aiverse_ai_tool` validates/canonicalizes files and trains a model to stdout with an 8 MiB per-file input bound. No live model updates or new runtime schema. Five sample documents, machine-readable schema fragments, native setup example. Native mixed-planner test now reads the authored graph fixture. CMake targets registered in root and standalone library test tree.

## Changed paths

- libraries/include/aiverselib/BehaviorData.h, tools/ai/behavior_main.cpp
- docs/schemas/ai-authoring.schema.json, examples/libraries/behavior/{planning,model,dataset,director,environment}.json, examples/libraries/behavior/README.md
- tests/libraries/behavior_data_tests.cpp, tests/libraries/behavior_cli.cmake, tests/tools/behavior_schema_test.py, tests/ecs_ai_runtime_test.cpp
- CMakeLists.txt, tests/libraries/CMakeLists.txt
- libraries/catalog.json, skills/catalog.json, skills/ai/aiverse-behavior/SKILL.md
- docs/ecs-mechanic-composition.md, docs/genre-mechanics-roadmap.md, docs/features/universal-ai.json
- docs/evidence/universal-ai-stage5-schema-20261204.md

## Verification

PASS: optional Python structural schema regression, five valid fixtures and sixteen malformed cases; seven exact Git blob hashes. See [evidence](../evidence/universal-ai-stage5-schema-20261204.md). NOT RUN: C++ compile, loader/CLI tests, model training invocation, native mixed runtime, full catalog generation/check, all CTest, real game hosts, Studio/MCP, performance and Mac merged-tree gate. Local full checkout unavailable. PR #309 stays draft, no merge.

## Remaining block and next step

Stage 6: unify command admission and recurring budgets across EQS/influence, smart slots, social, negotiation, director and learned action channels; bind actual existing observation/navigation/interaction/encounter/diplomacy owners and reservation cleanup. Add Studio graph editing and MCP tools with the authored schema and existing graph framework; native gameplay scenarios and full deterministic replay/rollback/performance/platform acceptance. Add training-data capture from authorized existing command owner (dataset import currently expects labelled records); no claim of automatic replay extraction or complete learning pipeline. Run all native and feature gates on merged-tree Mac before squash. No production-completion claim.
