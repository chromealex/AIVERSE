# Fledge in the engine: caves beyond their walls

Rules: [Fledge in the engine](../fledge-in-engine.md). How far a wall is, blocks of walls, holes, collars and solid bodies: [world](world.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| Where a body may be and which steps it may take: walls, ground, bodies that lean with the ground of a planet, water, areas, costs; a whole way, the cells next to one, steps between blocks of cells, the floors of a column | `engine/fledge/cave_walk.fdg` | C++ of `engine/world/TerraWeaveCavernsNavigationData.h`, a part of `...NavigationGraph.h`, `...NavigationAdapters.h`, `...PathRouter.h`, `...GraphSolvers.h` |

C++ side: `engine/world/fledge/CaveWalk.cpp`. Exports: `engine/fledge/exports/caves.fdg`. The game answers through one function that gets the number of a
question; what it throws goes on after the call. Searches for ways stay in `engine/nav`.

## Checks

`tests/fledge/cave_walk.cpp` has digests of the old headers: 27,000 bodies at places, 21,600 steps, 240 ways, 60 boxes of cells, 80 searches, 960 columns, with
random sets of what the game knows. GCC 13 and Clang 18 agree. Only `Fixed` numbers ran; `FloatReal` has the same function and did not run.

`GPU-TWIN: exempt`: each place asks the game. `SIMD: exempt`: a place stops at the first wall that it finds.

## Times

Linux x64, GCC, microseconds, a body of 30 x 180 cm. A leaning body takes its up from the game.

| Part | New | Old | New, leaning | Old, leaning |
| --- | --- | --- | --- | --- |
| Any place, a free place | 14.0, 30.2 | 13.9, 30.1 | 5.3, 13.0 | 13.1, 35.2 |
| A step of 50 cm | 69 | 76 | 26 | 88 |
| The cells next to one | 41 | 50 | 5.4 | 17 |
| Steps between blocks, 576 cells | 19,150 | 28,990 | 2,330 | 9,940 |
| **Is a place loaded, without a rule for it** | 0.14 | 0.005 | 0.14 | 0.005 |

Bold: slower, for the work on speed before 6.0.0.
