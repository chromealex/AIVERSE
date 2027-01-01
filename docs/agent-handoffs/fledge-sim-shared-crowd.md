# Shared combat and worker batches

Implementation 5ff9c6c8e6.

Compared with `tests/shared_match_test.cpp` at `e3e389c280`. Last migration reading 31.3% moved and 57.6% written. This stage uses the existing actor and grid simulation and the lane scratch retained by the parallel tick changes in `game/map_grid.fdg`. It changes no C++ or build target.

## Original failure

`GameCore.h::batchedPaths` still reads the old C++ path batch. The implementation of `GameCore::flushPaths` in the parent of `d5df4972c4` added the number of submitted jobs to that counter. After the move to Fledge the C++ field has no corresponding increment. The Fledge owner is `units.flush_paths`, which calls `map_grid.solve_paths` and advances `g.core.path_batch.solved`.

A temporary probe linked the original native shared match test on the build volume. It printed the failed threshold and continued to the other worker configurations. The source and test in the repository were untouched. Native reported zero batched paths in **all five** configurations. Its 240 checksums agreed across configurations. The old native assertion still fails and this is not a green run of the C++ test.

`tests/fledge/modules/shared_crowd_test.fdg` checks the real mixed match with 240 individual attack orders, the same rocks, character inputs, deaths and respawns, and a ten-step excursion before restoring at tick 120. It requires zero batched paths without workers, over 100 in each worker run, and observed search scratch for 2, 4 and 8 lanes, including 4 in the changing run. Workers alternate with serial execution every 30 ticks there. It compares all 240 ticks with serial, including the first after restore. A lane count measures solver partitions and does not establish simultaneous CPU occupancy.

| Native fixed measurement | Result |
| --- | ---: |
| Crowd checksum at tick 1 | 13650318714999313375 |
| Tick 120 | 15515234171089155887 |
| Tick 240 | 2417169867294656737 |
| Deaths and highest life | 13 and 4 |
| Grenade damage in Q16 | 14286848 |
| Fight at tick 100 | 18402367900777716907 |
| Fight at tick 400 | 5102648757050687570 |

## Other checks

The same probe exercised `flyingShotsBladesAndGrenades`, `characterTypes`, `bodiesBlock` and `fightReplays` with and without COW. The Fledge tests cover ordinary and programmed bullets, damage to a building, one hit per blade swing and reloading every frame, a grenade, custom health conversion, a blocked or destroyed building, moving a character out of a new footprint, and two-way separation. The fight test also compares reserialized bytes, each tick of two continuations, and the final checksum after restoring an eager or shared moment. The access check verifies the actor declaration for the exercised types. The Fledge host lacks the native dynamic per-write audit.

Early checks found a naming collision, a concurrent unfinished grid edit and a test helper that looked up a dead unit. The helper now returns zero for dead units as in native `hp`. The current test checks actual search lanes in addition to the original threshold. The standalone command feed and full triggerlab sequence are separate work.

`fledge test --filter "shared crowd" shared_crowd_test.fdg` passed 6/6 in fixed and 6/6 with `--feature float`. All native numerical references above matched in fixed mode. Manifest and whitespace checks passed.
