# Integer loops in native twins

Implementation 9988c29b9c.

Base `4b164a00dc`. Last full branch measurement before the stage was 31.3% switched and 57.5% written. This stage leaves the Ready list unchanged.

`engine/game/NativeLua.cpp` uses `loadChunk` to install Lua hooks. The reference for the loop itself is Nemi's bundled Lua 5.4.7. Compared `fornum`, `forbody` and `breakstat` in `third_party/lua/lparser.c` with `forprep` and `OP_FORLOOP` in `third_party/lua/lvm.c`.

The multi-hook grammar in `engine/fledge/game/twin_syntax.fdg` accepts integer `for` loops with an optional step. Bounds are evaluated once in the surrounding scope. `engine/fledge/game/twin_tick.fdg` gives the body a fresh visible variable and keeps the internal index independent. Both directions include reachable endpoints. A zero step fails even for an empty range. An overflow beyond either signed boundary stops the loop. Each iteration uses the instruction budget. A `break` ends only its enclosing numeric or `ipairs` loop, while `return` ends the hook.

Checks for `tests/fledge/modules/twin_ranges_test.fdg` passed 6/6 in fixed and 6/6 in float. Fixed regression checks passed 35/35 across ipairs, syntax, tick, computed keys, local copies and commands. An isolated build of the bundled Lua on `$BUILD_VOLUME` with `LuaCtx.noFloats=1` passed 5/5 reference checks. It ran the four multiline hook sources from the Fledge tests against plain Lua tables, covering independent control variables, command reversal, nested exits and signed boundary cases. The fifth check matched the zero-step error.

The grammar still supports integer loop controls only. It preserves the strict legacy single-tick parser. No application was built or switched in this stage. Full native host parity remains a separate integration check.
