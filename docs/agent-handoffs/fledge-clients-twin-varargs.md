# Variable arguments in imported native twins

Implementation 807e213fd7.

Base `bd2d0c4e1e`. The last branch measurement before this stage was 31.3% switched and 57.5% written. Ready stays unchanged.

Compared `third_party/lua/llex.c` (TK_DOTS), `lparser.c` (parlist and simpleexp), `lbaselib.c` (luaB_select), `engine/game/Script.cpp` (the sandbox keeps select) and `engine/game/NativeLua.cpp` (the four hook calls provide exactly their named arguments).

`engine/fledge/game/lua_tokens.fdg` recognizes three contiguous dots in the extended mode. `engine/fledge/game/twin_syntax.fdg` accepts a final variadic parameter in local and file helpers or after all required hook parameters. Nested functions cannot read a caller's extra arguments. Parentheses force a single value.

`engine/fledge/game/twin_tick.fdg` keeps the argument tail per invocation and restores it on normal return and error. The last bare expression spreads the tail including nils. An empty tail provides no values. Both binding and expansion spend the script budget. A local binding can shadow the base select function. Count queries preserve trailing nils. Integer indexes can count from either end. Index zero and overly negative indexes raise script errors.

The pinned compiler accepted `game/twin_tick.fdg`. The interpreter passed `tests/fledge/modules/twin_varargs_test.fdg` 5/5 in fixed and 5/5 in float. A temporary build of the bundled Lua 5.4.7 with LuaCtx.noFloats set to 1 passed nine reference checks using the same three valid and six invalid chunks. The infinite loop was tested only under the Fledge instruction limit. No engine application was built.

Fixed regression checks passed 65/65 across shared Lua tokens, multiple assignment, constants, file and local helpers, syntax, integer hooks, ticks, ipairs, command hooks and state keys.

The importer still needs named state and command parameters at hook entry. Numeric strings as select indexes, arbitrary Lua tables and groups of file constants remain outside this stage. A next step is to support multiple declarations of immutable file constants.
