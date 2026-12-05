# Universal AI — stage 9d graph-linked trace inspection

Parent: 8802158608c930a4b2a277e059e9c57824c5b5f8; branch feature/universal-ai-20261204.

## Delivered
- Extracted existing definition hash function unchanged into BehaviorIdentity.h; same domain tag, field order and return type preserve schedule identity. Native ai_graph_get / ai_graph_validate now return definitionHashes for validated authored definitions, exact decimal strings.
- AI Graph receives actual native live hierarchy selection via existing StudioPanelContext. Explicit capture/clear and status polling reuse studio.gameInspect with project, entity and epoch guards. No capture is armed by polling. Overlay displays only on a clean saved draft with matching native definition ID, planner kind and definition hash. Stale, dirty or mismatched samples are not painted.
- Shared GraphCanvas heat/highlight props show recorded BT nodes, GOAP action candidates and HTN tasks/methods. All-events overview and previous/next event inspection (detached history, not execution control) show event IDs, status, facts, costs, capture tick/revision and final proposal. Unknown or non-node events never fabricate edges/nodes. A truncated capture is labeled.
- Behavior skill updated; no catalog metadata changed.

## Verification
NOT RUN at owner request (features first). Full native compilation, TypeScript build, browser/native UX, checksum parity, MCP smoke and performance remain pending. No platform acceptance claimed.

## Next
Implement actual owner-barrier breakpoints and live single-tick controls, then coordinated reversible creation and remaining production integrations. This stage deliberately does not pause a running simulation from the planner or present recorded-event navigation as live stepping. PR #309 stays draft, no merge.
