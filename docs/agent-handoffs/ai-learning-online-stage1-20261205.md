# Universal AI — Learning 2.0, Stage 1

Branch: feature/universal-ai-living-world-20261205
Parent: f06fd304383e479a34b3515ae93bd766ac7b3344
Planning: 6b5a207c123e348a2a06460e25ea47580d87dbf7
Core/ECS: a1ec33013e8d3851ef6642e39c933e1cf4ee4f6b
Inference/receipt/Studio: 7d9be9d11c9c14ca4e5685641ec84ea40e433247
Native waypoint outcome binding: 7ffe9d792c7edd37cc9f1b8db785eaa172cb5366

## Delivered
- BehaviorLearning.h: integer contextual bandit with ternary quantization of existing eight features, bounded 1–128 context/action records, immutable linear seed prior, reward EMA, visit-dependent deterministic exploration and oldest-receipt eviction. Negative scores stay signed. One pending trial per actor. No platform RNG or genre semantics.
- BehaviorLearningEcs.h: opt-in persistent ai.learned.experience v1, generation-safe model reference, exact receipt/revision, delayed verified outcome and explicit timeout without fabricated reward. Duplicate and stale receipts refuse. Outcome verifier is trusted owner code.
- Existing Learned channel consumes 512 credits for opted-in actors (legacy 32 unchanged). Frozen model weights remain pinned; current eligibility and dispatch gate remain canonical. No pending-trial bypass or fallback to frozen inference when online state/budget is invalid.
- Existing native waypoint module supports onlineLearning opt-in; verified accepted learned movement receipt opens trial, later actual idle/position observation grants +1000 for arrival or -500 for terminated route away from destination. Timeout clears without reward. Default shipped rules unchanged; README explains configuration. Existing learned actor still follows restricted owner action vocabulary.
- Native Runtime and Studio show experience, visits, signed reward and pending state. No new command channel.

## Changed paths
- libraries/include/aiverselib/BehaviorLearning.h
- libraries/include/aiverselib/BehaviorLearningEcs.h
- libraries/include/aiverselib/BehaviorAdaptiveEcs.h
- libraries/include/aiverselib/BehaviorDecisionEcs.h
- libraries/include/aiverselib/BehaviorDiagnostics.h
- apps/studio-web/src/panels/AiLivingDiagnostics.tsx
- examples/native/universal_ai/native/WaypointModule.cpp
- examples/native/universal_ai/README.md
- libraries/catalog.json
- skills/ai/aiverse-behavior/SKILL.md
- docs/genre-mechanics-roadmap.md
- docs/features/ai-learning-online.json
- docs/agent-handoffs/ai-learning-online-stage1-20261205.md

## Evidence and limits
User explicitly requested feature work before tests. Source commits created through GitHub; no compilation, CTest, migration/rollback verification, actual Studio/native run, catalog generation, demo recording or performance benchmark. No PASS or merge. This is contextual bandit reinforcement adaptation, not multi-step Q-learning, neural training, automatic skill discovery or guaranteed convergence. Reward semantics, eligibility and outcome verification belong to existing game owners; sampling and lifecycle work are not included in Learned inference credits. Context bins intentionally alias feature states. No authored generic learner config or transfer between actors. The waypoint example is a finite route, not evidence of improvement from repeated episodes. Existing default project rules do not enable onlineLearning.

## Next
Next independent feature from the agreed list: AI Dialogue, reusing Narrative Graphs, SOCIETY, memory and personality. Complete remaining host/authoring integrations and acceptance in subsequent work. Preserve stacked dependency and reconcile parent PR before main.
