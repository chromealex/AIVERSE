# Imported command, player ability and mode snapshots

Implementation 30b0311193.

Follows `adcf346493`. Branch progress before landing was 31.3% switched
and 57.6% written. This stage leaves the C++ owners in place.

## Comparison

Compared `engine/game/ScriptApi.cpp` gCommands, gCommandCooldown,
gPlayerAbilities and gModes and the cooldown read in ScriptEngine.cpp.
`game/twin_descriptors.fdg` copies the ordered definitions from script_commands
and reads per-seat timers from rule_scripts. Integer arguments expose bounds
and default. Enum arguments expose their ordered values. The remaining four
argument kinds expose only name and type.

The ability array is one-based, while its index field is zero-based.
The base id stays fixed when the definition changes at a higher level.
The normal skills and dungeon owners select the active definition and check
availability. Mode points use one-based indexing, outcomes, resource levels
and hill scores use actual seat or team numbers including zero. A missing
mode block yields nil. Neither reads nor edits to returned Lua tables write
back to the match. The importer dispatches these four calls through
`game/twin_syntax.fdg` and `game/twin_tick.fdg`.

## Checks

* Pinned Fledge check passed on the independent module and then on
  game/twin_hook.fdg. Interpreter tests passed 4/4 fixed and 4/4 float.
* The first test of `tests/fledge/modules/twin_descriptors_test.fdg`
  supplies a map, rules and a Lua hook. Added the income module to the
  rules and installed the hook as `native/income.twin.lua` in a temporary
  project. Existing C++ headless with
  `--lua-twin-parity --require-twins --seed 37 --twin-ticks 42` passed
  all 42 ticks with firstDivergence -1 and no errors. Fledge evaluates
  the same Lua assertions on the loaded map at ticks 0–41. This does
  not compare the two headless binaries byte for byte.
* Additional interpreter checks issue an accepted script command, inspect
  separate seat timers and a level-two ability, edit a cost snapshot while
  preserving the match checksum, distinguish a stale point from a live one
  and cover empty modes, invalid command ids and missing players.

## Next

Continue with gameplay modifier calls and traffic queries. No whole-file
Ready claim, CMake rebuild or full integration gate in this stage.
