# NativeLua ordered table iteration

Base `5862d2526b`. Implementation `46065abb77`. Last reading before integration was 31.3% switched and 58.3% written. No entry moves to Ready.

## Comparison

`engine/game/NativeLua.cpp` opens the simulation VM and creates a state table with a, id and v. The two proxies are userdata. Command tables have twelve fields. `engine/game/Script.cpp` installs sortedPairs, sortedPairsIter and tableCount, with keyless from the prelude defining the mixed key order.

The extended parser handles one or two bindings in direct pairs and sorted_pairs loops. The original strict parser remains unchanged. `twin_pairs.fdg` charges the key snapshot before allocating it, visits false and true, signed integers and strings, and reads the value at each iteration through the existing metatable access path. Deleting a key leaves it in the snapshot. New keys are absent. Dense rows may become sparse during the walk. The count helper uses raw sizes without sorting, including table literals in file constants. `twin_tick.fdg` handles boolean keys, proxy aliases and loop scope. A user local named table retains its own count member.

## Checks

Ran the existing native Income runner with the MAP, RULES, GOOD and BAD strings in `tests/fledge/modules/twin_pairs_test.fdg` via --lua-twin-parity --require-twins --quiet --seed 37 --twin-ticks 5. GOOD returned 0 with firstDivergence -1 and 16 output lines. The first three counts were 3, 7 and 3. The deleted a key read 19 via __index, while z yielded nil. BAD returned 1 with firstDivergence -1 and five native errors at lines 4 through 8. The headless Fledge test checks those same lines, error messages and divergence values.

The pinned interpreter (7e23e18aa9) passed 36/36 in fixed and 36/36 in float, staging twin_pairs, twin_ipairs, twin_base, twin_syntax, twin_keys and twin_scope together. Additional checks exercise returning from a command loop, breaking after a private command edit, state aliases, snapshot budget, shadowing and invalid bindings. No new C++ build or generated engine artifact was needed.

## Boundaries

The importer still excludes arbitrary iterator functions, indirect pairs calls and identity-based table or function keys. This stage uses the existing restricted metatable model. Future work can extend the constructor grammar to interleaved implicit and explicit keys. Recreate local headless source kits after these engine module changes.
