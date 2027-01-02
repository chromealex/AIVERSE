# Simulation owner lookup and automatic frame timing

Implementation 834b60483e.

Continues 3995ae782e. Last measurement 31.3% switched, 57.7% written.

## Native comparison

- `engine/sim/SystemRegistration.h` checks the concrete type first and an explicitly offered service second. Fledge only allows a concrete type name in an interface match. The caller supplies that typed projection to `system_registration.get_if` or `require_as`. The latter fails on an incompatible registration. A service uses a bound adapter because Fledge has no base-class casts. The installer remains responsible for binding that adapter to its own state.
- `engine/game/GameCore.cpp` and `HostSystems.cpp` nest ActorHost underneath GameCore even when no grid exists. The first implementation exposed the standalone actor directly. The corrected lookup keeps `module_binding` and `nested_binding` separate for both modes. The actor and game are the live objects used by the running match. Registration stays outside the snapshot format.
- `engine/sim/SimulationStepTiming.h` and `Simulation.cpp` measure from step admission through the completed tick. Standalone programs can enable `--feature studio_timing` and wrap a frame in `match_run.with_frame_timing`. This includes simulations first acquired during that frame and restores the previous sink after nested calls and errors. Explicit per-run and caller scopes retain priority. The normal branch does no extra lookup or clock read.

## Scope

Mutable globals are forbidden in Fledge libraries and parallel tasks. The optional automatic scope is main-thread only. Use explicit TimingScope for worker and library instances. Studio integration and an actual editor permission adapter remain outside this headless change. Both native headers stay out of Ready.

## Checks

The initial generic type pattern failed FDG0005, so the projection names its concrete variant. Before the final non-grid ownership adjustment, the 12-module registration matrix passed 44/44 in fixed and float and 45/45 in both with studio_timing. A pinned standalone headless build compared with the native executable through `tests/tools/fledge_headless_actor_content.py` matched loose, stored and split packages with verification and save transfer at tick 20, checksum 16446338482562249221.

After correcting the non-grid actor lookup the focused suite passed 2/2 without automatic frame capture and 3/3 with it, both fixed and float. Rebuilt headless and repeated the same native CLI comparison with the same checksum in all three packaging modes.
