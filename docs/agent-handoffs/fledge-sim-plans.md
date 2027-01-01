# Fledge port, area sim: plans, tasks and behaviour trees

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-minds.md.

## Done

- The search for actions to a goal, tasks that split and behaviour trees come from Fledge's package `planning`. It got notes for debuggers, trees in
  one piece of memory and costs up to `long` in https://github.com/chromealex/fledge/pull/106; `fledge.toml` names a commit of that branch until it is
  merged.
- `plans.fdg`: the ids and limits of the engine, one decision of a character, several good plans to choose from, whose turn it is.
  `attention.fdg` got its wrapper for characters that are far away.
- `engine/fledge/Plans.{h,cpp}`, `DecisionLod.{h,cpp}`; five headers `Behavior*.h` in `nemilib` only include them. `Asked.h` (a question to the caller) and
  `RawMemory.h` (C++ objects as numbers) are shared by the parts about characters.

## Checked

- Old and new code with the same random input, 1100 runs with wrong input among them, with and without what a debugger sees: all the same.
  Digests of the old code are in `tests/fledge/plans.cpp`; gcc and clang give the same ones.
- Times are in `docs/fledge/sim.md`. Slower than before: calls of less than 0.1 us (the way from C++, see PR 89 of Fledge) and planning
  while a debugger looks on.

- Linux, release build: 15 of 15 CTests pass (`fledge_minds`, `fledge_plans`, `library_behavior_data`, `library_behavior_cli`, `nemi_library_tests`,
  `ecs_library_access_test` and nine `ecs_ai_*` tests).

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.

## Next

Perception, smart objects, treaties, reservations and the JSON files of behaviour; then calendar and weather, growth, survival and ecology.
