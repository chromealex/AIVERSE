# NativeLua generic for cleanup

Base `8e0c2ebc19`. Implementation `9d5466d5fe`. Last reading before integration was 31.3% switched and 58.4% written. No files move to Ready.

## Comparison

The simulation VM in engine/game/NativeLua.cpp uses sbSetMetatable from engine/game/Script.cpp. Its restrictions on __gc and __mode remain in effect. The embedded Lua code in third_party/lua/lfunc.c (luaF_newtbcupval, checkclosemth and prepcallclosemth) permits false and nil, checks a raw __close method on entry and looks it up again at exit. The method receives its object and either nil or the error object.

In engine/fledge/game, twin_base.fdg allows function-valued __close. twin_pairs.fdg validates the fourth generic iterator result before stepping. It invokes cleanup once after exhaustion, break, return or an ordinary script error. Cleanup retains pending return values and an error in the closer replaces the prior error for outer scopes. twin_tick.fdg shares location formatting with the final hook diagnostic. Direct built-in loops stay on their specialized path.

## Checks

The existing C++ Income executable ran GOOD, BAD and INVALID in tests/fledge/modules/twin_loop_close_test.fdg with the map and rules in twin_loop_fixture.fdg and --lua-twin-parity --require-twins --quiet --seed 37 --twin-ticks 5. All reported firstDivergence -1. GOOD exited 0 with seven lines, including inner then outer close before return of 1 and 42. BAD exited 1 and passed the line 7 error to the closer before logging it at the hook boundary. INVALID exited 1 with a non-closable '(for state)' diagnostic at line 5 and no step output. Fledge matched all three traces. An additional Fledge test checks replacement of the method during iteration and replacement of a pending error by a failing closer.

Pinned Fledge 1.0.0 (7e23e18aa9) passed 78/78 fixed and 78/78 float in the previous twin_loop_results regression plus twin_loop_close. JSON, privacy and diff checks passed. No generated sources, C++ or binaries changed.

Only function-valued cleanup on supported tables and ordinary string errors are covered. Instruction and depth limits still apply during unwind. The distinct local <close> syntax and arbitrary error objects remain outside this stage. Next verify compiled headless at integration and regenerate affected kits.
