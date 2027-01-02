# Integer arithmetic for imported hooks

Implementation 571d77a797.

Compared third_party/lua/lparser.c priority, lobject.c l_str2int and
lvm.c luaV_idiv and luaV_shiftl with the operator and token paths
in game/lua_tokens, game/twin_syntax and game/twin_tick.

Multi-hook sources can now apply integer floor division, bitwise masks,
xor, complement and logical shifts. Negative counts switch directions,
counts of magnitude 64 or more produce zero, and division by negative
one wraps the signed minimum. Hexadecimal inputs accumulate modulo
the width of a Lua integer. Floating arithmetic remains outside this
integer-only import path. The earlier strict tick grammar is unchanged.

Four tests in tests/fledge/modules/twin_integer_test.fdg passed in each
numeric mode with the interpreter. The compiled original Income runner
passed the updated tests/tools/fledge_headless_income.py with explicit
checks for mixed precedence, negative division and signed shift edges.
Progress before this stage was 31.3% switched and 57.5% written.

Rebuilt the deterministic generic standalone runner. Income, the nine
RTS examples and the CLI CTests all passed. The two-runner Income test
returned the same decoded reports for both original cases and the
edited hook with the integer checks. Next extend the expression subset
only with new reference cases.
