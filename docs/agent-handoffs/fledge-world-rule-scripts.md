# Rules of a game in Fledge

Branch `claude/project-thread-1rl4ex`, into `claude/project-thread-85kgdi`. How to write them: [docs/fledge/rule-scripts.md](../fledge/rule-scripts.md).

In `engine/fledge/game/`, not connected to C++:

- `tables.fdg`: the table that rules keep, its bytes in a save as Lua wrote them;
- `rule_scripts.fdg`: events, periods, areas, thresholds, timers, commands with prices and cooldowns, vetoes, what is saved and what goes into the checksum;
- `rule_api.fdg`, `rule_fields.fdg`: what rules ask of a match and do to it: units, orders, resources, land, fields;
- `carrying_over.fdg`: what a match leaves for the next one;
- `match_setup.fdg`: `Wish` has `script`, the rules of the game.

A whole match runs without C++ now: `match_setup.begin`, `match_run.step`, computer players, rules. `tests/fledge/rules/rule_lab.fdg` runs one and writes checksums.

Compared with the C++ and Lua of before the move (`nemi_headless --checksum-log`, Linux container, x64), the checksum of every 20th step:

- `tests/checksums/games/lua_lab`, map valley, seeds 1 and 2, 60 seconds each, with computer players: the same;
- `skirmish`, map valley, 20 seconds: the same;
- a save of the old engine is read, and all 577 parts of its state are those of the new match at that step.

Mended on the way: the checksum of a match with rules in Fledge was always the same number; a match without scripts wrote four bytes too many into its save,
so saves of the old engine could not be read; the systems of scripts were not in the match, because the rules came after its setup.
In what had landed before: native cooldowns were always counted as there, which gave games with commands of their own another version of the save.

NOT RUN: `carrying_over.fdg` against C++, commands of a game against C++, other templates (running), the group teleport test
(`fid_group_teleport_chronosphere_and_recall`: a save of step 60 does not load, reason not known), `planet_matches_deterministic_and_replay` (the lab
ended early), float mode, Metal, WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: the functions of rules for raids, progression, bosses, premises, traffic and ways over a grid; then the modules of the standard rules that are still Lua.
