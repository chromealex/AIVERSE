# Headless recording and playback, 2026-12-29

Implementation `72c613fbbb` with checkpoints from `9e02c2e8aa`, compiler `daf7494932`.
The branch measured 31.3% moved and 55.4% written with `python3 tools/fledge/progress.py`.

`game/headless_replay.fdg` follows the normal record and playback paths in
`apps/headless/main.cpp`. Start `recording` with a run and the project reader.
Call `headless_sums.observe` after each successful step. Save uses the host byte
writer. Playback checks game data and numeric mode before asking the host for
a fresh simulation. As in `game/playtest.fdg`, inject already scheduled commands.
Return 1 at the first differing checkpoint or final mismatch and 2 for bad inputs.
A blocked step reports an error instead of repeatedly polling the same tick.

The old C++ `engine/sim/Replay.cpp` links with the original `writeCommand` body
from `engine/sim/Simulation.cpp`. Without it the isolated reference failed to link.
The three Hasher.str inputs in the first test gave 11074969759921795109.
The fixed v3 replay encoded to 126 bytes with Hasher.str value 3106094433765279501.
The Fledge test checks both. The shared `actor_project.composed` preserves inclusion order.

A first empty-run test had no module to hash. The final test runs HeroDuel for
41 ticks with one command, verifies two checkpoints on playback and changes
the included file, numeric mode, final sum and second checkpoint separately.
Direct `fledge test headless_replay_test.fdg` in the engine package passed
178/178 in each of fixed and float. The formatter check passed.

The CMake executable remains native. Still needed are the CLI dispatcher,
project and script setup, desync reports and real file I/O. There was no
whole native headless match comparison in this stage.
