# Standalone console delivery and merged Release checks

Base 7520d3dbeb. Changes 008578b2a4, b862dbef53, 18d9465599,
a4baca4654, f951b21073 and 43e82d9187.

apps/headless/main.cpp prints the ordinary match header before the loop,
script messages during simulation, and progress before checkpoint writes.
The Fledge executable now delivers completed lines on those boundaries.
Callers of run_profiled still receive a collected reply. The console test
covers successful and failed writes. Fledge retains its explicit save
failure diagnostic even when native ofstream does not report the error.

The new console assertion passed in fixed and float. The module runner
passed headless_cli, headless_script_log, headless_save and headless_restore.
See fledge-apps-live-pipe.md for the failed initial pipe tests and fix.

On macOS arm64 Release all 27 headless CTests passed in 285.98 seconds.
All 108 CI checksum rows matched 257968fad3. The compiled path test with
a literal backslash in a POSIX filename matched a9a0b24d04233d1c, both
programs read both replays and compared desync reports with 0 and 3 workers.
Windows paths have string tests only.

The four project_hooks.py fixtures passed with matching save files, AI
sidecars, replay and checksums. Wall medians over seven pairs at 60 game
seconds ranged from 113.22 to 127.62 ms native and 43.51 to 56.66 ms
standalone. Repeating with an extra formal parameter on each callback
passed all four cases, 112.99 to 129.60 vs 43.88 to 55.95 ms in five pairs.

The C-only consumer first missed the arm64 source kit using the default
architecture. Selecting the producer CPU on macOS fixed configuration.
The merged ZIP built from six C inputs, ran 60 ticks, replayed three
checkpoints with checksum 1632ef13df07a022 and rejected altered source.
The remote Linux job has not run here. Next verify Linux and the complete
project catalog before expanding distribution defaults. Protected content
and external native factories still need a native host.

Progress stays at 31.4% switched and 59.1% written.
