# Universal AI — Stage 11d owner events and training export

Parent: ef6618b18acdcb5e847b2ac1d9d06c3c9564cdbe; branch feature/universal-ai-20261204.

## Delivered
- BehaviorOwnerEvents.h provides bounded, explicit owner-stage consumption from Simulation.events(), a serializable one-tick cursor, detached semantic records and canonical tick/ordinal identity. Whole source budget checked before projection; repeat/invalid/over-budget distinguished. Projector read-only and owner-authorized; no second event bus. Cursor and consumer state share rollback. Gather Lab registers persistent deposit cursor and consumes actual authorized kEvGathered at its authored depot, not planner effects.
- exportAiTrainingCapture reuses existing dataset/model serializers and emits exact decimal sample IDs, bounded labels/features, zero-weight seed vocabulary, count and capacity. Disabled/empty capture explicit; no model training or file publication in simulation. Native Studio gameAiDataset and linked studio_runtime_ai_dataset require exact project/epoch/nextTick, unedited paused local non-replay GameClient. Runtime panel reads explicitly, displays detached snapshot and copyable JSON, no periodic bulk export or filesystem path.
- ai_policy_train (MCP/shared Workspace) accepts explicit model/dataset with bounded epochs/rate and request size, reuses deterministic imitation training, returns detached model and before/after training-set match counts. No automatic publication or gameplay model updates. Metrics are not held-out accuracy or successful actions. Registry and skill updated.

## Verification
NOT RUN, features first. Native compile, current event stage, rollback/dedup/overflow, dataset bounds and empty/refusal, exact tick/epoch/remote/replay/edit fence, model/dataset roundtrip, offline reproducibility, UI clipboard and full MCP acceptance remain pending. No production-completion or merge claim.

## Next
Stage 11e: connect Adaptive Director accepted encounter requests and bilateral treaty proposals to actual project content/turn owners, with receipts and playable examples. Then resolve accumulated build debt, complete catalog generation/check, full native/Studio/MCP/Metal/performance and merged-tree Mac acceptance.
