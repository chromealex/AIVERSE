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

## Global handler order and live events

Plan `705960c393`, tests `fcc4994d53`. The same command now checks four scripts
and all script log lines, including the suffix after loading the tick 20 save.

- ScriptEngine.cpp registers global on_start and on_tick after explicit handlers
  even if the global functions appear first in the source. Every half-second
  callback runs before both tick handlers at ticks 10, 20, 30, 40 and 50.
- Two footmen spawn at ticks 0 and 23 in triggerlab's ford. The first is already
  inside on restore. The next area scan at tick 25 reports only the second,
  after a hit from the map's ford-in trigger. The test also checks the source
  and amount of explicit damage at tick 31 and unit_died at tick 39 following
  the kill at tick 38. The log checks actual handles, owners and positions.

Both C++ Release runs passed the complete four-script suite including saves,
AI sidecars, logs and cross-playback. With the same timing parameters as above,
the two new cases each produced 16 commands over the 60-tick correctness run.

| Script | Final checksum | Wall ms, A / B | Simulation ms, A / B |
| --- | --- | --- | --- |
| globals.lua | eed3a1312532eb40 | 128.98 / 128.73 | 111 / 111 |
| events.lua | 3e42a053b07d604f | 131.60 / 133.09 | 114 / 115 |

Both columns use the native reference pending standalone integration.
