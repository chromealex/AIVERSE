# Handoff: search for boxes of whole numbers, in Fledge

2026-12-29, branch `claude/project-thread-5t7520`, landed in `claude/project-thread-85kgdi`.

## Done

- `engine/fledge/box_search.fdg`: an index that is a list, a grid, levels of grids or a tree, or chooses one; boxes that move; `mend` builds the worst parts of a tree again.
  The trees, the grid that changes and the curves were in the package `spatial` already.
- `Bvh.h`, `Spatial.h`, `AdaptiveSpatial.h`, `HierarchicalSpatial.h`, `SortedCellGrid.h`, `SpaceFillingCurve.h`, `BudgetedPointBvh.h` are gone.
- `engine/spatial/BoxIndex.h` is the bridge for C++ that has not moved: `NereidQueryIndex.h`, `TerraWeaveFallenNavigation.h`, `EvolveSpatialIndex.h`, `AnatomySpatialIndex.h`.
  It goes with them.

## Checked

- 19 tests in `box_search.fdg` against plain search. The old tree and the new one gave the same points, segments and numbers of visited nodes for 20, 256 and 4000 boxes.
- `tests/fledge/box_index.cpp`, `anatomy_damage`, `anatomy_tests`, `ecs_nereid_query_index_test`, `ecs_nereid_river_grade_test`, `ecs_nereid_confluence_contract_test`,
  `terraweave_landscape_test`, `spatium_migrations` and eight more `spatium_*` pass. Linux, linked by hand.

## Differences

- Coordinates stay within 2^62; the C++ took all of int64.

## Not run

Full build, macOS, MSVC, WebAssembly, iOS, Android, sanitizers.

## Next

The rest of `engine/spatial`: predicates, portals; then what its callers still hold.
