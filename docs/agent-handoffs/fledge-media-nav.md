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

Next: the ways of caves (`cave_ways.fdg`) on top of these.
