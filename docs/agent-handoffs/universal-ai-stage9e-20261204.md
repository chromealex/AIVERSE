# Universal AI — stage 9e local breakpoint foundation

Parent: acea8803ca97876705843b3fb4b0b576ceca64ad; branch feature/universal-ai-20261204.

## Delivered
- Optional one-shot breakpoint for selected actor, exact definition ID/hash and one authored node. Match BT entry, GOAP queued action candidate, HTN task visit or chosen method; match is independent of 512-event trace storage and works past truncation. No second evaluation or abort inside planner. Nonmatching evaluations discard trace and keep the request armed for the existing bounded planning window. Changed runtime identity/invalid node invalidates on evaluation.
- Simulation exposes an opt-in non-authoritative diagnostic pause request and configured diagnostic reader factory. Default advance behavior unchanged. Local GameClient explicitly opts in (not city/network/replay), stops accelerated advance immediately after the completed matching tick, consumes request into existing host pause and clears queued steps. Restore clears signal and invalidates capture. Authoritative systems and command validation finish; no gate or mid-tick interruption.
- Native Studio/MCP gameInspect traceAction break/continue/step with flat breakpoint fields, checked project/session/entity. Continue and one-tick Step act only on matching current paused hit via existing host controls. AI Graph allows arming selected supported node and displays hit/paused status. Breakpoint is one-shot, explicit rearm; Game controls handle later stepping. Actor-only hosted surfaces intentionally not enabled for pause.
- No changes to ECS schemas or saved state. Updated behavior skill and feature manifest.

## Verification
NOT RUN per feature-first instruction. Full native/TS/MCP compile, pause boundary and accelerated advance, snapshot/hash parity, network/replay refusal, truncation match, expiry and visual acceptance pending. No acceptance or merge claim.

## Next
Reversible graph creation via shared asset transaction journal; finish production event/interaction/navigation/capture bindings and examples; run full acceptance. Breakpoint expansion (persistent/multiple breakpoint sets and actor-host support) can follow the existing one-shot contract after verification.
