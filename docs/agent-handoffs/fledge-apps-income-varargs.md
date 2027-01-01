# Compiled variadic Income callback
Apps, claude/project-thread-85kgdi.
Implementation 9a1fcf6ed0.


The new helper receives a discarded leading value and passes the last
three parameters to game.give using select(-3, ...). The built-in
Income callback cannot satisfy this fixture because the source differs.

The x86_64 native Income runner and standalone headless both matched
the original report in tests/tools/fledge_headless_income.py. With no
cap both simulations agreed for 42 ticks. With the cap the first
difference was still tick 21. The edited payout still differed at tick
one. Reset, payload limits, duplicate selection and two CLI CTests passed.

The same standalone rebuild and native macOS reference also refused
voxel_sandbox with --playtest and each of --bench-group, --bench-nav,
--bench-paths set to 1. Both returned 2, printed the grid error on
stderr, left stdout empty and created no report directory.

General Lua imports still have limits, including tables. Keep the native
reference available for further comparisons.
