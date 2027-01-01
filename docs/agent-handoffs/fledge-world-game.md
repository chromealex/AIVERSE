# fledge-world — stage 13: bots, arithmetic of scripts, tiles, ground of computer players, lanes

Owner: engine. Branch `claude/project-thread-1rl4ex`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/world.md.

- `bot_mind.fdg`, `bot_ways.fdg` (C++ side `engine/bots/fledge/BotMind.h`): everybody goes over as rows; Fledge asks for sweeps, places of the patrol and
  the next step.
- `script_float.fdg`: angles in whole numbers of 128 bits. One operation (a sum, a product) stays in the binding of Lua and goes with it.
- `tile_maps.fdg`: a set of tiles is one list of numbers, kept in `Tileset::table`. `resolveCells` answers for a part of a map.
- `rival_ground.fdg`, `lanes.fdg`: `lanes` asks the map for a door, a free place, the ground of a planet and what is up there.

Results on Linux with gcc 13, `-O3`, fixed numbers of the simulation:

- `nemi_tests`: 280,951 checks, 0 failed. `nemi_actor_tests` passed. `nemi_editor_core` and `nemi_client` are built.
- 131 programs of bots, navigation, softlock, tiles, lanes, buildings, terrain and people pass; 2 are skipped (no graphics card);
  `nemi_building_authored_world_test` and `nemi_bot_match` need arguments and did not run.
- The five test programs of this stage give the digests of the C++ before.
- `nemi_spatium_migrations_render_tests` does not link: `validSurfaceRayVirtualBounds` is declared and called but defined nowhere on the shared
  branch either. It belongs to the render thread, which knows.
- Slower than the C++ stay lanes on planets (5511 to 5632 us) and what docs/fledge/world.md lists; by the decision of 2026-12-29 speed is tuned after the whole move.

NOT RUN: Metal, WebAssembly, MSVC, macOS, iOS, Android, a real graphics card, `renderbench`, `check_feature.py`. The float mode of bots and lanes is generic
code of the same files, but its test programs did not run: the libraries of this build have the fixed mode.

Next: diplomacy of campaigns (`StrategicDiplomacy.h`), rooms of dungeons, readers of the rules (`GameData.cpp` and its parts), decisions of computer
players; the logic on the ECS when Fledge has objects with state for C++.
