# Scoped payments through native and standalone runners
Apps, claude/project-thread-85kgdi.
Implementation 8c1354e2e8.


The scoped callback in tests/tools/fledge_headless_income.py groups
immutable file constants, shadows a fixed-point payment inside a block
and calls a retained local function after leaving it.

The original C++ and Lua executable accepted it. The standalone runner
first failed on tick 1 with "integer expected" because the payment was
fx.raw. After c58117a963, both x86_64 executables matched the original
Income report through 42 ticks uncapped and to the documented tick 21
difference with capped storage. Both CLI CTests and the full set of 12
registered headless checks passed in the rebuilt deterministic tree.

Also exercised generated playtest files from 62dbf713ad with a two-player
field, seed 7, a recording outside the project and two seconds of play.
Both binaries wrote maps/base.json for the generation template and
../copy.rpl.map.json for the run, with 54 lines in the run and 46 in
the summary. No claim of byte-identical timing or run metadata.
