# fledge-clients, stage 2: AI6, the main computer player of Bunker Wars

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `games/bunker-wars/fledge`: `battle.fdg` (points, players, groups, ways, losses at towers) and `ranks.fdg` (state of the map, what each
  point is worth, orders; modes Domination and King of the Hill, maps 11001 and 17005). A third library for `tools/fledge/generate.py`:
  `nemi_bunker_wars_fdg`, CMake target `nemi_bunker_wars_fledge` (`Library.cmake`).
- Gone from the C++: ranker, worker and map state of `BwAI.cpp`; losses, ways beside towers and the reducers of `BwAIWorld.cpp`.
- The table of routes is kept between ticks. It was made anew each tick, as nothing in the engine clears `lanesDirty`.
- `engine/fledge/PlanetMap.h`: `MapBody` is `SkyBody`; `MapWays.h` has a struct of the same name, and `nemi_client` did not build.

Results (Linux container, x64, GCC, Release):

- 48 matches against the C++ before: commands, saved states every 20 ticks and final checksums are the same.
- Both players take 51 µs a tick, before 475 µs; 54 µs with the C++ and the table of routes kept. Details in docs/fledge/clients.md.
- `bunker_wars_ai` (60 checks), the new `bunker_wars_mind`, `fledge_planet_map` and `fledge_view_scripts` pass; `nemi_client` builds.
- `bwai_bunkerwars_expert_beats_ashley` is skipped, as it needs the game's own data (`NEMI_BW_GAME_DIR`).
- With both numbers of the simulation (fixed point and double) the module compiles; made-up battles give the same orders in 599 of 600.
- `nemi_headless` links with the module (`NEMI_NATIVE_DIR=games/bunker-wars/native`).
- `check_numeric_mode.py` and `generate.py --check` pass.

NOT RUN: WebAssembly, MSVC and MinGW (`nemi_bunker_wars_fdg.dll` is not in `tools/release/package_engine.py`: the engine's package does not
contain the game), macOS, iOS, Android, the whole CTest suite.

Next: Bishop and Ashley (`BwAIBots.cpp`), then skills, openings, triggers and data of the module.
