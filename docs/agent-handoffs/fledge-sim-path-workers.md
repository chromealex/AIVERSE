# Path workers in short and mixed match batches

Implementation 1b263667d3.

Base cd4d6ac043. Last migration reading 31.3% switched, 57.7% written.

## What executes

`tests/game/parallel_tick.cpp` and `tests/shared_match_test.cpp` use the submitted search count to check batching. `game/units.flush_paths` filters cancelled orders, hands the remaining jobs to `map_grid.solve_paths`, then increments `PathBatch.solved` by that number. This counter measures submitted work. It does not measure overlap. The counter, commands and checksums are unchanged.

`engine/game/MapGrid.cpp::solvePaths` allows even two or three deferred requests onto separate lanes, capped at three words per cell within 128 MiB. The Fledge owner previously forced those batches onto one lane. The new test failed on that branch with one lane instead of two. It now checks actual path points against independent serial solves over a wall, for one, two and three jobs and several pool sizes. Fledge still assigns jobs to lanes by stride. C++ assigns them from an atomic cursor. Both publish results in the original job order.

The pinned runtime `tn_par_for` splits a short explicit parallel loop among helpers when available. It can execute serially when only one thread is available. The opt-in `--feature path_workers` uses a batch-local Fledge atomic around each real `solve_path` invocation in the parallel branch. The largest observed entry count across the lane scratch gives peak overlapping searches. This is independent of requested width, answer count and number of CPUs. No barrier, sleep, thread ID API or artificial work is used. A serial branch clears the observation. The ordinary build allocates no counter. No observations enter match state, archives or checksum.

## Native boundary

The native bridge is different from the standalone match. `GameCore.h::batchedPaths` reads its private C++ pathBatch_. The existing `engine/game/fledge/MatchSession.cpp` calls Load and Refresh with match sections and invokes RunSystem with system ID, null payload and zero length. Neither MatchCrossing nor `game/crossing.fdg` transfers the worker pool size or returns the solved count. Consequently the temporary Fledge core created by `nemi_game_fdg.fdg` starts with width 1 and synchronous orders do not enter the batch there. A nonzero counter cannot be recovered on the C++ side with only a Fledge change.

If this temporary route must survive, its existing MatchCrossing friend could send the current worker lanes together with the starting solved total and read back the updated total when settling the loan. It must also cover refresh and worker replacement. That requires coordinated changes to the native exchange and translator, with no new exported function. This stage leaves the boundary untouched and does not claim that either old native CTest passed.

## Checks

Use the usual Fledge module staging for path_workers_test, parallel_tick_test and shared_crowd_test with shared_arena_fixture. Run with `FLEDGE_THREADS=1` and `--feature path_workers` for the serial control. On a host with available workers, set `FLEDGE_THREADS=4 NEMI_EXPECT_PATH_OVERLAP=1` to require concurrent execution. The ordinary suite does not require the operating system to schedule a second thread.

The compiled fixed diagnostic matrix passed 10/10 with four threads and 10/10 with one. Peak overlap on the grid was four versus one. The 240-tick mixed crowd with 1, 3, 7 and changing workers measured 2, 2, 3 and 3 concurrent searches on the four-thread runtime and one throughout the control run. This included the fixed native checksums, rollback and changing lane counts. The ordinary float matrix passed 9/9. After clearing stale observations on the serial branch, the four-thread float diagnostic matrix passed 10/10 with peaks 4 on the grid and 2, 3, 4 and 4 in the crowd. These runs used the default reduced parallel_tick scenes, without the installed full template matrix.

Final focused fixed interpreter runs passed 2/2 on four threads, 2/2 on one thread and 1/1 without the feature. They observed peaks of four and one respectively.
