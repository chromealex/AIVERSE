# Project Lua timers and named triggers

Registration `34b53d2fda`, tests `8052b4d51d`, based on `0794cdb93d`.
Run `python3 -B tests/tools/fledge_project_timers.py "$native" "$runner" --repeat 5`
with two fixed-point headless executables and the designated temporary build directory.

- In `engine/game/ScriptEngine.cpp`, lAfter sets a one-tick minimum, serializes arguments
  immediately and inserts by deadline and sequence. The test mutates each table after
  scheduling. It expects the earlier values and the exact fixed-point ratio. Missing
  and nil arguments reach the callback as nil. At tick 40 the earlier false argument
  precedes the table scheduled from the tick 20 callback. Both precede every.
- The second fixture uses callCondition and callAction. A named condition denies the
  start event and permits a time event at tick 40. Only the latter reaches the action.
  The log checks the tick, trigger ID and custom argument passed through ctx.args.

The shared project hook harness now accepts a project preparation function.
On two invocations of the same C++ Release reference, both cases produced 16 commands
and three checkpoints over 60 ticks. The script logs matched before and after the
tick 20 save. Checkpoint logs, save files and AI sidecars matched byte for byte.
Both runners loaded and replayed the other runner's files. All four earlier hook
cases and all three state cases also passed.

| Script | Final checksum | Wall ms, A / B | Simulation ms, A / B |
| --- | --- | --- | --- |
| timers.lua | f7a1f972b8b8667d | 130.22 / 128.56 | 110 / 111 |
| named.lua | a66267ae28e95a50 | 128.02 / 129.84 | 110 / 112 |

Times are medians of five alternating pairs of 60 game seconds after one warmup
pair, with seed 1 and workers 0. Both columns are native. Run the same command with
the integrated Fledge binary in the second position to verify standalone parity.
