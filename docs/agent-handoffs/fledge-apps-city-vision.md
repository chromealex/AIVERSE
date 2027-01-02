# Shared sight on a headless match

Implementation 0da728483c.

Base 457746a3cc. Integrated progress.py reading 31.4% switched, 58.8% written.

The 12-player city profile found vision and movement dominant. The flat pass
now resolves a side's arrays once while retiring visible cells. It reuses
the ordered list for new entries, trims its tail before reveals and walks
the actual recipients of each observer in unit order. Disjoint worker ranges
still own disjoint side arrays. The planar coordinate calculation matches the
flat branch of map_grid.cell_xy. Sphere and flat passes both group players by
the existing team equality once per pass. The independent reference retains
the original pairwise team lookup. A player's explored cells remain private.

## Checks

- tests/fledge/modules/city_vision_test.fdg passed in both numeric modes.
  For 72 units and 12 sides in three teams it compares every visibility byte
  and the full ordered cell lists with the brute force implementation after
  each relocation. Ran with sharing enabled and disabled.
- The city load comparison against the native loop matched 48 report rows
  in each mode. On arm64 Release, 12 players, median of five averages in
  microseconds per fixed tick was 34 before vision changes, 25 after resolving
  side arrays outside the cell loop, 24 after list reuse and 23 after team
  grouping. Native was 23 in that final run. Float measured 23 on both.
  This run covers an allied city with 12 players and a 24 by 24 map.
- Next keep the full visibility oracle and template restore checks in the
  headless gate, including spherical worlds. No change to saved formats.
- Rebuilt both standalone Release programs with tools/fledge/build_battle.py.
  Fixed matched 32/32 openings at tick 20 and all three tick-zero restore
  paths for 30 templates. Float matched all 30 catalog entries through
  300 ticks, using the old road_race restore at 1s on the native side
  and tick zero in Fledge. Both diagnostic visibility tests passed per mode.
- Skirmish, seed 3, 0 workers, arm64, one warmup then 11 alternating runs
  against 257968fad3. Median simulation milliseconds native/Fledge were
  16/11 and 612/332 for 12 and 240 game seconds fixed, 16/11 and 622/334
  float. All sums matched. Direct compiler Release and CMake -O3 builds
  have different timings. Use the same build configuration for comparisons.
