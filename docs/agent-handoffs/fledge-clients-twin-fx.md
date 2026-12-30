# Mixed Lua fx arithmetic in scoped Income

Implementation c58117a963.

Base `24877777ab`. The last branch measurement before the fix was 31.3% switched and 57.5% written. Ready stays unchanged.

The compiled headless scoped case in `tests/tools/fledge_headless_income.py` reported `tick: integer expected`. The original Income source obtains amount from fx.raw. Its scoped helper evaluates amount times an integer before creating the closure. The importer called the integer operator path with an fx operand and failed before the closure was captured.

Compared `argFx`, `fxPair` and the arithmetic and comparison methods in `engine/game/Script.cpp`, command coordinates in `engine/game/NativeLua.cpp`, resource grants in `engine/game/ScriptApi.cpp` and simulation arithmetic in `engine/core/Fixed.h` and `Fixed.cpp`. The changes in `engine/fledge/game/twin_tick.fdg` store the simulation value bits for fx and use the shared num operators. This preserves double precision in float and Q16 arithmetic in deterministic mode. Lua equality between integer and userdata remains false. Integer operand bounds and zero divisors are checked. Float modulo uses fmod with the sign adjustment from fxMod. `twin_api.fdg` accepts a simulation amount for game.give and keeps its existing Q16 entry point. `lua_tokens.fdg` and `twin_syntax.fdg` admit division with an fx operand while retaining the rejection of plain floating arithmetic.

The pinned compiler accepted `game/twin_tick.fdg`. The interpreter passed `tests/fledge/modules/twin_fx_test.fdg` 4/4 in fixed and 4/4 in float. It reads the original Income twin, applies the scoped payout edit and compares match checksums with the original on ticks 0, 1, 19, 20, 40 and 41. Other cases cover mixed operand orders, division, floor division, modulo, numeric errors and an unrounded payment of one third.

Fixed regressions passed 89/89, including shared Lua tokenization, the resource API, command hooks, the original Income twin and Pulse edits.

An isolated C++ probe linked the bundled Lua 5.4.7 with `Fixed.cpp` and the original fx method bodies extracted from `Script.cpp`. Both numeric modes passed the scoped payout and arithmetic checks with LuaCtx.noFloats set to 1. The probe supplied a two-player roster and a payment accumulator. The full headless executable comparison is a separate integration check. The Python driver is unchanged.

This stage covers arithmetic and comparisons on fx values. Callable fx constructors, the remaining numeric library and fx string concatenation still need importer support.
