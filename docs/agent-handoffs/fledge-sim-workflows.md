# Fledge port, area sim: jobs that wait for places

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-weapons.md.

## Done

- `workflows.fdg` has all of `nemilib/process`: the check of a scenario, a run, paired comparison, the search for the best plan, trials with other demand.
  `ProcessSimulation.h`, `ProcessOptimizer.h` and `ProcessValidation.h` keep their names, types, functions and the texts of their exceptions.
- The library `process-simulation` links `nemi_engine` now, where the C++ side of the Fledge code is.

## Checked

- Old and new C++ side by side on random and spoiled input: 60,000 lines (all results and the texts of what was thrown) equal. `tests/fledge/workflows.cpp` has the
  digests of the C++, the same with gcc and clang.
- Times: `docs/fledge/sim.md`; 3 to 4 times as fast, because a plan is checked once and not for each run, and heaps of numbers replace sets.
  Slower: the demand of a small plan, 1.7 against 0.8 us.
- On Linux with gcc in the engine: `fledge_workflows`, `library_process_simulation`, `library_process_optimizer`, `library_process_validation` passed.
## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.
