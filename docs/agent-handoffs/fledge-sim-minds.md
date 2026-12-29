# Fledge port, area sim: the minds of characters

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-colony.md.

## Done

- 14 modules in `engine/fledge`: `memories`, `temper`, `teams`, `habits`, `tension`, `strategies`, `culture`, `offices`, `rumours`,
  `small_talk`, `tales`, `forecast`, `attention`, `whereabouts`. They work in place on the memory of the C++ structs, seen as numbers of
  the sizes that are in there.
- `engine/fledge/Minds.{h,cpp}` has the types and functions that games call, `Facts.h` the facts of the planner. 16 headers `Behavior*.h`
  in `nemilib` only include them.
- Functions that nobody outside of these headers called are gone from the API (`aiCultureNorm`, `aiOfficeAt`, `aiStoryAttempt` and the like).
- `libraries/fledge/behavior` keeps only `senses`; the rest of it is covered.

## Checked

- Old and new code with the same random input, 780 runs with wrong input among them: all results and states are the same. The runs reach
  all lines of the old headers but two. Digests of the old code are in `tests/fledge/minds.cpp`; gcc and clang give the same ones.
- Times are in `docs/fledge/sim.md`. Slower than before: calls of less than 0.1 us (the way from C++, see PR 89 of Fledge) and forecasts
  (1.1 to 1.2 times).

- Linux, release build: 15 of 15 CTests pass (`fledge_minds`, `fledge_plans`, `library_behavior_data`, `library_behavior_cli`, `nemi_library_tests`,
  `ecs_library_access_test` and nine `ecs_ai_*` tests).

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.

## Next

Plans, trees and the runtime of behaviour with Fledge's package `planning`, which needs a way to tell each step; then perception, smart
objects, treaties and the JSON files of behaviour.
