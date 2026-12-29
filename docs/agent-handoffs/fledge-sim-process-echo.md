# World Processes acoustics

Implementation 9f8b4ddeed.

Branch `codex/nemi-dec29-port`, starting revision `4ec90e33c0`.
Progress at handoff is 31.3% switched and 55.7% written.

## Scope

`engine/fledge/game/process_echo.fdg` adapts `engine/world/EchoEcs.h` and
the ECHO paths of `WorldProcessesMapHydration.h` and
`WorldProcessesLinkedAuthoring.h`. Call `install(r,items)` once after
`process_map.prepare` checks fields, budgets, placement and typed links.
Without any ECHO components the registry and system list stay unchanged.
Rooms are bound before references, including forward references.
An empty disabled reference becomes the null Entity. Every receiver
gets a separate runtime hearing on its own entity.

The five v1 schemas are `echo.zone`, `echo.portal`, `echo.emitter`,
`echo.receiver` and `echo.hearing`. The latter stores the generation-safe
winning emitter, signed intensity, tick, audible bit and valid bit.
The `echo.propagation` system marks only the hearing column writable,
then calls the existing `echo.propagate` exactly as the native bridge in
`engine/world/fledge/Processes.cpp` does. A refused propagation clears
hearings for the sampled tick. There is no new acoustic graph or audio
playback. The standalone installer owns its pools exclusively.

## Checks

`tests/fledge/modules/process_echo_test.fdg` follows
`tests/ecs_echo_acoustics_test.cpp`. Source intensity 100 through losses
25 and 20 gives 55 after four steps. Tests cover two matches, disk
restore, a shared snapshot, door closure, replay and reuse of a destroyed
room index with a new generation. Equal sources select the smaller handle,
threshold 56 suppresses 55, zero stays silent, and 257 emitters clear the
sample on tick 123. A forward reference from the map produces 75 through
one door. The tests also check opt-in registration, native byte widths,
rejection of a second install and rejection of hearing intensity -2.

The initial direct check passed. The first float run while the dispatcher
was being wired exposed a conflicting config name and iteration over
a map in process_module. After the dispatcher fix, final direct
`fledge test --filter ECHO` runs passed 4/4 in deterministic mode and 4/4
with `--feature float`, skipping 253 unrelated tests per run. Temporary
test links were removed. The C++ equivalence here is against source
contracts and known fixture outputs. No native build, CTest, sanitizers
or Studio checks were run. Next verify native and standalone project
archives together in the World Processes integration gate.
