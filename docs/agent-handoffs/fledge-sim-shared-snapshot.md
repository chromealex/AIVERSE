# Additional owners of shared match snapshots

Implementation f818ad5972.

Branch `codex/nemi-dec29-port`, starting revision `a980145c95`.
Tracker 31.3% switched and 56.0% written.

Compared `Simulation::saveState` and `Simulation::loadState` in
`engine/sim/Simulation.cpp`. The World copy includes all the simulation's
owners before restoring command queues and live data. A standalone
MatchModule in Fledge replaces grid dispatch, hashing and results.
An actor sharing the grid only needs extra state for rollback.

`match_run.add_snapshot(r,keep,restore)` registers a pair during setup,
before any moments. Each pair writes and reads its own section in
registration order after existing owners. State already in the grid or
moment_parts stays there. The shared first-write capture and failed
load recovery use the same path. Disk archives and hashing remain the
responsibility of the registered game systems.

`tests/fledge/modules/shared_snapshot_test.fdg` passed 2/2 fixed and
2/2 float in the interpreter. A concurrent outside.fdg edit initially
blocked float checking. Both modes passed again on the integrated
working tree. Tests compare grid checksums and save bytes, two owners
with variable-length fields, a single capture for shared readers, reuse,
failed load rollback and restore notification order. No native build.
Next exercise the actual shared actor through actor_run.shared.
