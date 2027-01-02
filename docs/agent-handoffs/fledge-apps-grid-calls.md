# Grid script calls and eager operands

Plan 9a8d7b2dc7 after c0c6639f7f. Implementations 4fdc5bc530 and 0c44b30291. Compare Release arm64 standalone headless to native 257968fad3 with Lua.

In engine/fledge/game, twin_grid.fdg reads each sparse key once and distinguishes missing entries from integer label zero. twin_map.fdg shares immutable digits only. twin_tick.fdg fills a fresh slice for short fixed argument lists, keeping expansion for trailing queries and multiple results. Scalar grid expressions return the one value directly. Eager comparisons, addition, subtraction and modulo use the existing operator after evaluating operands in order. Short circuit operations and profiler charges are unchanged.

The first check was borderline (float 2.783 to 2.791 us per step). After 4fdc5bc530 the strict benchmark failed on grid. An isolated 48 pairs reproduced 2.866 to 2.921 us fixed and 2.840 to 2.932 float. The second change addressed expression dispatch.

## Checks at 0c44b30291

- tests/fledge/modules/project_grid_test.fdg verifies sparse masks, nested calls, argument evaluation order and tail results. Original and standalone CLI matched mask checksums b9d49177376bcfe0 and 8f80a8511242f89c plus order 29a3fa72c99f2f94 and 4485ec5a3fde1978. Combined 24 modules passed 457/457 each in fixed and float with JIT and interpreter.
- 108/108 checksums across 36 projects matched. Selected Release CTests passed 32/32. Income 11,000 ticks with eight pairs took 17 to 8 ms. Reran project core dispatch in both modes, actor, voxel, overrides and float project hooks successfully.
- tests/tools/fledge_headless_raid.py --benchmark with only the repeat argument raised in memory from 8 to 48 passed both numeric modes. All 18 comparisons passed step and loop gates. Grid at 2,400 ticks seed 7 measured 2.823 to 2.536 us fixed (8 to 7 ms loop), 2.844 to 2.619 float (8 to 8 ms), p95 4 us throughout. Independent grid measurements also passed.

Next retain the native comparison for other project loaders. These timings apply to the measured scenarios on this CPU only.
