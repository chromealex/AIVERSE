# fledge-media — caves

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

Stage 1, where bodies walk: `engine/fledge/cave_walk.fdg`, `exports/caves.fdg`, `engine/world/fledge/CaveWalk.cpp`. `CaveGraphGrid` moved from `...NavigationGraph.h`
to `...NavigationData.h`; `caveStand` and `caveHasFloor` are gone. The provider has new calls for many places at once: `holdsWay`, `floors`, `steps`, `gates`.

Checks and times: docs/fledge/caves.md. Run with an older library of the rest: `tests/fledge/cave_walk.cpp` (GCC and Clang), `caves.cpp`, the tests of
several navigation sources, of authority on planets, of volume collision.

NOT RUN: a build of the whole engine, `FloatReal`, MSVC, macOS, phones, a game with caves.

Next: levels of detail, chunks that are loaded, edits, saving; then planets and `engine/render/TerraWeaveCaverns*`.
