# Parse the legacy twin tick subset

Implementation 7c666dfe74.

Base `86f3fb2c41`. Last integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 56.0% written.

Compared the hook and key contracts in `engine/game/NativeLua.h` and
`engine/game/NativeLua.cpp`, the refusal cases in
`tests/livepatch/lua_twin.cpp`, and the three tracked twin sources.
`engine/fledge/game/twin_syntax.fdg` reads one complete
`function tick(s) ... end` into a block of Fledge nodes. It reads no
files itself. The caller must pass the selected source unchanged.

The subset includes single-line comments, decimal integers, short quoted
strings without escapes, scalar state keys up to 128 bytes, locals, if/else,
bare return, the exact players loop, comparisons, addition, subtraction,
multiplication and modulo. Calls and arities are limited to game.tick,
game.tick_rate, game.player_alive, game.give, twin.resource_name, fx.raw
and error. game.players is allowed only in the for header. State keys in
field and set nodes omit the s.v prefix. The parser rejects reserved
bindings, other hooks, trailing code, floats, long comments, unrecognized
operators and calls, even inside unreachable branches. Additional bounds
are 16 KiB of input, 1,024 tokens and a depth of 32 for both recursive
descent and the final tree, including left-associated operator chains.

Pinned `fledge check` passed on `tests/fledge/modules/twin_syntax_test.fdg`.
`fledge test --interpret --filter "twin syntax"` passed 5/5 fixed and
5/5 float. Tests read `examples/native/income/income.twin.lua` and both
`tests/livepatch/twins/pulse{,_v2}.twin.lua` files, check the tree shape
and reject malformed or excessive inputs. No build or native comparison
was run here. Parsing by itself establishes no Lua parity. Next validate
local references and bound execution in the evaluator, then compare
actual use of the imported hooks against the native reference fixtures.
