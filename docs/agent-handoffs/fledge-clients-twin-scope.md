# Lexical blocks and local constants in native twin hooks

Implementation ba4c99bcb0.

Base `0490a195cb`. The last branch measurement before this stage was 31.3% switched and 57.5% written. Ready stays unchanged.

Compared `third_party/lua/lparser.c` (the TK_DO statement, block, getlocalattribute, localstat and check_readonly) with the load-before-install path in `engine/game/NativeLua.cpp`. Lua rejects assigning to a read-only binding before execution. This includes captured writes, parallel assignments and branches never reached at runtime. A const table binding still permits writes to its elements.

`engine/fledge/game/twin_syntax.fdg` accepts explicit blocks inside hooks and helpers. It shares the file constant attribute parser with local declarations and checks each name in a list. `engine/fledge/game/twin_tick.fdg` resolves immutable local bindings during preparation using the existing lexical environment. The interpreter reuses block execution for scope, closures, break and return. A function can retain a captured cell after leaving a block. Shadowing creates a separate cell.

The pinned compiler accepted `game/twin_tick.fdg`. The interpreter passed `tests/fledge/modules/twin_scope_test.fdg` 5/5 in fixed and 5/5 in float. A temporary build of the bundled Lua 5.4.7 with LuaCtx.noFloats set to 1 passed four execution checks and rejected the same ten invalid chunks. Tests for the strict importer, inaccessible locals and the unsupported close attribute ran separately in Fledge. No engine application was built.

Existing fixed suites passed 76/76 across loops, grouped declarations, varargs, assignments, file constants, file and local helpers, syntax, integer hooks, ticks, ipairs, command hooks and state keys.

File-level `do` blocks, `<close>` and arbitrary global fallback remain outside this subset. The strict single-tick parser keeps its original grammar. A useful next step is to accept empty Lua statements and optional semicolons after returns in the extended importer.
