# Universal AI — Stage 10b shared standalone history and editor reconciliation

Parent: abc6647c0530b6883950c359a5145bd882bbd077; branch feature/universal-ai-20261204.

## Delivered
- Standalone aiversemcp installs the native CPU Asset History publisher and recovery hook when AIVERSE_MCP_ASSET_HISTORY is enabled (default ON on desktop with SQLite available, or MSVC system SQLite). The same StudioAssetCatalog/StudioAssetTransfers code owns checkpoint, writer lock, coordinator and presence transitions; no separate history file or GUI/graphics dependency. A minimal build without support refuses changed AI writes in a project with existing asset checkpoint/pending history, rather than invalidating it. Untracked writes remain possible for projects with no existing asset history.
- ai_graph_history_status / ai_graph_history_step expose exact current AI boundaries in the shared timeline to native Studio and standalone MCP. Status returns project lifetime and version; step requires confirmation, direction and exact version/lifetime. Other asset boundaries are never skipped. Standalone reloads the durable checkpoint under the common writer lock on each operation; the version is the exact checkpoint digest (or absent), not a process-local generated history ID. Open recovers pending native transactions before loading project. Native uses its owned cursor and refuses stepping during a hosted agent or Scene stroke. Other simultaneous Studio sessions may require reopen after external history changes, not silent merging of timelines.
- AI Graph receives native assetHistoryVersion, refreshes saved graph list and clean selection after Undo/Redo, remembers an undone creation name so Redo can reopen it, and preserves dirty drafts on conflict with an explicit discard/reload path. Changed saved originals cannot be overwritten by a stale draft; native CAS still owns write validation. Manual Refresh uses the same reconciliation path.
- Registry audit expectations and behavior skill updated.

## Verification
NOT RUN (feature-first instruction). Build of SQLite-enabled and minimal MCP packages, native/TS compile, exact same-checkpoint cross-process behavior, headless create/update/undo/redo and reopen, fallback fence, unrelated boundary refusal, dirty draft and stale scope handling, recovery fault injection and linked acceptance remain pending. No platform or merge claim.

## Remaining
Production gameplay bindings: event/perception, interactions, reservation/nav owner delivery, accepted-command capture, playable examples and publishing. Then full native/Studio/MCP/performance and merged-tree Mac acceptance.
