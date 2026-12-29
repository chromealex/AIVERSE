# Handoff: `engine/core` without sides in C++

2026-12-29, landed in `claude/project-thread-85kgdi`: d3b735eb89, bcaa6358d2. Written after the stage, from its commits and `docs/fledge/core.md`.

## Done

- Curves, turns in space, lots and loot, deltas of snapshots, rows of a view, staged settings, hashes and the folder of the user are Fledge modules. Which file replaces which header: the Ready list in `docs/fledge/core.md`.
- `module_tests.py` runs the tests of all modules in the Ready lists; `progress.py` counts what is written beside what has moved.

## Results

- The digests in the tests of the modules are those of the old C++.
- The last full run of all tests (37ee8644ff) is older than these commits.

## Not run, open

- Nothing calls the modules yet, apart from the parts of the game layer that name them.
- Windows (MSVC), iOS, Android and the web at these commits.

## Next

- The C++ of `engine/core` goes with the last C++ that includes it.
