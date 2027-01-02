# Conditional loops in imported native twins

Implementation 5e5868ce10.

Base `865a0a4798`. Last full branch measurement before the stage was 31.3% switched and 57.5% written. This stage leaves the Ready list unchanged.

`engine/game/NativeLua.cpp` uses the ordinary simulation script loader. Compared the loop rules with `whilestat`, `repeatstat` and `breakstat` in the bundled `third_party/lua/lparser.c`. The old instruction guard is `countHook` in `engine/game/Script.cpp`.

`engine/fledge/game/twin_syntax.fdg` accepts `while … do … end` and `repeat … until` in the multi-hook grammar. A repeat condition is the final statement in its body's scope. This exposes locals declared in that iteration and skips the condition after a break or return. `engine/fledge/game/twin_tick.fdg` checks the while condition before the body, cleans up each iteration's locals and propagates returns across nested loops. A break exits only its nearest loop. Even empty bodies spend the shared hook budget. Fledge counts operations on the imported tree, so the exact instruction count differs from Lua bytecode.

The staged interpreter on the build volume included the shared `game/lua_tokens.fdg` scanner. `tests/fledge/modules/twin_loops_test.fdg` passed 6/6 in fixed and 6/6 in float. The fixed regressions passed 6 range, 6 ipairs, 12 syntax and 5 tick tests. The loop tests exercise an intentionally small budget to stop four endless loops without a long run. They also cover invalid scope, malformed blocks and the unchanged strict tick grammar.

A temporary build of the bundled Lua 5.4.7 with `LuaCtx.noFloats=1` passed 5/5 reference checks from the same four multi-line hook sources and the bare-return case. It used plain local tables for the hook arguments. The full engine and applications were not built. The next integration check can run a project twin that uses these loops through the native and Fledge headless runners.

Integration then ran the edited Income hook in both compiled programs.
The repeat condition read its local, and the while loop broke at one.
Both reported the same change to the amount field on the first step.
