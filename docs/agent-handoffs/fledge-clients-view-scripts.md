# fledge-clients, stage 1: view scripts of games

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- A game can have its view scripts in Fledge: modules `view`, `ui`, `game`, `sound` in `engine/fledge/scripts`, compiled into the game by
  `tools/fledge/scripts.py` (target `nemi_scripts`), called by `engine/view/game/GameViewScriptFledge.inl`. No interpreter in the game.
- Moved from Lua: the scripts of five demos (`order-upgrade`, `client-command-controls`, `material-techniques`, `model-triplanar`,
  `voce-speech`) and `lab` of `tests/checksums/games/lua_lab`. Their Lua is gone.
- `GameViewScript.cpp`: fields of an event, the camera, the selection and values of documents are one code for both languages.
- `nemibuild` compiles the scripts of a project and passes `NEMI_SCRIPTS_DIR`. `lua_policy.py` does not report `.fdg`.

Results (Linux container, x64, GCC, Release):

- `fledge_view_scripts` passes. The five demos, played with the old Lua and with Fledge, ask for the same: 0 differences.
- One frame: as fast as Lua where a script does nothing, 1.5 to 11 times faster where it works. Table in docs/fledge/clients.md.
- 400000 frames of `distance` and of `speech` add 4 MB each, freed at the end of the match.
- `nemi_tests`: 900 of 900 pass.
- `tests/agent_bridge/test_carry_over.py` passes; `scripts.py --check` and `generate.py --check` are up to date.
- `nemi_client` did not build in the shared branch: two structs named `MapBody` met in `MinimapPlanet.cpp`. Fixed in stage 2 (`SkyBody`).

NOT RUN: a demo on a screen, `nemibuild` on a project with scripts of its own, WebAssembly, MSVC and MinGW (the table in `Host.c` is for
them), macOS, iOS, Android, the whole CTest suite.

Next: the computer player of `games/bunker-wars` (3700 lines of C++), then `view.send`, `state` and the `game.*` queries that the wizard kit and
`universal_ai_gather` need, UI Lua, the logic of `apps/client`.
