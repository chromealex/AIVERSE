# Universal AI — stage 6 handoff (2026-12-04)

Branch: `feature/universal-ai-20261204`; prior stage HEAD: `e24e729836a420d1c14cd00039ef56464440d87d`. Admission policy through `c8a1907b17f5d46df1927391dc9389bcdac600a1`; unified runtime gate `6e30cac3dc513a9ddf5e8042baa9d061d8cdbf5f`; shared budget and planner wiring through `ccebd51c9909e2823b270a97287e7caa1a917fd5`; other channel adapters through `07c2d0e97eee6a14d2293e8e0530a6ecf9df4d2a`; common dispatch `ef6c307b7b928831db621dd398f6ca03f0dbe0d8`; capture `5d8013b58c026121d55b3ec8ac0682c4316299bd` and ECS hook `b2cd7a7ad526441b985c2ed7ecd46546fa382a65`; policy tests `786972554b1ebe34027f285adeae8789e38f064e` and `4ab744f529ab2ec9bf6661307de50325638b8d91`; all-channel native fixture `5d55514df229c8a2457fd93be61a570a9e779c00`; perception/lease integration through `3824d1b32938ae60cec9f5bd79d2ed8d66fb5ba2`; CTest wiring through `e6e27568808a0f34cd2bbc8fc5a355d8d8ee2aff`; catalog/docs through `0e47adc4d22e10090f6e58bd6a408fd3a81f5d45`.

## Delivered

Behavior package 0.8.0. Optional shared ECS budget uses existing recurring visits across planning, EQS, influence, director, learned, social and negotiation. Per actor reserves uniform worst-case sum of declared caps, generation-safe cursor, one use per channel, current tick/revision and persisted configuration. Planner uses shared grants instead of a second budget when installed; standalone compatibility retained. All action channels use one existing dispatch stamp and owner callback; EQS/influence are context only. Stale or absent output fails closed, missing influence cell not interpreted as safe. PerceptionMemory adapter uses bounded authorized observations and owner-measured candidate data. Scoped smart-slot cleanup releases only matching reservations via existing owner; handles stale actor/object generations and keeps unrelated bookings. Fixed positive semantic mapping for entity packed zero. These adapters do not replace production game owner wiring.

Opt-in accepted-command capture uses v1 persisted bounded resource, monotonic global event IDs and immutable label vocabulary; owner verifies receipt and pre-action observation. Exact duplicate is idempotent, conflicting/stale or full data refused. No automatic player logging, identifiers, network or live model updates. Existing dataset export/trainer reused. All-channel native fixture uses real SOCIETY with a fixture command owner, receipts, capture/export, snapshot/binary restore and COW. Updated context fixture uses existing perception memory and scoped cleanup. No new genre-specific mechanics or competing authoritative reservation/economy/diplomacy state.

## Changed paths

- libraries/include/aiverselib/BehaviorAdmission.h, BehaviorBudgetEcs.h, BehaviorDecisionEcs.h, BehaviorCapture.h, BehaviorCaptureEcs.h, BehaviorPerception.h
- libraries/include/aiverselib/BehaviorRuntime.h, BehaviorEcs.h, BehaviorEnvironmentEcs.h, BehaviorAdaptiveEcs.h, BehaviorSocialEcs.h
- tests/libraries/behavior_admission_tests.cpp, tests/libraries/behavior_capture_tests.cpp, tests/ecs_ai_shared_channels_test.cpp, tests/ecs_ai_context_test.cpp
- CMakeLists.txt, tests/libraries/CMakeLists.txt
- libraries/catalog.json, skills/catalog.json, skills/ai/aiverse-behavior/SKILL.md
- docs/ecs-mechanic-composition.md, docs/genre-mechanics-roadmap.md, docs/features/universal-ai.json
- docs/evidence/universal-ai-stage6-policy-20261204.md

## Verification

PASS: two isolated C++ policy suites, GCC 14.2/Clang 17/GCC ASan+UBSan (six binary runs); five exact source blob hashes match. See [evidence](../evidence/universal-ai-stage6-policy-20261204.md). NOT RUN: native ECS fixtures, actual shared scheduler, perception adapter/lease cleanup runtime, full CMake/CTest, catalog generator/check, real hosts, Studio/MCP, performance and Mac merged-tree gate. Local full checkout remains unavailable (DNS). PR #309 stays draft, no merge.

## Remaining block and next step

Stage 7: authored shared-budget/recording settings; Studio/MCP AI graph authoring, real observation/navigation/interaction/encounter/diplomacy command owner wiring and training capture hooks, gameplay demos. Scheduler caps cover declared policy work credits, not wall-clock, scans, validation or provider implementation; verify actual performance and optimize sparse channel visits. Existing owner must invoke lease cleanup and accepted-command recording. No automatic live host migration or training capture implied. Run all native and feature gates, then merged-tree Mac quick acceptance before squash. No production-completion claim.
