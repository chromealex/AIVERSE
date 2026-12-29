# Rules in Fledge: raids, perks, bosses, premises, traffic, and what goes from match to match

Branch `claude/project-thread-1rl4ex`, into `claude/project-thread-85kgdi`. After [fledge-world-rule-scripts.md](fledge-world-rule-scripts.md).

- `engine/fledge/game/rule_heroes.fdg`: raids, levels and perks, bosses; `rule_town.fdg`: careers, premises, traffic, services; `rule_grid.fdg`: ways and lines
  over a grid of the rules' own. They hold what is more than one call; the rest is called in its module, see the table in
  [docs/fledge/rule-scripts.md](../fledge/rule-scripts.md).
- `tests/fledge/rules/template_rules.fdg`: the Lua of the templates `boss_arena`, `extraction`, `perk_arena`, `scripted` in Fledge.
- `tests/fledge/rules/carry_lab.fdg`: what a match leaves for the next one.

Compared with the C++ and Lua of before the move (Linux container, x64), whole matches with computer players, the checksum of every 20th step:

- the four templates above: the same, `boss_arena` 20 seconds, the others 30;
- `tests/checksums/games/lua_lab`, seeds 1, 2 and 3, 60 seconds: the same;
- templates without scripts, one map each, 20 seconds: the same but for `planets` (big_planet) and `skirmish` on firestorm_valley. The setup of these has no
  NEREID water of the ECS and no PHYSIS nature yet (clients thread);
- `carrying_over.fdg`: units and stock into the next mission, careers, an account with premises: the same documents and the same checksum after each of 9 steps.

NOT RUN: `rule_town.fdg` for traffic and services and the summon circles against C++ (no template uses them), commands of a game's own against C++, the group
teleport test, `planet_matches_deterministic_and_replay`, float mode, Metal, WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: what is left of `engine/game` and `engine/sim` without a Fledge module, and the standard rules that are still Lua (`engine/game/ScriptStd.cpp`, `engine/game/lua`).
