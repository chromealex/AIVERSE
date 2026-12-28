# Fledge, core: ways over the map grid

`map_steps.fdg` has the possible steps of a cell, the room around it and straight lines, `map_ways.fdg` the cheapest way in parts and
the long way over tiles, `map_flow.fdg` fields of costs for many bodies, `map_tables.fdg` the tables for the kernels of
`GpuCellSearch.h`. Flat maps and bodies in space use the same code. `engine/fledge/MapWays.h` is for C++.

- `engine/game/MapGrid*.cpp`, `MapHpa.cpp`, `FlowField.cpp` keep the rules of the grid (layers, slopes, soft cells), caches and requests.
  The rules become one byte of steps per cell; only changed cells are asked again.
- Deleted: `CellGridSearch.h`, `CellHpa.h`, `CellClusterHpa.h`, `CellFlowField.h`, `CellRouteGraph.h`, `GridStepMasks.h` in `engine/nav`,
  `engine/game/MapHpaSphere.cpp`, `tests/simd/nav_step_mask_tests.cpp`. The steps have no SIMD kernel of their own now.
- Still C++: `NavMesh.h` (keeps tiles and asks its source; the work is Fledge), `CompositePlanner.h`, `CompositeRegions.h`,
  `CircleNavigation.h`, `PathScheduler.h`, `PathRequestQueue.h`, `GridPathfinding.h`, `GridLinks.h`, graph searches of caverns.

Checks on Linux x64 (gcc 13), old C++ against Fledge: 540 random flat maps and 210 maps of bodies in space with changing cells, blocked
places, slopes, all layers, limits and requests over ticks: every way, field, tile and room is equal. Time for ways 34.4 s before and
43.9 s now, fields 17.0 s and 13.1 s. `tests/fledge/map_grid.cpp` has the digests of the old code.

In the engine build: `fledge_map_grid`, `fledge_secrets`, `nemi_mods_tests` and `nemi_nav_gpu_vulkan` (lavapipe) pass. Ways take 1.28 times
as long as before; the rule is now "as fast or faster", so this is still to do.
