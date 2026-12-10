# Universal AI — stage 9a handoff (2026-12-04)

Branch: `feature/universal-ai-20261204`; prior HEAD `0325d5963653663c27f3e189f2c8d298f8bec9b2`. Plan `49cbc8c87e8a34ed604170b66afc21895e92694e`; workspace/publisher and history owner integration through `5556d0b891fe356777be5f06791e3f4875236cd9`; no-op/UI reload through `03f4837342b12e6fc31957b6f2ca0d91b41d7137`; docs through `51fa4b05765ccb6bdd35fddddd0a4aa14f0c153d`.

## Delivered

Existing-file AI graph replacement now passes through an optional native Workspace publisher, inside the existing graph asset writer lock and original-document guard. Native Studio prepares an exact ProjectFileEdit and staged next Asset History cursor and calls the existing coordinated journal. Neither graph validation nor browser code creates a separate history owner. Byte-identical saves are no-ops; result reports changed/historyRecorded. Only existing ai/<safe-name>.json files are admitted; both before and after documents are validated. Checkpoints include exact digests for retained AI graph paths so external changes are refused. Legacy checkpoints without AI entries retain their original format. Single-step and disjoint document batch history recognize AI edits; mixed metadata relocation planner excludes them. Coordinated publication uses the shared project asset writer lock. Studio-linked MCP invokes the same Workspace operation; direct AI read/write policy updated. Generic batch classification remains conservative. Studio shows saved-history status and an explicit Reload saved action after History → Assets navigation.

Creation remains a guarded non-reversible save (existing file transaction only); standalone headless MCP has no Studio history publisher. External edits can fence a retained checkpoint. No history is claimed for first creation or standalone MCP, no live graph apply, no execution trace/breakpoints.

## Changed paths

- apps/editor/core/Workspace.h, apps/editor/core/AiGraphOps.h
- apps/studio-native/StudioAssetTransfers.h, apps/studio-native/StudioAssetTransfers.cpp, apps/studio-native/StudioSession.cpp, apps/studio-native/StudioAgentHistoryPolicy.h
- apps/studio-web/src/panels/AiGraphPanel.tsx
- skills/ai/aiverse-behavior/SKILL.md, docs/genre-mechanics-roadmap.md, docs/ecs-mechanic-composition.md, docs/features/universal-ai.json
- docs/handoff/studio-html5/universal-ai-stage9a-20261204.md

## Verification

NOT RUN by explicit owner request: continue features first, tests afterward. No new test evidence or acceptance pass. Previous stage HEAD CI 47404534456 was queued at the start; no claim about current HEAD CI. Native compilation, save/reopen/undo/redo, stale/invalid/symlink refusal, checkpoint recovery, mixed asset/AI histories, linked MCP and Studio WebView all require regression coverage and execution. Preserve earlier evidence only for its original tested sources. PR #309 stays draft, no merge.

## Next step

Finish remaining features: reversible AI asset creation via the existing history owner (no new undo store), graph-linked execution tracing/breakpoints and remaining visual editing, production event/interaction/navigation and capture integrations, playable examples and publishing. After feature implementation, run full native/Studio/MCP and performance/platform acceptance and mandatory merged-tree Mac quick gate before squash. No production-completion claim.
