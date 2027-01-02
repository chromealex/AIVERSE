# Local functions in imported native hooks

Implementation 3619a26c14.

Base `2ba25e7780`. Last full branch measurement before the stage was 31.3% switched and 57.5% written. This stage leaves the Ready list unchanged.

`engine/game/NativeLua.cpp` uses the ordinary Lua loader. Compared declarations with `localfunc`, `body` and `parlist` in the bundled `third_party/lua/lparser.c` and argument adjustment with `luaD_precall` in `third_party/lua/ldo.c`.

`engine/fledge/game/twin_syntax.fdg` accepts named local function declarations inside imported hooks. The function can refer to itself. An enclosing loop cannot be broken from inside a function. Calls resolve through lexical bindings during preparation. No ambient Lua or host function is looked up.

`engine/fledge/game/twin_tick.fdg` retains lexical cells in a per-invocation closure table. Local function values refer to that table by index. This permits recursion and closures returned by other helpers while keeping captured variables outside the persisted state. Calls evaluate extra arguments, fill missing parameters with nil and restore the caller's frame and answer on return or error. A helper returning no value produces nil. Frame slots and evaluation consume the same hook budget. A separate cap of 24 active helper calls applies even to tail calls.

The imported subset still excludes file-level helpers, multiple results, variadic parameters and anonymous functions. The existing reserved names and strict tick grammar remain in force. The next step is to check file-level declarations against the frozen environment before widening the grammar.

The pinned interpreter on the build volume passed 7/7 in fixed and 7/7 in float in `tests/fledge/modules/twin_functions_test.fdg`. An isolated build of the bundled Lua 5.4.7 with `LuaCtx.noFloats=1` passed five checks from the same hook sources. They cover recursion, lexical shadows, independent returned closures, argument evaluation, table parameters and hook return values. The depth refusal is specific to the bounded importer. No application or full engine was built.

Fixed-mode regressions passed 51/51 across conditional loops, ranges, ipairs, syntax, ticks, integer operations, commands, state keys and array copies. The initial `twin` filter matched no tests in `twin_integer_test.fdg` (FDG0031). Rerunning that module with `integer hooks` passed all four checks included in the total.
