# Groups of immutable native twin constants

Implementation d8d3281d50.

Base `fdf0e00aaa`. The last branch measurement before this stage was 31.3% switched and 57.5% written. Ready stays unchanged.

Compared `third_party/lua/lparser.c` (localstat, getlocalattribute, adjust_assign and restassign) with the top-level restrictions in `engine/game/NativeLua.cpp`. Lua activates locals after evaluating the entire expression list. NativeLua evaluates the chunk before binding a world and hides the world APIs at this point.

`engine/fledge/game/twin_syntax.fdg` records a single initializer list on the first name and keeps an individual binding for each file constant. Local names can carry separate `<const>` attributes. `engine/fledge/game/twin_tick.fdg` evaluates all expressions against the previous constants before adding any values from the new group. Missing values become nil. Even discarded expressions run and can reject a chunk. A local list without an initializer starts entirely nil. File helpers and hooks keep their existing declaration order and global visibility.

The pinned compiler accepted `game/twin_tick.fdg`. The interpreter passed `tests/fledge/modules/twin_groups_test.fdg` 5/5 in fixed and 5/5 in float. A temporary build of the bundled Lua 5.4.7 with LuaCtx.noFloats set to 1 passed four execution checks and one rejection for integer division by zero in a discarded expression. The reference used identity functions for the raw Q16 round trip. No engine application was built.

Existing fixed suites passed 65/65 across varargs, multiple assignment, constants, file and local helpers, syntax, integer hooks, ticks, ipairs, command hooks and state keys.

The importer still limits initializers to pure scalar expressions. It rejects duplicate file bindings, unknown identifiers including same-group references to names with no prior binding, mutable tables and calls into arbitrary functions. Lua itself can read missing globals as nil. A next step is to support local `<const>` bindings inside hooks, with lexical assignment checks.
