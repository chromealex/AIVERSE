# fledge-media — caves

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

Stage 1, where bodies walk: `engine/fledge/cave_walk.fdg`, `exports/caves.fdg`, `engine/world/fledge/CaveWalk.cpp`. `CaveGraphGrid` moved from `...NavigationGraph.h`
to `...NavigationData.h`; `caveStand` and `caveHasFloor` are gone. The provider has new calls for many places at once: `holdsWay`, `floors`, `steps`, `gates`.

Stage 1 landed at 59fd4f4d82. It also repaired `TerraWeaveCavernsPlanetRuntimeBuild.h`, which named a function that an earlier part had removed.

Stage 2, chunks and edits: `engine/fledge/cave_plan.fdg`, `engine/world/fledge/CavePlan.cpp`, `tests/fledge/cave_plan.cpp`; 16 headers keep only their data.

Checks and times: docs/fledge/caves.md. Run with an older library of the rest: `tests/fledge/cave_walk.cpp` (GCC and Clang), `caves.cpp`, the tests of
several navigation sources, of authority on planets, of volume collision. Stage 2: `tests/fledge/cave_plan.cpp` (GCC and Clang) and 11 of the older tests of caves (`resident` needs the renderer and only passed the syntax check); all users of the headers pass a syntax check.

NOT RUN: a build of the whole engine, `FloatReal`, MSVC, macOS, phones, a game with caves.

Next: frames and motion of planets, shaft meshes, what is asked for on a planet; then `engine/render/TerraWeaveCaverns*`. JSON, `std::async` owners stay C++ for now.
