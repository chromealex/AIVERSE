# Headless project veto hooks

Registration `0b9cade2ab`, tests `f64b04385c`, base `a62d917969`.
Run `python3 -B tests/tools/fledge_project_veto.py "$native" "$runner" --repeat 5`
with two fixed-point executables and the designated temporary build directory.

The scenarios use temporary copies of triggerlab. The reference is
`engine/game/ScriptEngine.cpp` (hookAllows, beforeDamage and allowCommand,
allowBuild, allowTrain and allowCast), plus gCast in `engine/game/ScriptApi.cpp`.
They extend the coverage of script_g12_events_and_hooks in
`tests/tests_script_commands.cpp` to actual bot commands and archive exchange.

- Bots issue rally orders, train peasants and order barracks. The first player
  vetoes rally silently. The second returns false and a reason. Only the first
  player refuses training and construction. The script logs the precise message
  text, recipient and reusable index before and after restoring. The two build
  commands arrive at ticks 103 and 107, so this test runs for six game seconds.
- A footman with a point warp ability receives two orders through game.cast.
  can_cast rejects the first at tick 1 and permits the second at tick 26.
  The log distinguishes the reason from the actual ability event.
- before_damage sees the amounts after armor. A fixed return value changes
  8 to 2.5. A negative integer changes 18 to 0 and still emits the damage event.

Both runs used the same C++ Release reference, seed 1 and workers 0. Checks
passed for full script logs, six checkpoints, byte-identical saves and AI files,
mutual loads at tick 20, and both replay directions. The eleven existing cases
in project hooks, state and timers also passed with their original durations.

| Script | Final checksum at 120 ticks | Commands | Wall ms, A / B | Simulation ms, A / B |
| --- | --- | --- | --- | --- |
| orders.lua | effe5c4297976081 | 26 | 130.73 / 131.81 | 112 / 113 |
| cast.lua | 076a325980551765 | 18 | 140.61 / 139.42 | 122 / 120 |
| damage.lua | 6a7a927c38fb7e71 | 18 | 158.00 / 167.63 | 116 / 115 |

Timing used five alternating pairs of 60 game seconds after one warmup pair.
Both columns are native. Use the integrated standalone runner as the second
argument for the Fledge comparison.
