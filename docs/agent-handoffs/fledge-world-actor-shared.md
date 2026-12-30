# Headless actor runner on a shared grid

Implementation 3086a3f86c.

Work started at `eba06bd7a4`. The latest integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 56.0% written.

Compared `apps/headless/ActorRunner.h`, `engine/game/GameCore.h`
(worldSpaceMap, gridContent), `engine/game/GameCore.cpp` (setup),
`engine/game/HostSystems.cpp` and `tests/shared_match_test.cpp`.
Previously the Fledge actor CLI always created an independent arena.
Now `engine/fledge/game/headless_actor.fdg` checks the chosen map after
the CLI override. Spawn and collider arrays select a world-space host.
A size array plus object or array rule types add the grid. The initial
actor rules still determine the tick rate. The match setup callback
passes resolved rules, the prepared map, seat teams and shared state
to the actor before registering it with actor_run.shared. Both the
primary and restore runs use this setup and the project content reader.

`tests/fledge/modules/headless_actor_test.fdg` runs the CLI with an
in-memory project. It checks a shared map override, an income module,
a tick-one save with two grid units and two character units, three
verification steps and equal checksums after resuming to tick 20.
An unknown actor.unitType is rejected only with the grid active.
Missing colliders reject an invalid actor map. A misplaced closing
brace in the last test caused a compiler error during editing. Fixed
it and repeated both interpreter checks.

Pinned `fledge check` passed before the final missing-collider case.
Pinned `fledge test --interpret --filter "actor shared"` passed 2/2
fixed and 2/2 float including that case. No native build or run here.
Next cross-load saves between both headless executables and compare
the checksums on the triggerlab map from the C++ shared fixture.
