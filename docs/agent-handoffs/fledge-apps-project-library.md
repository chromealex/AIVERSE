# Headless Lua library exports

Registration `55d59fba0f`, tests `660a1304df`, base `f249d691a9`.
Run `python3 -B tests/tools/fledge_project_library.py "$native" "$runner" --repeat 5`
with two fixed-point executables and the designated temporary build directory.

The triggerlab fixtures exercise the canonical module cache of sbRequire
in engine/game/Script.cpp. Each entry point uses one module.

- The table literal exports two local functions and a number. The dotted and
  explicit imports must share both the table and the key function. A second
  function returns two values after the tick 20 save boundary.
- The cells case copies tests/checksums/games/lua_lab/scripts/lib/grid.lua
  byte for byte. It checks alias identity, HALF and all six functions, including
  map bounds and squared distances 6.5 and 14.5 in fixed-point arithmetic.
- The health case copies util.lua from the same directory without changes.
  The two players have five units each. After 10 and 30 points of damage,
  most_damaged picks handle 5 and then 4 when handle 5 is excluded.

Both C++ Release runs passed the complete script log, checkpoint and archive
comparisons, reciprocal loads at tick 20 and both replay directions. Each case
had 60 ticks, 16 commands and three checkpoints with seed 1 and workers 0.

| Script | Final checksum | Wall ms, A / B | Simulation ms, A / B |
| --- | --- | --- | --- |
| export.lua | b1a98cc73785d7a4 | 166.71 / 128.94 | 110 / 111 |
| cells.lua | a2370e99bf13c9fc | 127.98 / 128.04 | 110 / 110 |
| health.lua | a3f914cf1bd3990c | 129.36 / 145.06 | 111 / 110 |

Times are medians of five alternating pairs of 60 game seconds after one warmup
pair. Both columns use the same native reference. Wall time varied between runs.
The next comparison uses the integrated Fledge binary as the second argument.
