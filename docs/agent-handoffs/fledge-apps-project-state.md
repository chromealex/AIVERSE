# Project Lua state and live entity tables

Registration `026be33265`, comparison `70d7fcc240`, based on `77e24276b5`.
Run `python3 -B tests/tools/fledge_project_state.py "$native" "$runner" --repeat 5`
with two fixed-point headless executables and the designated build temporary directory.

The two scripts use a temporary copy of triggerlab. The first writes negative integers,
strings, booleans, fixed values and a nested list in state. The second selects a real
player's unit, saves the handle and mutates a nested table via game.data. In the native
ScriptApi.cpp implementation gData uses the live VM table. Immediately after writing
stash, game.count with the has filter sees one unit. Later reads via game.has_data
and game.data see alias writes. Script.cpp serializes nested tables by value, so the
tests create fresh local aliases in each callback. At ticks 20 and 40 the timer runs
before the tick handler.

The shared fledge_project_hooks.py harness compares exact script lines, checkpoint
logs, save bytes and AI sidecars, then loads and replays the opposite runner's files.
Both Release C++ columns used the same reference binary, seed 1 and workers 0.
The two 60-tick runs each reported 16 commands and three replay checkpoints.
Resuming at tick 20 matched the remaining log and the final checksum. All four
original project hook scenarios also passed.

| Script | Final checksum | Wall ms, A / B | Simulation ms, A / B |
| --- | --- | --- | --- |
| state.lua | fe50bc73e53d2409 | 134.83 / 132.65 | 115 / 114 |
| entity.lua | 506326b2ee66caf8 | 135.10 / 133.43 | 116 / 115 |

Timing used five alternating pairs of 60 game seconds after one warmup pair.
The second column still needs the integrated Fledge binary for differential validation.
