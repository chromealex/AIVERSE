# Fledge port, area sim: goals of a match and races

Date: 2026-12-28. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-senses.md.

## Done

- `engine/fledge/match_rounds.fdg`: rounds, points and wins, a zone that one team takes.
- `engine/fledge/objectives.fdg`: zones, a cart, lives and waves of respawns, ways out, a bomb, gates in order, the clock, whom one watches.
- `engine/fledge/race.fdg`: races over checkpoints on top of the gates.
- `Match.h`, `MatchObjectives.h` and `RaceCourse.h` keep their types and functions and write rules and states as rows of whole numbers.
  Saves are as before.

## Checked

- Old and new code with the same random matches, both numbers, 400 for each of ten kinds and two seeds, broken rules, states and input among
  them: 0 differ. The digests of the old code are in `tests/fledge/goals.cpp`.
- Speed: a tick costs 0.03 to 0.08 us more than the C++, which is the way from C++ to Fledge (`docs/fledge/sim.md`).
- With places that are broken from outside (two racers with one place) the old order of `routeStandings` was left to chance; now the smaller
  number is first.

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android, Vulkan and the whole suite.

## Next

`Perks.h` with `BattleDeck.h`, then the smaller rules of `engine/mechanics`.
