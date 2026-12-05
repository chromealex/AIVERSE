# W1.40b/c — streamed collision for wakes, AI across boundaries, seamless transition test

Branch `feature/w1-regions-dec05`. Code commit `e1e577dc0` (merged with origin/main as `6603c9d31`).
Previous stage: `world-region-residency-stage40a-2026-12-05.md` (`2020d9748`).

## What changed
- `engine/world/CollisionStream.{h,cpp}`: `prepareRegions(required,prefetch)`. Required cells are
  pinned first; prefetch cells are added when the union fits the resident budget. Returns true when
  every required cell is resident (prefetch is never waited for). Empty prefetch = old behaviour.
- `engine/actor/ActorStreaming.cpp`: with residency and `world.async`, `readyToStep` adds the
  collision of parked regions within the radius (they wake this tick) to the required set, and
  prefetches the radius+2 wake ring and one second of travel of every character and vehicle.
- `engine/actor/ActorRegionResidency.cpp`: guarded wake admission requires resident collision;
  a far mixed region (live entity entered, no observer) waits until its collision is resident;
  the reach includes bot loot goals (25 m), so bot perception never sees a parked region.
- `tests/world/actor_region_residency_test.cpp`: player 2 is a bot whose loot goal lies across a
  region boundary; `testSeamlessDrive(false|true)` drives a car ~1500 m through ~47 regions with and
  without streamed collision (136 flat 64 m terrain chunks), compares the gameplay projection (all
  characters, every loot item and vehicle — parked ones decoded from the cold store — and match
  state) with an all-resident reference on every tick, rolls back 50 ticks at tick 650, restarts the
  server from a native save at tick 900, and requires zero refused ticks after the initial load.

## Evidence
- Syntax-only g++ 13 of every touched translation unit and the test: no diagnostics.
- Mac job `71-w1-regions-stage2` (pinned `6603c9d31`) launched after job 70; results NOT YET AVAILABLE.

## Limits
- "No refused tick" in the streamed case depends on asynchronous I/O keeping up; the test paces the
  loop at 2 ms per tick with in-memory chunks.
- AI: bots are observers (always resident); there is no offscreen AI simulation for parked regions.
