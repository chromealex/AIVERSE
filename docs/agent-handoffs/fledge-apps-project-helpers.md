# Local functions in headless project scripts

Registration `cd593ccf14`, tests `f50efc3ba4`, based on `a0d7b8ef23`.
Run `python3 -B tests/tools/fledge_project_helpers.py "$native" "$runner" --repeat 5`
with two fixed-point executables and the designated temporary build directory.

- A recursive sum returns two values through a second local function. The caller
  assigns both to persistent state. The depth cycles from one to eight on long runs.
- A helper passes live nested tables from game.data and state to another function.
  Reads from the caller's existing reference must observe the changes.
- In ScriptEngine.cpp the timer looks up delayed by global name. Lua keeps its
  original local mark function, as does the first registered handler. A second
  handler uses the later declaration. At tick 20 the log must contain delayed 17,
  early 30 and late 120 in that order, including after loading the tick 20 save.

No script captures a file-level scalar. The shared project hook harness checked
the full script log, checkpoint bytes, save and AI files, reciprocal loads and
playback for each triggerlab copy. All three native comparisons passed at 60 ticks,
16 commands and three checkpoints, seed 1 and workers 0.

| Script | Final checksum | Wall ms, A / B | Simulation ms, A / B |
| --- | --- | --- | --- |
| recursive.lua | 0d190ace5153f990 | 125.77 / 125.45 | 108 / 108 |
| data.lua | 1cfd0f4b1d448da0 | 126.14 / 126.47 | 109 / 109 |
| shadow.lua | e0c075aec8b95c69 | 125.63 / 125.41 | 108 / 108 |

Both columns use the same C++ Release reference. Times are medians of five
alternating pairs of 60 game seconds after one warmup pair. The next comparison
uses the integrated Fledge binary as the second argument.
