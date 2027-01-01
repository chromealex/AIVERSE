# Multiple assignment and return in imported native twins

Implementation e6468242d2.

Base `8909504bb1`. The last branch measurement before this stage was 31.3% switched and 57.5% written. Ready stays unchanged.

Compared `adjust_assign` and `restassign` in `third_party/lua/lparser.c` with the hook result counts in `engine/game/NativeLua.cpp`. Tick and command ignore their results. Native script_command and filter_command use one result with opposite defaults for nil. The binding `gGive` in `engine/game/ScriptApi.cpp` returns no Lua values.

`engine/fledge/game/twin_syntax.fdg` and `engine/fledge/game/twin_tick.fdg` now expand the last bare helper call in a return, assignment, argument list or integer list constructor. Parentheses force a single value. Local declarations evaluate the right side before adding names. Missing values become nil. Excess expressions still run. Indexed destinations are captured before the right side and stores proceed from right to left, including writes through state proxies. Nested calls restore the enclosing result list. Calls and assignments still spend the hook instruction budget.

The pinned interpreter passed `tests/fledge/modules/twin_multiple_test.fdg` 7/7 in fixed and 7/7 in float, including a real match where a helper supplies all arguments to game.give and gold increases from 17 to 19. Six corresponding Lua snippets passed in a temporary build of the bundled Lua 5.4.7 with LuaCtx.noFloats set to 1. This isolated reference used a metatable for rejected state writes and a Lua function for game.give. No engine application was built.

Before adding the final key-length and resource checks, 53/53 fixed regression cases passed across constants, file helpers, functions, syntax, integer hooks, ticks, ipairs, commands and computed keys. The old negative cases in `twin_syntax_test.fdg` and `twin_functions_test.fdg` now reject malformed return lists. The strict single-tick parser still rejects parallel declarations. The pinned compiler accepted `game/twin_tick.fdg` during development.

File-level constants still require one declaration per statement. A next step is to evaluate groups of immutable initializers in the previous lexical scope before exposing the new names. Varargs and general Lua tables remain unsupported.
