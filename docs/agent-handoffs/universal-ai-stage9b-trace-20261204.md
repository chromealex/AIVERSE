# Universal AI — stage 9b (native trace foundation)

Branch: `feature/universal-ai-20261204`; parent `256642ef1661c343d907ec0cc5d988b73111a4cb`.

## Delivered

Optional caller-owned AiTraceBuffer over a mutable span, capped at 4096 records. No dynamic allocation by the buffer, no callbacks, no ECS writes. Full buffers report truncation and never stop or extend planner work. Existing callers omit the optional pointer. GOAP records expanded states, failed preconditions and queued actions; HTN records tasks, primitive and method choices/rejections and method return statuses; BT records node entry and exit, including budget exhaustion. evaluateAiDefinition emits definition ID/kind and final decision status/action/cost. Validation searches do not emit trace. IDs are authored action/method/task IDs or zero-based BT node indices; search state facts and costs are diagnostic, not command receipts. Caller resets the buffer for each evaluation and reads it after the evaluation barrier.

## Changed paths

- libraries/include/aiverselib/BehaviorPlanning.h
- libraries/include/aiverselib/BehaviorHtn.h
- libraries/include/aiverselib/BehaviorRuntime.h
- docs/features/universal-ai.json

## Verification

NOT RUN: owner requested features first. No compilation, parity, truncation or performance acceptance claimed. Follow-up must verify traced/untraced results, visit budgets, invalid input, zero/full capacity, BT readIntent call parity and HTN backtracking.

## Remaining

Wire capture to the real ECS planning evaluation for an explicitly selected actor, with tick/revision/definition identity and no persistent simulation state; expose through Studio/MCP; implement breakpoint semantics at the owner barrier, not within the pure planner. Reversible AI creation remains pending: existing coordinated asset journal explicitly rejects creation-only edits and assumes existing regular files. Extend the shared journal's presence transitions rather than bypassing it. Standalone history and production integration remain open. PR #309 stays draft, no merge.
