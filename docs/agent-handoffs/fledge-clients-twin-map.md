# Imported types, map and script data

Implementation 734a37fd4a.

Follows the unit queries in `6190480665`. Branch progress before landing
was 31.3% switched and 57.6% written. This stage leaves the C++ files in place.

## Comparison

Compared `engine/game/ScriptApi.cpp` from `gTypeInfo` through `gHasData`
and `gSetVar`, `gAddVar` with the existing Fledge gameplay owners.
`game/twin_map.fdg` copies type information, costs, tag names and ordered
upgrade ids. It delegates terrain, passability and area bounds to the world
used by the match. The variable calls share trigger state. The setter has
zero results, the adder returns one fixed number and map size returns two
integers. The hook parser and result expansion live in `game/twin_syntax`
and `game/twin_tick`. Tag enumeration is shared with `game/twin_units`.

`NativeLua.cpp` leaves the VM's pushData and dataHas callbacks unset.
Accordingly a twin gets a detached copy of existing script data, even in
simulation mode. It never creates an ECS component by reading. The typed
copy follows `Script.cpp` and `game/tables` for integer, fixed, boolean,
text and nested tables up to depth 40. Numeric keys can be negative or
sparse. The length operator returns the contiguous prefix for such records.
Other Lua implementations may choose a different border for a table with holes.

## Checks

The first test in `tests/fledge/modules/twin_map_test.fdg` contains the
map, rules and exact Lua body used for the C++ check. Add the income entry
to nativeModules and place that body in `native/income.twin.lua` in a
temporary project. The existing native headless executable passed
`--lua-twin-parity --require-twins --seed 37 --twin-ticks 42` with no
errors, no differences and firstDivergence -1. Fledge runs the same
assertions on its loaded map at ticks 0–41. This checks the Lua results
without comparing two headless binaries byte for byte.

An intermediate check caught unsupported nested optional/error return types
and a postfix increment. The final dispatcher delegates directly to unit
queries. Pinned `fledge check game/twin_hook.fdg` passed.

The pinned interpreter passed 5/5 map tests in fixed and 5/5 with
`--feature float`. Fixed-mode regressions passed 4/4 units, 5/5 economy
and 6/6 ipairs. The separate tests exercise malformed calls, sparse keys,
edits during iteration and trigger writes.

## Next

Continue with spawn and damage actions. The interpreter still lacks the
host diagnostic sink for `game.log` and arbitrary Lua table syntax. No
CMake run, generated code change or whole-file Ready declaration here.
