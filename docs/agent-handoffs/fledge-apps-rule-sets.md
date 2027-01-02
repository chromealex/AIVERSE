# Bind multiple scripted maps in one headless executable
Apps, claude/project-thread-85kgdi.
Implementation eb85b9d93c.


Compared Script.cpp scriptFiles, apps/headless/main.cpp and the state
layout in rule_scripts. A JSON index passed through NEMI_FLEDGE_RULES
selects a linked Fledge registration for each distinct ordered list.
All maps with scripts need an entry. Identical lists must share a port.
A generic binding and an existing single .fdg module still work.
Direct Binding constructors need the new alternatives field.

Built a deterministic macOS x86-64 AUTO target from the project in
tests/tools/fledge_headless_rule_sets.py. For seed 7 two reversed lists
and an unscripted map matched the original C++ for all 60 ticks at
the recorded checkpoints. Final checksums were c62fb70b59426314,
c1d8c463e6a10689 and 1632ef13df07a022. Replays and saves loaded in
both directions. Modified Lua source was refused. The first fixture
incorrectly used one handler to write the final value. C++ and Fledge
disagreed at tick 20 because disabled and inside slots are per handler.
Registering both original handlers fixed it. The initial save check also
omitted --map, which defaults to the first map even in the native runner.

All nine headless CTests in this configuration passed. Reran the
expanded data selection suite with conflicting and same-time index
changes. The single-module lab test, eight staging cases, two network
builder tests, headless_rules fixed and float, and module_tests for
headless_rules, native_probe, battle_bindings, server_data, native_relink
and headless_generation_guard passed. On both native and built executables
the five unknown-module generation cases preserved the prior map file.
No live network comparison for indexed registrations in this stage.
Next exercise multiple rule sets on a real host and peer.
