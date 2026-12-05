# LivePatch Stage 31 — object edits: design and open decision (no code yet)

Branch feature/livepatch-dec05 after merging main 65bda0849 (squash of Stages 28–30).

## Findings from the repository
- Running-world component access is read-only today: the editor Inspector (apps/editor/core/WorldInspect.cpp, NativeModule::inspectComponents) serializes components; there is no generic runtime component writer. apps/editor/core/SceneEntityOps.h componentPatch edits the MapDoc (authoring document), not a running World.
- The only authoritative mutation path is Command (engine/sim/Command.h) → GameModule::applyCommand at a tick step. System commands use player 0 (precedent: kSetSeatController 0x7fff, handled in GameCore::applyCommand). Executed commands are recorded per tick for replay; SimSnapshot/saveState/loadState give exact rollback of Simulation-owned state.
- LivePatch Stage 2 verifies every paused refresh by comparing the serialized authoritative state before and after; the invariant is "presentation patches do not change simulation state". An object edit changes simulation state by definition.

## Decision needed (integrator/owner)
Preview of an object edit while paused must change authoritative state without stepping. Options:
- A (recommended): at the paused barrier, saveState(S0); apply a typed system command (new reserved type, player 0) through GameModule::applyCommand immediately and append it to the executed log at the current tick, flagged as a LivePatch edit. Stage 2's check becomes "state after refresh equals the expected post-edit state" (hash captured right after the command). Rollback = loadState(S0) (exact, also drops the logged command). Accept keeps it; the replay contains the command, so replay/save stay valid. Network/hosted sessions refuse (local authority only).
- B: queue the command for tick T and preview by stepping exactly one tick. Simpler for replay, but the preview advances gameplay time, which conflicts with the "paused, same tick" contract of all other LivePatch kinds.

## Planned scope once decided
1. Kind Object (C++ enum + bridge PATCH_KINDS), target entity:INDEX:GENERATION.
2. Ops in v1: transform (position/facing/scale where the module's Transform supports it), delete entity, spawn type/prefab at point; then per-component field patches through module-provided writers (extend NativeModule with an optional applyComponentPatch mirroring inspectComponents, and built-in GameCore components through one table of field writers). Unknown fields refused.
3. CPU fixture: edit → hash differs; rollback → hash equals S0; replay of the recorded command stream reproduces the post-edit hash; refusal of stale entity generation, non-zero player, hosted session.
4. Carry-over: map entity JSON diff recorded with livepatch_record_project_patch.

Nothing implemented in this stage; no tests run.
