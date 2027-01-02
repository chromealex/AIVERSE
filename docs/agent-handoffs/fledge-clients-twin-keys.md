# NativeLua state keys

Implementation 8ed094d70b.

Base `acf0a4eae5`. Last full branch measurement before this stage was 31.3% switched and 57.4% written. This stage leaves the Ready list unchanged.

Compared `keyArg`, `valuesIndex`, `valuesNewIndex`, `arraysIndex` and `arraysNewIndex` in `engine/game/NativeLua.cpp` with the multi-hook importer. In `engine/fledge/game/twin_syntax.fdg`, bracket keys can now use a hook expression such as a script order ID or a local variable. Valid literals still use direct names. The strict single-tick parser retains its original subset.

In `engine/fledge/game/twin_tick.fdg`, values and arrays remain separate even under the same key. Computed keys must be strings of 1 through 128 bytes. On writes the expression for the key runs first, the right side runs next and the state proxy checks the key before mutation. The scalar diagnostic for a non-integer includes the resolved key and the original suggestion to use `fx.rawof`.

The pinned interpreter passed 5/5 in `tests/fledge/modules/twin_keys_test.fdg` in each of fixed and float modes. It checks IDs, alias snapshots, erasure, byte boundaries, diagnostics, evaluation order, local scope and depth limits. The fixed regression suites passed 12/12 for syntax, 4/4 for local copies, 3/3 for commands and 5/5 for tick. The comparison used the C++ source. A native run using the same scripted order sequence remains for integration. Arbitrary Lua expressions outside the imported grammar are still unsupported.
