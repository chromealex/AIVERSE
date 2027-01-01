# Actors inside a grid match

Implementation 46f17d42c2.

Base 7ef4b96485. Tracker 31.3% switched and 56.0% written.

Compared engine/game/GameCore.cpp setup and command dispatch,
engine/actor/ActorModule.cpp ownership, save pools and host archive,
and tests/shared_match_test.cpp bothRun, saveRollbackReplay and
checksumCoversBoth. Move and actor input both use type 1, so only
the grid's shape-aware dispatch may route commands in a shared match.
Keep grid outcome, actor gates, character health synchronization, the
host hash and archive, and load project native modules after setup.

The first version removed a second region serialization but failed the
residency check twice. Cold-store rows only carry stable IDs. Resolve
their handles against restored entities after actor loading, then clear
temporary readiness. The moment registry already owns the region bytes.

Final interpreter checks in each numeric mode passed 3/3 shared actor
tests and the existing plain ownership and residency case. Covered both
commands in a single tick, system order, movement, damage, hash sensitivity,
byte-identical save after load, continuation, damaged load refusal, replay,
shared snapshot and ordinary rollback. Also checked region archive
fixtures and pending moves on standalone maps. No native binary or full
shared_match CTest ran. Next compare the mixed CLI across native builds,
including driving, trigger events and typed cars.
