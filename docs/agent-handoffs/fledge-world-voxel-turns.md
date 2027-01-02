# Voxel sandbox scheduled turns and growth

Implementation 4f9d92f3f8.

Started at e2ae917662. Uses the content reader from 9d930c06ac and the companion game/voxel_world.fdg resident chunk implementation. The compiler is pinned in engine/fledge/generated/VERSION.

- engine/fledge/game/voxel_turns.fdg replaces the scheduler and callbacks of engine/toolkit/voxelticks/VoxelTicks.h for the Fledge host. The shared best_first heap orders turns by due tick, sequence and coordinates. A map selects the earliest pending update of each block. Superseded entries are skipped before testing the budget and periodically compacted.
- voxel_ticks.fdg still owns falling, fluid reactions and growth. step visits nonempty resident chunks in coordinate order after the scheduled work. step_active restricts growth to a set of world keys. The caller supplies the two PCG words. Report.changed carries old ids for relighting.
- save and load use record 121 from VoxelTicksPersistence.h, voxel_saves.turns_good and duplicate-position checks. The host supplies the archive key. Queue hashes and saves exclude obsolete entries.

## Checks

A temporary C++20 probe used the original stepVoxelTicks, voxelTicksHash and storeVoxelTicks on four chunks inserted in order 1, 0, -1, 2. Sand and water are due together with a one-update budget. Two chunks grow soil, one contains the scheduled blocks and one is empty. The initial Random words are 123 and 17.

tests/fledge/modules/voxel_turns_test.fdg reproduces all five native reports, ordered edits, RNG states and queue hashes. Tick 2 saved exactly 16 words. Restoring that row before tick 3 led to the native tick 5 hash 2157634824207715420. Further checks cover non-increasing time, active chunks, missing blocks, repeated rescheduling, duplicate and truncated records and the signed archive limit.

Direct Fledge runs passed 34/34 in each numeric mode including dependencies. python3 tools/fledge/module_tests.py voxel_turns passed. python3 tools/fledge/progress.py reported 31.3% migrated and 55.4% written before integration.

Next connect notify after external edits and step before relighting in the Fledge host, then verify the combined archive and checksum. The C++ toolkit is still used by native callers.
