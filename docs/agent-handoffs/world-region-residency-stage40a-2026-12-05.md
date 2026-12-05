# W1.40a — ActorHost region residency (park, save, restore)

Branch `feature/w1-regions-dec05`, code commit `2020d9748`, base origin/main `f723e550b`.

## What changed
- `engine/world/RegionEcsBridge.h`: new `RegionDormantAnchor {Vec3 pos}`.
- `engine/world/RegionColdStore.h`: `RegionDormancyController::enableDormantAnchors()`; when on,
  `parkGroup` records the canonical position read just before removal as an anchor and `wakeGroup`
  removes it. `registerRegionColdState(sim,reader,dormantAnchors)` registers the anchor component
  only for hosts that opt in (Transform-based hosts keep their save schema).
- `engine/world/RegionLifecycleRuntime.h`: passes the anchor opt-in to the registration.
- `engine/actor/ActorRegionResidency.cpp` (new), `ActorModule.h/.cpp`: opt-in
  `rules.regionOwnership = {"residency": {"radius": 1..64, "maxTransitionsPerTick": 1..16}}`.
  The radius is raised to the largest interaction reach (weapons, blast/flash/smoke, interaction,
  melee) plus one region. Observers: live characters and projectiles. A selector system runs first
  in the tick: parked regions within the radius, or entered by a live entity, are woken immediately
  through `advanceAndWakeGroup` with the installed plan; regions beyond radius+1 whose members are
  all loot or arcade vehicles without driver/riders are queued for parking (budgeted) in the shared
  `RegionLifecycleRuntime`, whose guarded drain uses the same predicate. Refused leftovers are
  cancelled the next tick, so the queue head never blocks. Bomb mode is refused (round reset moves
  distant vehicles). Loot and vehicles are paused, not caught up (nothing changes them while no
  observer is near).
- `ActorVehicles.cpp`: the actor position reader returns the anchor for parked entities.
- `ActorRegionOwnership.cpp`: parked identities stay live in the ledger (not tombstoned) and in the
  derived identity index; the loot-only journal path does not retire parked entities.
- `tests/world/actor_region_residency_test.cpp`, CMake target `aiverse_actor_region_residency_test`.

## Evidence
- Syntax-only g++ 13 `-std=c++20 -Wall -Wextra` of every touched translation unit and the test: no
  diagnostics. `tools/layers/check_layers.py` OK, `tools/genre/check_registry.py` OK.
- Native build and tests: Mac job `70-w1-regions-stage1` (pinned to `2020d9748`) launched, result
  NOT YET AVAILABLE. No test is claimed as passed.

## Limits
- The portable authority WAL projection (`ActorPersistentSession`) does not cover the cold store
  yet: its coverage check refuses a world with residency, so it fails closed. Native saves
  (`Simulation::serialize`) carry the parked state.
- Typed `VehicleDrive` vehicles, projectiles and characters are never parked.

Next: W1.40b collision/AI streaming for wakes; then the seamless transition test with streamed collision.
