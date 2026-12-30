# Imported unit queries in headless twins

Implementation 6190480665.

Base `e3e389c280`. The branch measurement before landing was 31.3% switched
and 57.6% written. This stage leaves the C++ owner in place.

## Scope

Compared `engine/game/ScriptApi.cpp` (`unitArg`, `readFilter`, selection,
`gUnits` through `gHasStatus`) with `engine/fledge/game/rule_api.fdg`.
The shared rules already own entity order, distance ties, off-map and HP
exclusions, data predicates before limits, and nearest among filtered hits.
`game/twin_units.fdg` decodes the Lua arguments and builds snapshots from
the same ECS. Packed handles keep the generation. A handle with zero HP can
still resolve while a stale generation cannot. Status and stat identifiers
are checked even for a missing unit.

`game/twin_syntax.fdg` and `game/twin_tick.fdg` support named filter tables,
tags and statuses as dense lists, and the two results of `game.pos` and
`game.hp` in final argument or assignment position. Parentheses narrow a
call to one result. Edits to returned snapshots stay local to the hook.

## Verification

* The first test in `tests/fledge/modules/twin_units_test.fdg` supplies the
  same map, rules and Lua body to the two checks. For the C++ check add
  `nativeModules: [{"id":"income"}]` to the rules and install the body as
  `native/income.twin.lua` in a temporary project. Existing C++ headless
  with `--lua-twin-parity --require-twins --seed 37 --twin-ticks 42` passed
  all 42 ticks with firstDivergence -1 and no errors. The Fledge test drives
  the hook on the loaded map at ticks 0–41. This compares the Lua assertions,
  without claiming a byte comparison between the two headless executables.
* The initial fixture gave the hall a boolean structure flag. Both engines
  counted zero buildings. Nesting the footprint in the required structure
  object fixed the fixture. The test also writes value components in their
  pool and edits the nested tags list through a local variable.
* Pinned Fledge interpreter with filter `twin` passed 4/4 fixed and 4/4
  with `--feature float`. Coverage includes bad filter values, stale and
  off-map handles, script data, nonempty statuses and unchanged ECS checksum.
* Existing fixed-mode regressions passed 65/65 with filter `twin` in
  economy, syntax, commands, api, file, keys, fx, multiple, varargs, ipairs,
  scope and text.

## Remaining work

Named constructors and dense lists cover the filter API. Arbitrary mixed
Lua tables and chained assignment targets remain outside the importer.
Continue with the type and map queries in ScriptApi. No C++ removal,
CMake rebuild or full integration gate was attempted in this stage.
