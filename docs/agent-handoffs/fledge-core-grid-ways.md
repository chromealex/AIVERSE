# Fledge, core: ways on grids

The searches on grids of cells come from the package `navigation` of Fledge. `engine/fledge/grid_ways.fdg` passes them grids, links and ways
as rows of numbers, `engine/fledge/GridWays.h` is the C++ side, `engine/nav/GridPathfinding.h` keeps `NavGrid` and short calls for it.

- Deleted from `engine/nav`: `BidirectionalSearch.h`, `GridJumpPoint.h`, `GridAnyAngle.h`, `IncrementalPath.h`, `MultiAgentPaths.h`, and the fields,
  A* and hierarchical search of `GridPathfinding.h`. Only tests, GPU twins and `CompositeRegions.h` used them.
- `GridAStarQuery`, a search that stops after a number of cells, is now in `PathScheduler.h`, its only user. It goes when the scheduler does.
- Gone without a replacement: counts of cells looked at, limits for JPS and Theta* (a leg of `CompositeRegions.h` ignores its budget there), the
  search from both ends (the package has none; the GPU kernel stays and must give the same cost).
- `GridSearch::Regions` is not the old hierarchy: ways are also a little dearer than the cheapest, but other ones. The package does not know links there, so
  with links it searches the cheapest way.
- Fledge reads arrays of C++ in place. `replan` changes its grid, so it takes a copy first; without it the grid of the caller changed.

Checks on Linux x64: old C++ against Fledge on 200 random grids with links: cheapest ways 1600, jump points 736, free turns 1600, fields 200,
straightened ways 117, changing grids 1400, agents in turn 125 and together 125: no other way and no other cost. `tests/fledge/grid_ways.cpp`
holds digests that the old code gives. CTest: `nav_search`, `nav_links`, `nav_groups`, `nav_scheduler`, `nav_composite` and 36 tests of Fledge pass after
the merge of the simulation, apps and shader stages.

NOT RUN: `nemi_nav_gpu_vulkan` with the changed fixtures (was building), Metal, GLES, MSVC, macOS, WebAssembly for this stage, the whole suite,
`fledge_mesh_reduce`, `fledge_mesh_unwrap`, `fledge_font`, `fledge_solids`, `fledge_bevel`, `fledge_mesh_edit`, `fledge_text_direction`, `fledge_locale_text`,
`fledge_shaders_gles` (not built here).

Next: spaces of three dimensions and spheres from the same package, then `engine/spatial`.
