# Universal AI — Stage 11a shared order delivery and accepted-command capture

Parent: 7b1ef46d4756a3be1807f6ad4dfee885ce222a70; branch feature/universal-ai-20261204.

## Delivered
- BehaviorGameOrders.h: explicit adapter for the existing GameCore order capability. Validates generation-safe live computer-seat actor, exclusive scripted AI, idle Orders/Mobile, current shared planning token and project action mapping/authorization. Move revalidates the live destination grid; Gather validates live visible nonempty/infinite ResourceStock and gather-capable actor. Calls the normal GameCore command owner including filters/scripts, then requires a newly queued exact matching order. Receipt records tick/revision/action/target/point, not path or arrival. No transform/path write, new solver or external input. Planar capability only; other host systems and surfaces must supply their own adapters.
- Waypoint Laboratory now uses the shared adapter instead of duplicating command logic. Opt-in capture requires explicit authorizeCapture and planning.capture labels 1/2. Off by default. Samples use pre-action route state, accepted action and monotonic tick/binding-ordinal IDs from this exclusive demo owner; receipt verification checks dispatch stamp and current order. No human logging, hidden-world sampling or online weight changes. Existing persistent capture resource handles bounded samples, replay and save/load. Runtime diagnostics show count/capacity/labels; export uses existing writeAiDataset outside simulation.
- Skill and library dependency catalog updated; docs/feature manifest record source status.

## Verification
NOT RUN. No full checkout/build available in this turn. Verify command filter refusal/rewrites, wrong actor/seat, stale token, occupied and hidden resource target, actual accepted order vs arrival, capture authorization/default-off, sample parity across COW/save/replay, and actual native demo. Shared Gather bridge is not yet exercised by a shipped production scene. No full production readiness or merge claim.

## Next
Wire owner-backed perception and actual interaction/reservation lifecycle (including cancellation, despawn and stale target revalidation), a real Gather/interaction example, accepted event consumption and production director/diplomacy bindings; then full native, Studio, MCP, catalog and performance acceptance.
