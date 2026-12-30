# Compiled Income fx methods
Apps, claude/project-thread-85kgdi.
Implementation bb95350309.


The added payout in tests/tools/fledge_headless_income.py checks a decimal
half against fx.new(1,2), uses the fx table and chained userdata methods
to compute one and interpolates between payments one below and one above
the original. These are the simulation methods registered by Script.cpp.

Original native x86_64 Income with Lua and rebuilt x86_64 and arm64
standalone executables agreed. Uncapped reports matched for 42 ticks.
Capped storage retained the documented first difference on tick 21.
Edited sources, reset, payload and duplicate selection checks passed.
The deterministic fixtures ran here. No compiled float Income comparison.
