# Actor region archives

Implementation a6f94b748b.

Base `bca48afce1`. Before integration `python3 tools/fledge/progress.py` reports 31.3% moved and 55.4% written.

The new `engine/fledge/game/actor_region_archive.fdg` registers four schemas for region ownership and four more for residency. The identifiers, versions and migration readers follow `engine/actor/ActorModule.cpp` and `engine/mechanics/world/RegionLifecycleRuntime.h`. The current ledger, move queue, dirty queue, activation queue and cold store supply their existing codecs. Component order follows the native dense arrays. The optional layout in `actor_regions.fdg` keeps handles only. `actor_host.fdg` reports removals before handle reuse. `actor_run.fdg` uses the same registered parts in snapshots and file saves. The keeper keeps its own durable restart format.

`tests/fledge/modules/actor_region_archive_test.fdg` exercises both layouts, a pending move, dormant loot and a vehicle, waking, snapshot rewind, failed load rollback and recycled entity indices. The first handle-reuse fixture lacked a loot ID and hit the region ownership invariant. Assigning the ID through the host fixed that fixture. The final direct runs passed 181/181 in fixed mode and 181/181 in float mode.

A C++20 probe fed the fixed archives to the original `engine/sim/PersistentEcs.h` registry, using the native resources and components with an opaque payload for the separately implemented ledger. The registry wrote identical 520 and 1064 byte archives. The test pins the resulting sizes and FNV values. The native actor match record separately checks ledger bytes. The actor_match record passed 176/176, actor_keeper passed 184/184 and headless_actor passed 181/181. No whole native engine build ran.

Next verify the complete headless executable on the shared branch. Whole-build replacement of `ActorRunner.h` stays with the CLI integration.
