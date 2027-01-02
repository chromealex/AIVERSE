# Decimal text and concatenation in native twins

Implementation f8383779ee.

Base `0518516ddd`. The last branch measurement before the stage was 31.3% switched and 57.5% written. Ready stays unchanged.

Compared `fxText`, `fxToString`, `fxConcat` and the sandbox's `safe_tostring` in `engine/game/Script.cpp`. The precedence table in `third_party/lua/lparser.c` makes concatenation right associative, below addition and above shifts. The lexer in `engine/fledge/game/lua_tokens.fdg` distinguishes two contiguous dots from the variadic token. The strict importer keeps its former grammar.

`engine/fledge/game/twin_tick.fdg` formats the unsigned magnitude of q16(v) to four decimal places, carries into the integer part and removes trailing zeros. Rounded zero has no sign. Both numeric modes use the Q16 conversion, including float saturation. The sandbox prints type names for tables and functions. With a fixed operand, the concatenation metamethod also formats booleans as their type name. A local function can shadow tostring. File expressions permit only the unshadowed sandbox conversion.

`engine/game/NativeLua.cpp` gives the Lua VM a 64 MiB limit. Fledge checks cumulative bytes of concatenation results before allocation. The per-call allowance excludes bytes charged during file initialization. This conservative guard prevents exponential growth. It does not model Lua's garbage collector or total VM memory. An invocation that repeatedly discards temporary strings may reach the guard sooner.

The pinned compiler accepted `game/twin_tick.fdg`. The interpreter passed `tests/fledge/modules/twin_text_test.fdg` 5/5 in fixed and 5/5 in float. A temporary C++ probe used the original string and fx functions from `Script.cpp`, the sandbox wrapper, `Fixed.cpp` and Lua 5.4.7. In each mode three execution scenarios passed, three invalid joins failed at runtime and four malformed chunks failed to parse as expected. The reduced memory allowance test runs only on Fledge. No full application was built.

The existing fixed twin suites passed 90/90, including fx, declarations, scopes, rules for calls and assignments, loops, integers, commands and dynamic state keys. A duplicate unreachable conversion check found during diff review was removed and the module passed the compiler check again.

String library functions, empty statements and first-class fx method references remain outside this stage.
