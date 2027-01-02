# Headless project require

Registration `ae68d6b64b`, tests `c8ded939d0`, base `5b962c0033`.
Run `python3 -B tests/tools/fledge_project_require.py "$native" "$runner" --repeat 5`
with two fixed-point executables and the designated temporary build directory.

Each triggerlab copy declares one entry point and contains only the reachable
modules under scripts/lib. All imports are literal top-level local assignments.
Callbacks consume their lexical bindings. This scope leaves dynamic loading
inside a callback for a separate stage.

The C++ reference is requiredFiles and sbRequire in engine/game/Script.cpp.
Dotted names resolve to the same path as explicit script filenames. The nested
case loads outer, which loads leaf. Only leaf, outer and main start handlers run,
once each in that order. The second case verifies that nil becomes true and
false remains cached, including one registration per module. The third calls
the returned local function under both names across a save boundary.

Both C++ Release runs passed the complete script log, checkpoint and archive
comparisons, reciprocal loads at tick 20 and both replay directions. Each case
had 60 ticks, 16 commands and three checkpoints with seed 1 and workers 0.

| Script | Final checksum | Wall ms, A / B | Simulation ms, A / B |
| --- | --- | --- | --- |
| nested.lua | 1d2e6b624a895aec | 128.38 / 136.59 | 110 / 111 |
| values.lua | 2628218d84b1b5a0 | 128.22 / 129.01 | 110 / 111 |
| call.lua | 686defb553a2973c | 127.75 / 129.69 | 110 / 110 |

Times are medians of five alternating pairs of 60 game seconds after one warmup
pair. Both columns use the native reference pending standalone integration.
