# Universal AI — stage 3 handoff (2026-12-04)

Branch: `feature/universal-ai-20261204`; prior stage HEAD: `93e51f4909932c366430e80807cb19ee445b8088`. Adaptive/learning policies `7bb77390faf49d17450a45ab5a319881da0b890e`; social/negotiation policies `5cccdadbe1b3bfefbfaa87823040b03b50bafd6f`; isolated regression `b51e112f2bbe67170a5a6013696d1b7ecaf5e0bf`; adaptive ECS `2f6efe9495087e64aaf328ef07e5874b0bbaae2b`; social ECS `14e6c253097115e04f243377fd8e2691a02cf0b8`; native fixture `e833843d83314994966a03f48b9108555f3b3284`; CTest registration through `f6e61ce3354b626549cc79a92b7658834d68e1c7`; catalog/docs through `4377bf0e12df48d948b5e7e545b093e450c761dc`.

## Delivered

Existing behavior package 0.5.0: director/adaptive difficulty bounded integer feedback with independent cue cooldown; offline deterministic 8-feature linear multiclass imitation training and frozen inference; social action gates against the actor's current knowledge and observed trust; multi-party proposal ranking requiring every participant's reservation utility and deterministic fairness/tie rules. All twelve policy areas have a first implementation. No alternate SOCIETY, diplomacy, inventory, spawn, damage or economy authority.

Persistent ECS director state/config and fresh input/intent; shared frozen model entity and generation-safe inference; social and negotiation query/intent adapters. SOCIETY Person is read directly after its existing update. Negotiation uses authorized owner quotes, never commits an agreement. Native fixture uses actual SOCIETY one-hop propagation and existing diplomacy utility for resource-only bilateral offers; no proof of atomic multi-party settlement. Models are not general neural or RL systems and the gameplay-to-training dataset importer/exporter is not yet implemented. No live model updates.

## Changed paths

- libraries/include/aiverselib/BehaviorAdaptive.h, BehaviorSocial.h, BehaviorAdaptiveEcs.h, BehaviorSocialEcs.h
- tests/libraries/behavior_adaptive_tests.cpp, tests/ecs_ai_adaptive_test.cpp
- CMakeLists.txt, tests/libraries/CMakeLists.txt
- libraries/catalog.json, skills/catalog.json, skills/ai/aiverse-behavior/SKILL.md
- docs/ecs-mechanic-composition.md, docs/genre-mechanics-roadmap.md, docs/features/universal-ai.json
- docs/evidence/universal-ai-stage3-policy-20261204.md

## Verification

PASS: actual isolated GCC 14.2, Clang 17 and GCC ASan/UBSan builds/runs of all three matching source blobs. See [focused evidence](../evidence/universal-ai-stage3-policy-20261204.md). NOT RUN: native ECS fixture and all CTest; full catalog generator/check; real game/native consumer, Studio/MCP, performance, Mac merged-tree quick gate. Local full checkout failed DNS; branch is accessible through GitHub integration only. PR #309 stays draft, no main merge.

## Remaining block and next step

Stage 4: unify BT/HTN/GOAP ECS planning, canonical command lifecycle (generation/revision/tick checks, idempotency, permissions), deterministic global work scheduling and fairness. Bind actual navigation/perception, reservation lifecycle, director event consumers, diplomacy providers and authored game configuration. Add strict JSON schema and graph authoring, Studio/MCP, examples, offline dataset/model IO, integrated scenario and full acceptance. Validate all native tests, network/rollback, cross-platform and Mac merged-tree quick gate before squash. Twelve first policy implementations do not equal complete production mechanics.
