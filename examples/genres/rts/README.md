# RTS genre acceptance examples

Nine small authored rule/map projects exercise existing RTS mechanics. These are
acceptance fixtures, not full games or claims of complete genre coverage. Tower Defense
is an RTS subgenre. No external/commercial assets are required.

Gameplay logic is C++ (owner rule 2026-12-05; Lua only for UI logic): every project with
rules of its own carries them as a project C++ module in `native/` (`rules.json`
`"nativeModules"`, [docs/native-modules.md](../../../docs/native-modules.md)):

| Project | Module | Rules |
|---|---|---|
| idle, city-builder, colony, survival | `<project>_rules` (resource goal) | player 1 wins at 250 gold (checked every second) |
| tower-defense | `tower_defense_rules` (arena) | kills of the opposition's units in the HUD variable `kills` |
| moba | `moba_rules` (arena) | `kills`; rules command `move_hero` (map click) moves the hero |
| action-rpg | `action_rpg_rules` (arena) | `kills`, `move_hero`; victory at 12 kills once the boss died |
| survivors | `survivors_rules` (arena) | as action-rpg, plus a level-up choice: commands `power` (1) / `speed` (2) buff the hero |
| turn-based | — | data only (`victory: noUnits`, `turns`) |

The modules replaced `scripts/game.lua`; `tests/lua_port_parity_test.cpp` (ctest
`lua_port_parity`) runs every project with bots and scripted commands on seeds 1–3 and checks
that the winner, end tick and gameplay state match the recorded Lua outcome
(`tests/lua_port/baseline.txt`) and that a save restored mid-match continues identically.

Regenerate data and modules from the repository root with `python3 tools/genres/create_samples.py`
(edit the generator, not the generated `native/GameRules.cpp`). To play a project, build a host with
its modules: `aiversebuild --project examples/genres/rts/<project> ...`, `-DAIVERSE_CONTENT_DIR=<project>`,
or Studio **Build → Project C++ modules**; generic hosts report the module as not compiled.
