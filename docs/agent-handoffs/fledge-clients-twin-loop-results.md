# NativeLua generic for results

Base `5d8cc505a4`. Implementation `ec0ae8a1fa`. Last reading before integration was 31.3% switched and 58.4% written. No files move to Ready.

## Comparison

The simulation VM opened by `engine/game/NativeLua.cpp` uses Lua 5.4. In `third_party/lua/lparser.c` forlist reserves four hidden variables and accepts a list of visible names. OP_TFORCALL in lvm.c requests one result per name. OP_TFORLOOP tests only the first result for nil and copies it into hidden control before running the body.

In `engine/fledge/game`, twin_syntax.fdg accepts additional names, twin_tick.fdg resolves the input expressions before introducing all names, and twin_pairs.fdg binds new locals in order, charges for the extra slots, fills short rows with nil and discards surplus results. One and two variable direct pairs and ipairs keep their specialized loops. Wider calls use the generic iterator path. Earlier closures retain their own iteration's bindings.

## Checks

Ran the existing C++ Income executable on GOOD and BAD from `tests/fledge/modules/twin_loop_results_test.fdg` using the rules and map now shared in twin_loop_fixture.fdg. Flags were --lua-twin-parity --require-twins --quiet --seed 37 --twin-ticks 5. Both returned firstDivergence -1. GOOD exited 0 with 11 log lines. The first custom row bound false, 31, nil, 33 and 34, dropping 35. The second row cleared the last three bindings. Reassigning the index left control unchanged. BAD exited 1 with one boolean argument diagnostic on line 4. Fledge matched both traces and checked independent captures, unbound names and scope exit.

Pinned Fledge 1.0.0 (7e23e18aa9) passed 75/75 fixed and 75/75 float in the twin subset from the iterator aliases handoff plus twin_loop_results. JSON, privacy and diff checks passed. No generated code or C++ changed.

The parser bounds this list at 196 names using Lua's MAXVARS less four hidden slots. It does not duplicate the compiler's full per-function register allocation or account for all surrounding locals in this bound. Closing iterators with __close remain unsupported. Next check compiled headless during integration and regenerate affected kits.
