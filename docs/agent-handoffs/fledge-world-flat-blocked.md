# Exact closest approach to blocked flat goals

Implementation f32eaeffce. Branch codex/nemi-kit-check after 04d812f057, engine baseline b20237c3d3 and compiler 7e23e18aa9. Last shared progress 31.3% switched, 58.4% written. This is a speed improvement to existing code.

## Cause and proof

A temporary instrumented build counted settled cells at the end of the compact frontier scan. Skirmish seed 7, zero workers, 120 seconds with dump saw 457 unsuccessful ordinary searches (1,039,283 settled cells) and 271 unsuccessful searches with soft occupancy (615,369 cells). Repeated requests for structure cells exhausted the component. units.unit_path uses both kinds of query. No unit or avoidance logic changed.

engine/game/MapGrid.cpp solvePath invokes mapWay and only uses its found bit and chain of cells before pulling. The standalone game/map_grid.fdg now asks map_ways.fdg to stop only for a closed in-bounds flat goal with its pass mask. map_steps._go can enter only open cells. The start itself may be closed. The lower bound is the minimum of the initial estimate, all open-cell estimates within two cells of the goal and 30. Any cell outside that square has octile distance at least 30.

The first settled cell attaining the bound is final. No later cell can have a smaller estimate, ties never replace the best, and the same consistent octile heuristic with nonnegative destination penalties finalizes the predecessor chain. Search still returns failure and the same partial route. An inaccessible closest ring can still require the whole search. No change to ordering, pulling, job counters or serialized state. Only the synchronous job's private scratch and unused remaining budget can differ. The resumable, wide, sphere and general flat APIs keep all their labels.

## Checks

blocked_flat, direct_paths, path_reuse and headless_workers all passed in fixed and float, 10/10 per mode. The test originally tried vector equality (FDG0006), corrected to explicit per-cell equality. It compares with the old full queue on eight approach directions, diagonal-only neighbours, larger footprints, an isolated region, limited budgets, soft occupancy, clearance, opt-in redirection, off-grid targets and a blocked start. A 32 by 24 grid settles 2 cells instead of 759 with identical partial route.

Release arm64 Skirmish seed 7 with dump. Rotated the reference native runner, front13 runnermerged and the changed standalone after one warm-up per runner. Compared full stdout excluding elapsed and speed, plus checksum-log bytes on the warm-ups. Median process / simulation milliseconds follow.

| Duration, workers, runs each | Native | Previous | New | Checksum |
| --- | ---: | ---: | ---: | --- |
| 120 s, 0, 15 | 258.09 / 240 | 261.62 / 254 | 141.04 / 133 | e3ecb1b0cd5666b8 |
| 60 s, 0, 9 | 109.69 / 93 | 101.33 / 94 | 61.40 / 54 | 640ddf7bef24bc00 |
| 120 s, 2, 3 with restore at 70 s for 5 ticks | 275.18 / 256 | 282.76 / 274 | 153.10 / 144 | e3ecb1b0cd5666b8 |

The timing applies to this workload. Next regenerate the integrated native libraries and rerun combined benchmarks. No generated sources in this commit.
