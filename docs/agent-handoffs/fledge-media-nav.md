# fledge-media — ways through graphs and air

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Taken over from the simulation thread's line of the free parts.

`engine/fledge/graph_ways.fdg` (search, field, groups, a kept graph) and `engine/fledge/air_ways.fdg` (box of cells, lines, ways). No C++ calls them yet: the callers
move soon (owner, 2026-12-29: no time for glue that will not stay). The C++ in `engine/nav` goes with its last caller: caves (`TerraWeaveCavernsGraphSolvers.h`,
`TerraWeaveCavernsNavigationRegionCache.h`), the match (`MatchCrossing.cpp`), `nemilib/bots/VolumeNav.h`.

What differs: a step that leads out of the graph or costs nothing stops the program in a search (the C++ threw); `keep` gives none and `refresh` false, as nothing changes then.

Checks: `tests/fledge/modules/graph_ways_test.fdg` and `air_ways_test.fdg` compute the same sums as the C++ with the same draws, built with GCC and Clang: 8 graphs with walls and
one-way jumps, 480 ways of each kind, also with too few cells to look at, 16 rounds of changes; 6 boxes of air, 1200 lines, 360 ways, with both kinds of numbers.
The pathfinding of a match was already in `engine/fledge/game`.

NOT RUN: speed, a build of the whole engine.

## Ways of caves

`engine/fledge/cave_ways.fdg` and `engine/fledge/game/cave_floors.fdg` on top of `graph_ways.fdg`, `cave_walk.fdg` and `game/nav_mesh.fdg`; the list of headers that they replace is in
`docs/fledge/caves.md`. Not called by C++ yet.

Checks: `game/cave_trials.fdg` gives the sums of the C++ (GCC 13) for 4 random caves, in both kinds of numbers; two more caves were compared once by hand and agree.

Few ways over meshes are found in these caves (19 of 936 questions), so most of the mesh is checked by its digest below land and by `game/nav_trials.fdg`.

NOT RUN: speed by itself, a build of the whole engine. `engine/nav/NavMesh.h` was moved by the graphics thread (`game/nav_mesh.fdg`).

## Who walks through caves

`engine/fledge/cave_walkers.fdg` on `ecs_world.fdg`, compared by `tests/fledge/modules/cave_walkers_test.fdg` (states and bytes of saves of 320 ticks, C++ built with GCC 13, `Fixed`).
Installing systems, access lists and hooks after a load stay with the caller: a tick calls the functions in order.

Still C++ of caves: `TerraWeaveCavernsNavigationEnvironment.h`, `...PlanetNavigation.h`, `...PlanetEcsNavigation.h` (they read water and PHYSIS out of the World of C++) and the hosts.
