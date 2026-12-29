# Arena rules for four RTS examples · 2026-12-30

Implementation 7524dbb935.

Base `75a8fc2422`. Last integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 55.4% written.

Compared the four native/GameRules.cpp files under examples/genres/rts
for survivors, moba, action-rpg and tower-defense. They have the same
ArenaRules implementation. `engine/fledge/game/wave_rules.fdg` shares
setup, tick, order and restore validation for their four module IDs.
The caller registers handlers, hashes and archives scalar fields.
NativeSystem.h allows bossDown in 0..1 and kills and choices in
0..UINT32_MAX. Restore must preserve the configured hero, boss, players,
threshold, choicesOn and every choice stat. Victory runs once per second
before processing the current tick's deaths and level-ups.

Direct filtered `tests/fledge/modules/wave_rules_test.fdg` passed 3/3
each in fixed and float. The initial test used legacy movement fields
and created no orders component. Switched to the actual hero movement
definition. A temporary C++ probe included the survivors ArenaRules
and registered it under each sample's own ID. It loaded each actual
rules.json and maps/start.json with seed 7, emitted an opponent death
with the configured boss index and a level-up for player 1, then tried
the defined commands. A temporary Fledge test used the same inputs,
removing nativeModules before setup and invoking the port directly.
With those four cases included, fixed and float passed 7/7 each.

All heroes had index 0. Boss index 3 in survivors and action-rpg set
bossDown. The absent boss in the other two kept bossDown zero. Each
counted one kill. Only survivors gained a choice. The three move_hero
commands succeeded at (14, 12). Survivors accepted power (damage 2)
and refused speed (stat 4) after spending the choice.

No changes to generated C++, CMake or the generator. Next run the
registered modules through the match, save and restore with the common
dispatcher. This check covered the rules directly, without a full
bot match or the complete native parity suite.
