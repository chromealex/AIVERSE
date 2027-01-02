# Iterator values and generic for in NativeLua hooks

Base `777965c583`. Implementation `77179d7fa1`. Last reading before integration was 31.3% switched and 58.4% written. No files move to Ready.

## Comparison

`engine/game/NativeLua.cpp` opens the simulation environment before processing the file. `engine/game/Script.cpp` aliases pairs to sorted_pairs, and sortedPairs returns a fresh closure, the table and nil. sortedPairsIter reads current values from the original table for keys captured at creation. Its return count at exhaustion is zero. In `third_party/lua/lbaselib.c`, luaB_ipairs supplies a shared function, the source and integer zero. ipairsaux returns one nil at exhaustion.

`engine/fledge/game/twin_syntax.fdg` parses the extended generic input list. The binder in twin_tick.fdg keeps existing specialized loops for unshadowed direct calls. Hook-local and file-local aliases use ordinary function values and the same argument expansion as other calls. twin_pairs.fdg stores only the sorted cursors in hook scratch and spends budget for snapshots and every generic iteration. The control value survives assignments to a visible loop variable. False is a valid key. A local number shadowing pairs now fails when called, covered in twin_iterators_test.fdg. The binding rejection in twin_pairs_test.fdg now exercises an undefined initializer.

## Evidence

The existing C++ Income executable ran the actual GOOD and BAD sources, map and rules in `tests/fledge/modules/twin_iterators_test.fdg` with --lua-twin-parity --require-twins --quiet --seed 37 --twin-ticks 5. Both returned firstDivergence -1. GOOD exited 0 with 13 lines, including a false key, deletion and insertion after snapshot, and both exhaustion counts. BAD exited 1 with one error on line 5 for a boolean passed to pairs. The Fledge tests check the same outputs, scope, early exit, cleanup and an endless false-valued callback.

Pinned Fledge 1.0.0 (7e23e18aa9) passed 73/73 fixed and 73/73 float with the twin filter across twin_iterators, twin_constructors, twin_array_copy, twin_bridge, twin_ieee_constants, twin_ieee, twin_map, twin_multiple, twin_varargs, twin_pairs, twin_ipairs, twin_base, twin_syntax, twin_keys and twin_scope. Manifest JSON, path scan and diff checks passed.

The importer still supports at most two visible loop variables. Generic closing values requiring __close are rejected. Numeric coercion and error strings for arbitrary invalid manual calls to ipairsaux remain outside these checks. Next compare the compiled host and regenerate any local kits after integration. No generated sources, C++ or binaries changed.
