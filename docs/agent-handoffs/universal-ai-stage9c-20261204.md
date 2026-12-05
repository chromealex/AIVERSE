# Universal AI — stage 9c ECS trace transport

Parent: 6a918066792cf0ac4ff770a452b50e1b48dff671; branch feature/universal-ai-20261204.

## Delivered
- AI planner installs generic Simulation diagnostic source ai.planning.trace during setup. Reader owns a single detached one-shot capture; weak reference in the real planner system. No World component/resource, checksum/schema change or extra planning evaluation. Explicit start selects one generation-bearing entity, waits for its next admitted fresh evaluation and expires after 120 planning system ticks if not evaluated. Captures at most 512 events and separately stores the full final decision, tick, observation revision, definition ID, per-definition hash and catalog hash. Restore invalidates the previous reader, opening a new reader invalidates the prior capture. A missing diagnostic source does not disable AI.
- Local native Studio extends gameInspect with traceAction start/status/stop; project and epoch guards, controllable local match only. Existing MCP studio_runtime_inspect schema exposes the same optional action. Ordinary inspection without traceAction does not start capture.
- Runtime panel has explicit capture/clear, status, result metadata and bounded event pagination. No browser-side simulation. Graph canvas highlight and breakpoints remain open; the trace captures planning, not action side effects.

## Verification
NOT RUN (owner requested features first). Native compilation, TS build, linked MCP smoke, read-only checksum parity, restore invalidation, entity reuse, expiry and event/status transport acceptance pending. No platform or performance pass claimed.

## Next
Wire graph canvas highlighting only when definition identity matches saved runtime graph; introduce owner-barrier breakpoints and explicit pause authority. Finish reversible AI creation via coordinated asset history, standalone history, production integration, examples and acceptance. PR #309 remains draft.
