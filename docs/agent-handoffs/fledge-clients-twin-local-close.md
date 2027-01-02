# NativeLua local cleanup

Base `e4c58bf278`. Implementation `7faed27e5a`. Last reading before integration was 31.3% switched and 58.4% written. No files move to Ready.

## Comparison

NativeLua.cpp opens the simulation environment with the sandbox in Script.cpp. In third_party/lua/lparser.c, localstat allows one to-be-closed variable per local list, and check_readonly rejects later writes even inside a closure. lfunc.c checks closability when binding a value, skips nil and false and unwinds the guards in reverse, forwarding any newer error to older guards.

In engine/fledge/game, twin_syntax.fdg accepts the close attribute in extended hooks. twin_tick.fdg marks blocks with closing declarations during binding. Only these blocks perform protected cleanup. They share the method lookup and invocation in twin_pairs.fdg with generic for. The scope includes the repeat condition. Return values survive successful cleanup. Scalar file initializers support nil and false and reject non-closable values. The previous negative in twin_scope_test.fdg now checks a write to an immutable guard.

## Evidence

Ran the existing C++ Income executable on the fixture from tests/fledge/modules/twin_loop_fixture.fdg and the five named sources in twin_local_close_test.fdg with --lua-twin-parity --require-twins --quiet --seed 37 --twin-ticks 5. GOOD exited 0 with seven lines covering do, break, multiple assignment, nested returns and repeat. BAD exited 1 with the body error at line 10 and the replacement close error at line 6 passed to the outer guard. INVALID reported the unclosable local thing on line 4. WRITE and TWO failed admission at line 3. Three further C++ checks confirmed the exact diagnostics for a numeric file guard, a parallel reassignment and duplicate file guards. Fledge reproduced all eight cases and checked interleaved iterator cleanup across two ticks.

Pinned Fledge 1.0.0 (7e23e18aa9) passed 83/83 fixed and 83/83 float in the previous twin_loop_close regression plus twin_local_close. Manifest JSON, privacy and diff checks passed. No generated sources, binaries or C++ changed.

The file initializer importer remains limited to supported pure declarations. It cannot run arbitrary table construction with user code at file scope. Hook cleanup supports ordinary string errors and function-valued methods within the existing instruction and call depth limits. Next verify compiled headless during integration and regenerate affected kits.
