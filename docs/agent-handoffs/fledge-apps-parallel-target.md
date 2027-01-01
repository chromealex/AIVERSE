# Parallel tick acceptance on the selected simulation
Apps, claude/project-thread-85kgdi.
Implementation 0e2602a61e.


Compared tests/game/parallel_tick.cpp with the full grid test and full
match test in parallel_tick_test.fdg. The standalone CTest sets
NEMI_PARALLEL_TICK=full and the installed template directory. It requires
both tests, 1600 grid jobs, eight scenes at the native dimensions, the
two original templates, eager and shared rollback, and worker changes.
Root AUTO CTest parallel_tick passed in 70.76 s. The same runner passed
both tests with float. The pinned checkout fetch uses the lock file.

The native target is unchanged when using native headless. Its stale
GameCore batchedPaths counter still fails, even though searches are
counted by the Fledge simulation. For the pipelined case see
fledge-world-parallel-full.md. Next check shared match acceptance.
