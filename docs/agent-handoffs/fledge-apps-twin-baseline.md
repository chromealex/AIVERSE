# Twin parity without a matching source

Implementation 8b4a163c0e.

Base 91d0cceab5. Progress 31.3% switched, 56.0% written.
Compared apps/headless/main.cpp luaTwinParity and engine/livepatch/LuaTwinParity.h.
When all twins are missing, the native runner drives two unchanged games
and reports their actual ticks before failing the empty comparison.
game/headless_twins now uses two fresh matches, independent bot state,
setup and per-step state checksums and up to 32 ordered scalar differences.
A discovered Lua twin still needs both runtimes. Keep the native path
for this case and for arbitrary Lua and NativeStore arrays.

headless_twins_test passed 3/3 fixed and float in the interpreter.
Covered zero and three ticks, initial divergence, missing income and
the difference cap. The income fixture initially used the wrong shape
for resources and now uses the stock dictionary. The existing refusal
test in headless_rules_test passed 1/1 in each mode. Native CLI rerun
pending. Next exercise the common checksum project list.
