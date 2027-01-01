# Fledge port, area sim: ball games; a newer Fledge compiler

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-society.md.

## Done

- `sports.fdg` has the rules (possession, passes, shots, tackles, goals, lines, restarts, periods, fouls), `sports_team.fdg` how a team stands and the
  player of the machine. `engine/mechanics/fledge/Games.h` and `Games.cpp` are the C++ side; `SportsRules.h`, `SportsFormation.h` and `SportsBot.h`
  keep their names, types and functions.
- `engine/fledge/generated` is made by Fledge 004810e0fb (its main branch with PRs 79, 81, 86 and 89): calls from C++ cost less.

## Checked

- Old and new C++ side by side on random and spoiled input: 943,000 lines (matches, events, orders, the state of the random numbers) equal.
  `tests/fledge/sports.cpp` has the digests of the C++, the same with gcc and clang.
- The old bot read outside of its list when the player with the ball was not in the roster of its own team; now nobody gets an order for the ball then.
- Times: `docs/fledge/sim.md`. Faster than before but for a tick with 6 players (0.38 against 0.30 us).
- In the engine, Linux, gcc, release, with the Fledge compiler of 004810e0fb: 79 + 182 CTests passed: all `fledge_*` that build without a device, `library_action_bots`,
  `library_policy_mechanics`, `library_vehicles_sports` and its example. `fledge_gfx_vulkan` was skipped (no device). `fledge_face_shapes` did not compile here: its
  missing include is mended in the shared branch.

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.

## Next

`ItemAffixes.h`, `Oath.h`, `ObjectivePolicy.h`, `SquadRoles.h`, then the other bots.
