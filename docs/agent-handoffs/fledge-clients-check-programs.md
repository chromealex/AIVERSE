# fledge-clients, stage 52: programs of checks

Owner: tools and demos. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `inspect_spfx` and `human_fixture` are parts of `tools/programs/fledge`, because workflows build them without CMake. `tools/fledge/object.sh OUT tools` makes
  that library, then `cc -DNEMI_TOOL='"NAME"' tools/programs/fledge/main.c OUT -lm -lpthread` the program. Both workflows do so now, and
  `spectrafx-diagnostics.yml` links the test against the Fledge code of the engine, which it had missed since that code moved.
- `tools/clock_sanity.fdg` instead of `tools/batching-thread-clock-sanity.cpp`.

Results (Linux container, x64), old against new: 3,000 random `.spfx` files with random options, 0 differences but more digits in the text for people;
42 games through `human_fixture`, 0 differences; `tests/build/gamecore_human_fixture_test.py` and `tests/vfx_spfx_diagnostics_test.cpp` pass.
`inspect_spfx` finds out that a target is its own input by the content, not by the file number.

NOT RUN: the workflows on GitHub, `clock_sanity` on macOS (only checked by the compiler), Windows.

Next: other programs of `tools/`.
