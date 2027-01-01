# Functions shared across native twin hooks

Implementation b4b587d8a5.

Base `df79e1958f`. Last full branch measurement before the stage was 31.3% switched and 57.5% written. This stage leaves the Ready list unchanged.

Compared file loading, registration and frozen globals in `engine/game/NativeLua.cpp` with declaration order and lexical scope in the bundled Lua 5.4.7. Only the four hook names enter dispatch. The importer refuses the eight removed global hooks. A file-local helper is visible to itself and later declarations. Global helpers can be defined after a hook that calls them.

`engine/fledge/game/twin_syntax.fdg` parses named file helpers and retains their positions relative to the hooks. `engine/fledge/game/twin_tick.fdg` binds helpers independently of hook locals and checks that state and command accesses use the matching argument. A helper can read command arrays and replace whole state rows. The caller's hook parameters remain unavailable to helpers unless passed explicitly. Closure storage belongs to one invocation and shares the existing call depth and instruction budget.

The importer deliberately accepts declarations only at the top level, rejects duplicate helper names and refuses assignment to a helper name. The original host can execute a broader top-level chunk. Top-level constants, anonymous functions, variadic parameters and multiple results remain outside this subset. The next step is to admit immutable file constants without retaining mutable state across hook invocations.

The three repository twins have no file helpers. `tests/fledge/modules/twin_file_test.fdg` extracts helpers from both original Pulse scripts and the income payout in memory, maintaining the originals as controls. Pulse compares values through tick 21. Income compares match checksums at ticks 0, 1, 19 and 20. The other cases exercise shared state and command parameters, forward calls, recursion, lexical shadows and refusal paths.

A temporary build of the bundled Lua 5.4.7 with `LuaCtx.noFloats=1` passed five reference checks. Two used the multi-line helper sources directly and three used the extracted helpers with a small deterministic table API for the fixture ticks and raw grants. No full engine or application was built.

The staged Fledge interpreter on the build volume passed 5/5 in fixed and 5/5 in float. Fixed regression checks passed 42/42 across local functions, syntax, ticks, ipairs, command dispatch, computed keys and array copies. `fledge check game/twin_tick.fdg` also passed.
