# Lua literals in imported headless hooks

Implementation 5e5868ce10.

Compared third_party/lua/llex.c read_string and read_long_string, the
decimal and hexadecimal readers and lobject.c luaO_utf8esc. The shared
scanner decodes quoted and long literals into one token, preserves raw
bytes, folds paired newlines, skips the first long-string newline and
matches comment delimiters by level. The multi-hook path accepts Lua
escapes including the extended 31-bit UTF-8 form. The older tick-only
validation keeps its stricter grammar. Bounds on input length, tokens
and tree depth remain.

Tests in tests/fledge/modules/lua_tokens_test.fdg include embedded zero,
UTF-8, nested delimiter levels, malformed literals and a hook writing
decoded state keys. The interpreter passed the test file and imported
tests (153 total) in both numeric modes. The separate module runner
passed lua_tokens, twin_loops and twin_syntax.

The new tests/tools/fledge_headless_income.py runs the original Lua file
twice and an edited hook with escaped strings, a long comment and both
conditional loops. Native Income.cpp and the bundled Lua agreed for 42
uncapped steps, diverged on step 21 with storage seven and diverged at
step 1 for the intentional change to the amount field (327680 vs 327681).
Progress before the stage was 31.3% switched and 57.5% written.

Rebuilt standalone deterministic headless. Both compiled programs
returned identical decoded reports in all three cases. CTest AUTO,
defaults and Gather Lab passed. Next check integer arithmetic and
bit operations in the hook evaluator.
