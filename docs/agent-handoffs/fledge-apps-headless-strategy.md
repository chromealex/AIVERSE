# Strategy demo cross-runner checks

Implementation 9c75581b79.

Based on tests/libraries/strategy_native.py and the project registration in
examples/native/strategy. Install strategy_demo version 4 in skirmish with
command 32768 and rate 1. The native runner produced 7b44b8fb7e67385f at
the five-second save and 4897042b5c5d3b07 after twelve seconds at seed 3.
tests/tools/fledge_headless_strategy.py pins the full native log digest
and verifies save continuation and 18 commands at 12 replay checkpoints.
This case passed on the C++ reference.

Rebuilt the deterministic arm64 CMake target with the final rate,
authorization and transactional card checks from c1f4242c18. Confirmed
the generated installer calls the revised rate reader. Both registered
tests (strategy and Income) passed. The two-runner driver repeated seed
3 on the Fledge binary and ran fledge_headless_interop.compare at seed
7 against the native reference. Both replay directions passed 300 ticks,
22 commands and 15 checkpoints, with final sum 297f5c122bf2d30c.
The comparison also checked the save, AI sidecar and replay prefix bytes,
cross-loads, and 40 steps of restore verification with shared snapshots.

Progress after the strategy port was 31.3% switched and 57.5% written,
256858 ready lines. The installer remains explicit. The separate
admission and session probes still need their own ports.
