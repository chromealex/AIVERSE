# fledge-engine — stage 43: graphs from the package

Owner: engine. Branch `claude/project-thread-85kgdi`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-numbers.md.

- Package `graphs` of Fledge took the place of `engine/core/Graphs.h`: fewest edges, order, cheapest ways from many sources,
  connected parts. `engine/fledge/Graphs.h` calls it; `engine/core/Graphs.h` only gives its names to `nemi::lib`.
- Deleted, as only one test or nothing called them: ways from one source, paths, depth first, A*, strong parts, spanning
  forests, `GraphFlow.h`, `GraphAnalysis.h`. The package has them for code in Fledge.
- `nemi_engine`, `NEMI::libraries` and `nemi_meta_schema` link `nemi_fledge` now. `libraries` and `engine/meta` include
  `platform/cmake/Fledge.cmake` themselves in projects without the engine. The library is built only for what links it.
- `GraphSupportCache.h` and `GraphPowerAllocation.h` stay C++ until the simulation moves.

One difference: `kInfiniteCost` is 2^63 - 1 (before 2^64 - 1). Edge costs must be below it.

Results (Linux container):

- The C++ before (with the same `kInfiniteCost`) and the package on the same input: 150000 random graphs, one digest of all
  results, equal. `tests/fledge/graphs.cpp` records the digest of 1500; GCC and Clang builds of the C++ before, the package on
  x64 and in WebAssembly give it. The digest `graphs` of `nav_path_migration` is new, as the test no longer calls ways from
  one source; the C++ before gives the same new one.
- Microseconds before and now: lattice of 2401 vertices, fewest edges 34 and 107, cheapest from two sources 363 and 826, parts
  234 and 132; 12 vertices, order 0.2 and 0.8, fewest edges 0.2 and 0.6.
- CTest in the engine, 15 tests of the callers (graphs, libraries, app, ECHO, FRACTURE, linked processes, resonance, mods,
  shader graph, navigation, live operations, strategy, production) pass. `tests/world_processes_verify.sh` passes.
- `tests/meta` as a project of its own: all 18 pass, `skill_library_isolation` only after `nemi_fledge` left the client's
  libraries. `tests/libraries` as a project of its own: the 4 tests that use graphs pass.

FAILS: `demos/prisma-compositor/build.sh` does not link: its list lacks sources of weather and ray tracing that `Prisma.cpp`
needs. That is older than this stage, which only added the Fledge code to the list.

NOT RUN: the whole suite, `tests/libraries/native_consumer.py`, Studio, the engine in WebAssembly, MSVC, macOS, iOS, Android.

Next: `gametree` (delete `TurnSearch.h`), then `zstd`.
