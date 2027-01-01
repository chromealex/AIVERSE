# Offline command submission in headless replays

Branch `codex/nemi-planet-headless-physics`, base `8e0c2ebc19`, change
`6502502e4c`. Last shared progress.py reading was 31.3% switched and 58.3% written.

## Native contract

`apps/headless/main.cpp` uses replaySimulation for ordinary playback and
desync capture. Both submit commands by value to an offline simulation.
`engine/sim/Simulation.cpp` assigns the configured input delay to commands
whose tick is at or before the current tick. A zero sequence gets the next
sequence for its player.

`game/headless_cli.fdg` now selects the offline role for --replay.
`game/headless_replay.fdg` and `game/lockstep_reports.fdg` share
`game/replay.fdg` submit_recorded, which copies each command and delegates
scheduling to match_run.submit. Replay-only callers still inject original
frames. The wire format and the original command list are unchanged.

## Comparison on macOS ARM64

Recorded Skirmish with native C++ `257968fad3`, seed 1, 10 seconds, 200
ticks, 18 commands, 10 checkpoints. The first command has tick 2 and
sequence 1. Tested the original replay and three copies with its tick,
sequence or both set to zero. The earlier Fledge runner failed at tick 20
on both files with a zero tick. All four now print the native Replay OK
line and exit 0. Both original and doubly unstamped files gave identical
--desync-report --detail 2 results in both programs.

| Tick | Checksum | Sections |
| --- | --- | --- |
| 1 | f7baaf54a6aa7f0c | 577 |
| 3 | de9910a53b2c875b | 577 |
| 200 | b0c51ced12013791 | 579 |

Median process wall time over seven warm launches in rotating order on
the original recording was 27.0 ms for C++ and 24.8 ms for each of the
previous and new Fledge CLIs. For the zero tick and sequence variant C++
took 27.7 ms and the new Fledge CLI took 24.9 ms. These are local CLI
measurements including startup, with the standalone builder defaults for
Fledge and an existing release reference for C++.

Staged headless_desync, headless_replay, headless_project and headless_cli
tests together, 376 passed. The added test also passed separately with
--feature float. It checks delayed execution, nonmutating submission and
a genuine mismatch for a late input using the desync checksums as an oracle.

Next run the full integration gate on the merged branch.
