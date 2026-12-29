# Handoff: cells, planes and rays of engine/spatial, in Fledge

2026-12-29, branch `claude/project-thread-5t7520`, landed in `claude/project-thread-85kgdi`.

## Done

- `grid_walks.fdg`: cells of a box and of a segment, for whole numbers and floats. `cell_stores.fdg`: what is in which cell. `plane_tests.fdg`: boxes, balls and rays, one at
  a time. None has functions for C++: Fledge calls them.
- Eleven headers that only tests included are gone, with their tests; the table in `docs/fledge/core.md` names them.
- Every header left in `engine/spatial` but `CubeSphere.h` and `SphereTopology.h` (game logic) stands in the list "Ready, waits for its callers".

## Checked

- The sums in the tests of the three modules and of `screen_box.fdg` are those of the old C++ over the same questions: 20,000 boxes, 20,000 boxes of floats, 20,000 segments,
  4,000 rectangles, 5,000 things in groups, 60 frames, 40 budgets, 60,000 planes, 4,000 views, 60,000 rays, 3,000 polygons, 40,000 boxes behind a matrix.
- `spatium_migrations` passes. Linux.
- `dense_buckets`, `dense_cell_lists`, `bounded_ranking` and `surface` of `engine/fledge/game` came with the systems of a match; this stage only lists them.

## Not run

Full build, macOS, MSVC, WebAssembly, iOS, Android.

## Next

Whoever moves the last caller of a header in the list deletes both.
