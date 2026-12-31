# Headless require inside active callbacks

Registration `3d4582b05f`, tests `004e17899f`, base `676382e5c4`.
Run `python3 -B tests/tools/fledge_project_late_require.py "$native" "$runner" --repeat 5`
with two fixed-point executables and the designated temporary build directory.

The C++ reference is sbRequire in engine/game/Script.cpp. The cases reuse
the project require and library fixtures with different entry points.

- Start loads lib.add for the first time and compares the function with its
  explicit path alias. Every reverses the lookup order and updates state.
- Tick loads the unchanged Lua Lab grid via the literal form without
  parentheses. The log checks alias identity, key conversion and cell centers.
- The module that registers a start handler loads at the top level and
  returns false. Both start and every look up this cached result. Its handler
  runs once, before the entry point's start handler.

Both C++ Release runs passed the complete script log, checkpoint and archive
comparisons, reciprocal loads at tick 20 and both replay directions. Each case
had 60 ticks, 16 commands and three checkpoints with seed 1 and workers 0.

| Script | Final checksum | Wall ms, A / B | Simulation ms, A / B |
| --- | --- | --- | --- |
| call.lua | 686defb553a2973c | 129.89 / 129.91 | 112 / 112 |
| cells.lua | 5f720032855d3bc0 | 130.78 / 130.64 | 112 / 113 |
| registered.lua | d7951e1453587580 | 130.44 / 130.57 | 112 / 112 |

Times are medians of five alternating pairs of 60 game seconds after one warmup
pair. Both columns use the native reference pending standalone integration.
