# fledge-actors — stage 32: regions in the match of people

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `engine/fledge/game/actor_regions.fdg`: `ActorRegionOwnership.cpp`, `ActorRegionAdmission.cpp`, `ActorRegionResidency.cpp`, the typed cars of regions in
  `ActorVehicles.cpp`, and what the match used of `RegionDirtyQueue.h`, `RegionMoveRequests.h`, `RegionLifecycleRuntime.h`, `RegionColdStore.h`. See
  docs/fledge/actors.md, "Regions in a match of people".
- Each place that moved somebody reports it (`person_moved`, `car_moved`, `mark`), as before: the number of reports is saved and is in the checksum.
- Not in it yet: worlds that load piece by piece (`async`), the next stage. So the three C++ files are not marked as ready.
- `save` and `load` write and read all parts in one piece; the wiring of the match gives them the names they had (`aiverse.world.region_*`) through
  `game/persistent_ecs.fdg`.

Checked on Linux, fixed point, against the C++ before, on maps of 1800 metres with far loot and cars: about 500 matches of fifteen kinds, 135000 ticks, with
bots and ways of moving too. After every tick the same: the match, the book, reports, orders, rest queue, sleeping things and ids. Several thousand orders by
random ids: the same ones taken. Each part with one byte changed: the same ones taken, the same state after it. `module_tests.py actor_match` has 28 matches,
five with regions; `fledge test game/actor_regions.fdg` passes with fixed and with floating point.

NOT RUN: kind 12 (bots in houses) on the wide map, making its rooms took the C++ more than a minute; numbers with a floating point against the C++ before; a
full configuration and build and the tests of the merged tree (main port thread); Studio, WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: worlds that load piece by piece.
