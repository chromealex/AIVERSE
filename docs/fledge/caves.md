# Fledge in the engine: caves beyond their walls

Rules: [Fledge in the engine](../fledge-in-engine.md). How far a wall is, blocks of walls, holes, collars and solid bodies: [world](world.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| Where a body may be and which steps it may take: walls, ground, bodies that lean with the ground of a planet, water, areas, costs; a whole way, the cells next to one, steps between blocks of cells, the floors of a column | `engine/fledge/cave_walk.fdg` | C++ of `engine/world/TerraWeaveCavernsNavigationData.h`, a part of `...NavigationGraph.h`, `...NavigationAdapters.h`, `...PathRouter.h`, `...GraphSolvers.h` |
| Which chunks are made, held and let go, and how fine they are; what an edit touches; groups that are shown together; faces that fit; numbers of bodies that are lent; edits of people, their checks and their commands | `engine/fledge/cave_plan.fdg` | C++ of `...Streaming.h`, `...WorldResidency.h`, `...DistanceLod.h`, `...ChartPreview.h`, `...DirtyQueue.h`, `...NavigationInvalidation.h`, `...Shards.h`, `...SeamGate.h`, `...ColliderLeases.h`, `...EcsCommand.h`, a part of `...Raycast.h`, `...VolumeSnapshot.h`, `...SdfSpatialIndex.h`, `...EcsAuthority.h`, `...PlanetRegion.h`, `...MultiNav.h` |
| The axes of a chart and of somebody who stands there, charts that may touch, blocks under a chart, which charts are loaded, leaves of a cut that must not lie on each other; walls of a shaft; what may go to the graphics card in a frame, who draws a chunk, when a preview tries again, tables between the GPU steps, corners of cut ground | `cave_planet.fdg`, `cave_show.fdg` | C++ of `engine/world/TerraWeaveCavernsPlanet{Frame,Motion,Demand,BodyCut}.h`, a part of `...NavigationEnvironment.h`, `...ShaftMesh.h`; `engine/render/TerraWeaveCaverns{GpuUploadBudget,PresentationLeases,PreviewPacer}.h`, a part of `...GpuMesh.h`, `...Resident.h` |
| Ways through caves: over cells between two places, in a box of cells that stays and is read again where the world changed, over floors as a navigation mesh, by names, with ways that were found before and news of changes. **Moved, waits for its callers** | `engine/fledge/cave_ways.fdg`, `engine/fledge/game/cave_floors.fdg` | the headers below |
| Who walks through caves: goals, searches a few in a tick, following a way, wishes for a motor of the game, their saves. **Moved, waits for its callers** | `engine/fledge/cave_walkers.fdg`, on `ecs_world.fdg` | `CaveSimulationNavigation.h`, `CaveEcsRouteFollow.h`, `CaveEcsSteering.h` |

C++ side: `engine/world/fledge/CaveWalk.cpp`, `CavePlan.cpp`, `CavePlanets.cpp`, `engine/render/fledge/CaveShow.cpp`. The classes keep their lists as sorted arrays; a call gets a list and gives the new one back. Exports: `engine/fledge/exports/caves.fdg`. The game answers through one function that gets the number of a
question; what it throws goes on after the call. The C++ still searches with `engine/nav`; `cave_ways.fdg` uses `graph_ways.fdg`.

## Checks

`tests/fledge/cave_walk.cpp` has digests of the old headers: 27,000 bodies at places, 21,600 steps, 240 ways, 60 boxes of cells, 80 searches, 960 columns, with
random sets of what the game knows. GCC 13 and Clang 18 agree. Only `Fixed` numbers ran; `FloatReal` has the same function and did not run.

`tests/fledge/cave_plan.cpp` does the same for lists, edits and commands: random orders, answers that are too late, and requests that must be refused. Refusals keep
the type of the exception; some have another text.

`tests/fledge/cave_show.cpp`: 400 charts on two bodies, 400 choices of charts, 3,000 cuts, 200 shafts, budgets, tickets and tables of random frames.

`GPU-TWIN: exempt`: each place asks the game. `SIMD: exempt`: a place stops at the first wall that it finds; lists of chunks are a few hundred long.

`engine/fledge/game/cave_trials.fdg` has the sums of the old headers for 4 random caves with 3 bodies each: searches by all names, repeated questions, a box of cells through
three changes, meshes of floors; both kinds of numbers. What differs: a wrong body or grid gives no way (the C++ threw), and a way that was not found is `none` without revisions.

`tests/fledge/modules/cave_walkers_test.fdg`: 16 walkers in each of 4 caves for 80 ticks, with changes of the cave, new orders and entities that go; the bytes of their saves are those of the C++.

## Ready, waits for its callers

- `engine/world/TerraWeaveCavernsNavigationData.h`: `cave_ways.fdg` (`Cave`, `Knows`, `walk`)
- `engine/world/fledge/CaveWalk.cpp`: `cave_ways.fdg`
- `engine/world/TerraWeaveCavernsNavigationGraph.h`: `cave_ways.fdg`
- `engine/world/TerraWeaveCavernsGraphSolvers.h`: `cave_ways.fdg` (`over_cells`, `usual_finders`)
- `engine/world/TerraWeaveCavernsNavigationRegionCache.h`: `cave_ways.fdg` (`Region`)
- `engine/world/TerraWeaveCavernsPathRouter.h`: `cave_ways.fdg` (`Finders`)
- `engine/world/TerraWeaveCavernsNavigationPublication.h`: `cave_ways.fdg` (`News`)
- `engine/world/CavePathQueryCache.h`: `cave_ways.fdg` (`Memory`)
- `engine/world/TerraWeaveCavernsNavigationInvalidation.h`: `cave_plan.fdg` (`cells`), `game/cave_floors.fdg` (`mark`)
- `engine/world/TerraWeaveCavernsNavigationAdapters.h`: `game/cave_floors.fdg` (`source`; sums of `game/cave_trials.fdg`)
- `engine/world/TerraWeaveCavernsMultiNav.h`: `game/cave_floors.fdg` (`open_source`)
- `engine/world/TerraWeaveCavernsAuthoredNav.h`: `game/cave_floors.fdg` (`open_source`)
- `engine/world/TerraWeaveCavernsNativeNavSolver.h`: `game/cave_floors.fdg` (`mesh`, `over_mesh`)
- `engine/world/TerraWeaveCavernsNativeNavMeshCache.h`: `game/cave_floors.fdg` (`Meshes`)
- `engine/world/CaveSimulationNavigation.h`: `cave_walkers.fdg` (the caller puts `find_ways`, then `walk` or `wish` into its tick)
- `engine/world/CaveEcsRouteFollow.h`: `cave_walkers.fdg` (`walk`)
- `engine/world/CaveEcsSteering.h`: `cave_walkers.fdg` (`wish`)

## Times

Linux x64, GCC, microseconds, a body of 30 x 180 cm. A leaning body takes its up from the game.

| Part | New | Old | New, leaning | Old, leaning |
| --- | --- | --- | --- | --- |
| Any place, a free place | 14.0, 30.2 | 13.9, 30.1 | 5.3, 13.0 | 13.1, 35.2 |
| A step of 50 cm | 69 | 76 | 26 | 88 |
| The cells next to one | 41 | 50 | 5.4 | 17 |
| Steps between blocks, 576 cells | 19,150 | 28,990 | 2,330 | 9,940 |
| **Is a place loaded, without a rule for it** | 0.14 | 0.005 | 0.14 | 0.005 |

| Part | New | Old |
| --- | --- | --- |
| A round for 405 chunks: nothing to do, somebody moves, the simple planner | **86**, **118**, 83 | 72, 94, 81 |
| An edit marks its chunks | **0.5** | 0.4 |
| 8 chunks change in groups | **2.5** | 0.4 |
| One edit of 1000 | **9** | 4 |
| A column of a map for walkers | 114 | 479 |
| Blocks under a chart | **0.29** | 0.17 |
| Size of a cell, budget of a frame, preview | **0.017**, **0.020**, **0.004** | 0.001, 0.001, under 0.001 |
| A ticket of a chunk begins and is confirmed | **0.050** | 0.024 |
| Sums, a table of edges, 32,768 places | 8.6, 35 | 8.6, 108 |
| Walls of a shaft | 5.5 | 5.4 |
| 2000 triangles of cut ground | **399** | 249 |

Bold: slower, for the work on speed before 6.0.0.
