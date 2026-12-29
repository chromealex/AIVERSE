# Fledge port, area sim: settlements, power grids, jobs

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-tactics.md.

## Done

- `settlement.fdg` (laws, state, checks, a tick), `settlement_bot.fdg` (the planner), `settlement_files.fdg` (JSON files), `power_grid.fdg` and
  `work_items.fdg`. The last two took over modules of `libraries/fledge/gamerules`; paying and goals are left there. What is connected in a
  grid comes from Fledge's package `graphs`.
- `engine/fledge/Colony.{h,cpp}`, `ColonyFiles.cpp` and `Tasks.{h,cpp}` have the types and functions that games call. The headers in `nemilib`
  only include them. `ColonyPersistence.h`, `ColonyConfigured.h` and `SettlementJson.h` stay C++.
- What a tick does with wrong laws or states changed a little: see docs/fledge/sim.md.

## Checked

- Old and new code with the same random input: 300 settlements, 600 grids, 600 lists of jobs, 1800 files, wrong ones among them. All the
  same, but for 18 files with numbers such as `00`. Digests of the old code are in `tests/fledge/colony.cpp`; the old code gives the same
  ones with gcc and clang.
- Times are in `docs/fledge/sim.md`. Slower than before: the planner (0.8 us a tick instead of 0.4), check of a state, files, taking a job.

CTest on Linux: `fledge_colony`, `library_production_survival`,
`library_production_survival_example`, `strategy_libraries` and `nemi_library_tests` pass; `nemi_headless` builds.

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.

## Next

Behaviour, calendar and weather, growth, survival, ecology and networks; then the rest of animation, physics and the ECS core.
