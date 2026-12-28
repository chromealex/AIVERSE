# fledge-apps, stage 2: victory, waves, automatic buildings and selling

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-resource-repair.md, target `6.0.0`.

- `engine/fledge/match_rules.fdg` decides: who is out, who won, which waves come and how large, which building the engine picks, what
  it costs, what a sold one gives back. For both numbers of the simulation, behind `engine/fledge/MatchRules.h`.
- `engine/game/StdRules.cpp` reads the world and does it. It has the questions about the world that `ScriptStd.cpp` had, and the
  `core` table of Lua uses the same ones. It is C++ until the world is in Fledge.
- Deleted: `engine/game/lua/{victory,waves,commands}.lua`. A game still replaces the rules with `scripts/std/<name>.lua`
  (docs/scripting.md).

Results (Linux container, GCC, Release):

- The deleted Lua against Fledge, 600000 random matches, sets of waves and commands with floating-point numbers: no difference.
- Whole matches in fixed point, the build before against the build after, checksums: the 96 of `tests/checksums` and 55 with other
  victory rules (all eight modes, five games): all equal. Three games with the deleted Lua as their own `scripts/std`: equal too.
- `fledge test` 4 of 4; `nemi_fledge_match_rules_tests` passes.

`tests/checksums/baseline.txt` is out of date: 93 of its 96 lines differ from the build before this stage too. Not touched here.

NOT RUN: `nemi_tests` (it has the test of selling in a match), a build in the float mode, WebAssembly, MSVC, macOS, iOS, Android.

Next: `engine/game/lua/triggers.lua`. Most of it acts on the world, so it should move with `engine/game` (area sim).
