# Composed project rules in headless and network matches

Implementation 0a42b124b2.

The wizard appends meta_bonus to the project and tutorial to the map.
Compared wizard_meta.fdg, wizard_tutorial.fdg, the installed kit and
Script.cpp. Preserve deduplication and order, validate both checkout
line endings of each shipped script and accept only data returned by
the wizard parser. Do not execute arbitrary Lua. Project-specific
bindings still take precedence. Battle, server, headless and playtest
use the same factory and create fresh state on replay.

Checked with the pinned compiler. wizard_binding 2/2, existing binding
and map checks 3/3, and project checks 5/5 passed in fixed and float.
The installed-kit test combined extraction, bonus, tutorial and both
line endings. A separate deterministic build passed the native comparison
in tests/tools/fledge_wizard_binding.py --compare with 60 ticks each,
identical saves, bot sidecars, logs, reciprocal replay and resume.
The bonus case ended at 89dd69f1622dbc8d, the tutorial at 9473e78176372aa2.
Compared the benchmark to native Lua at seed 1 for 20 ticks. All seven
n100 maps and n1000_near agreed. No 5000-unit or long benchmark claim.

Next check additional generated tutorials, map-specific scripts and
custom native projects. Retain the native runner for unsupported projects.
