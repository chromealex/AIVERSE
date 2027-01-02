# The checksum lab in the standard runner

Implementation ab63efdc4f.

Base 80273f8126. Progress 31.3% switched, 56.0% written.
Moved the existing six-script comparison implementation into game/lab_rules.
The old comparison entry still forwards to register. game/headless_rules
requires exact order and pinned hashes for both checkout line endings of
all six scripts and two imports. Explicit project bindings retain priority.

headless_lab_test passed 2/2 fixed and 2/2 float in the interpreter.
Fixed seed 1 reached the native tick 20 checksum 9e9aa38ac4fd5023 from
tests/tools/fledge_headless_binding.py. Both modes encoded a replay and
played its commands. The first test incorrectly tried to drive bots on
a replay peer. Corrected it to feed the original record. Reordered scripts
and an edited dependency were rejected. Python --help accepted --builtin.
Added fledge_headless_builtin_lab for an unbound deterministic build.
CTest, native 200-tick check and the full 96 games remain to run.
