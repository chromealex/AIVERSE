# Match module dispatch and frame clocks

Implementation 3995ae782e.

Base `cf72018fa3`. Last reading 31.3% switched, 57.6% written. Compared `engine/sim/SystemRegistration.h`, `SimulationStepTiming.h`, `Simulation.cpp`, `GameCore.h` and `ActorModule.cpp` with the existing [shared registration](fledge-sim-registration-access.md) and [step timing](fledge-sim-step-timing.md) owners.

## Behavior

- `game/match_run.register_module` binds one module, its optional archive and its callbacks before setup completes. A second owner is refused. Shared command handlers run first. The standalone actor now registers its own command callback through this path. Its predicate still requires the actor input shape. The keeper-only join retains its existing shared handler.
- The module can override the speed for advance, receive environment damage with its source and supply water depth. Defaults are 1, no damage and zero depth. `game/nature_setup` uses that dispatch for PHYSIS. The grid still delegates to combat and modes. The damage path preserves pending shared snapshots.
- Module snapshot preparation runs for explicit eager and shared captures. A later write materializes the pending snapshot without preparing it again. As in deserializeArchive, taking a recovery copy for loading skips the hook. Loading uses the module's archived hash callback with the archive layout when present and falls back to the ordinary hash otherwise.
- `step_with_input` admits once and times preparation with the completed step. A caller can assign a TimingScope to runs acquired inside a frame. Its current sink follows nested calls and is restored on failure. Existing explicit per-run timing still works. Ordinary unmeasured steps allocate no timing object and read no clock.

## Verification

The first custom module test omitted player roster setup. Both native and Fledge restore require the roster even with zero players. The fixture now initializes it with set_seats. The final fixed and float runs each passed 42/42 cases across module_callbacks, step_timing, system_registration, registration_access, headless_sums, shared_snapshot, match_audit, headless_actor, actor_wire_views, shared_actor and actor_wire_classic. This included fixed native reference records for both standing and race matches and the PHYSIS callbacks against a grid scout and rollback.

Built a standalone Fledge headless on the build volume with the pinned compiler. Ran `tests/tools/fledge_headless_actor_content.py` against it and the native fixed CLI. Loose assets, stored RPAK and split RPAK/RPKC all matched **16446338482562249221** at tick 20, including verification and both save transfer directions.

## Remaining scope

Neither header enters Ready. Studio still needs a binding for the editor service lookup by concrete type. The current headless hosts bind the concrete installer directly. Fledge's library rules prohibit a mutable global timing sink and match_run is transitively imported by nemi_game_fdg. The caller must pass its scope to new matches. Native thread-local capture of unrelated, unbound simulations and integration with the Studio frame remain open.
