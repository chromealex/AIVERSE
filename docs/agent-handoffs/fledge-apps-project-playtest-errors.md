# Playtest script errors after log eviction

Registration `af8c91dc6c`, tests `eb81b4639c`, base `8ab01e5555`.
Run `python3 -B tests/tools/fledge_project_playtest_errors.py "$native" "$runner" --repeat 11`
with two fixed-point executables and the designated temporary build directory.

In engine/game/ScriptEngine.cpp, logLine removes the oldest entry when there
are already more than 500 entries. Its cumulative error count survives eviction.
In engine/game/PlaytestHost.cpp the observer compares this count after each
step. On an increase it searches the current tail from newest to oldest and
uses the generic detail "script error" when no error remains there.

The tests use triggerlab with two separate failing tick handlers. Each process
runs with seed 1, workers 0, --playtest and --no-frames. The first fault occurs
at tick 0. Both cases write 502 normal entries before the second fault.

- stream.lua writes once on each of ticks 1 through 502. The report retains
  two full diagnostics at observation ticks 1 and 504.
- burst.lua writes every entry in tick 0 after the first handler fails. The
  report uses generic text at tick 1 and the full second diagnostic at tick 2.

Both native runs passed the complete 504-line script log, status 1, error
classification, two failing script incidents, non-failing timeout, empty
frames, deterministic checksum and reciprocal replay checks.

| Script | Ticks | Commands | Checksum | Wall ms, A / B |
| --- | --- | --- | --- | --- |
| stream.lua | 520 | 26 | 784b9a71b599c12c | 90.90 / 91.40 |
| burst.lua | 40 | 16 | 42511e687e4e41f6 | 28.79 / 29.08 |

The playtest CLI does not emit sim timing. Wall medians cover the process and
its files, excluding the separate replay check. The initial five-pair stream
sample varied from 90.04 to 136.01 ms between columns. The table uses eleven
alternating pairs after a warmup. Both columns use the C++ Release reference
pending comparison with the integrated Fledge binary.
