# Fledge port, area sim: relations, city politics, timetables, quests, matches of heroes

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-hands.md.

## Done

- `relations.fdg`, `city_politics.fdg`, `transit.fdg`, `quests.fdg` and `hero_match.fdg` in `engine/fledge` have the rules.
- `engine/mechanics/fledge/Society.h` and `Society.cpp` are the C++ side; the five headers of `nemilib/mechanics` keep their names, states and saved form.
- `SocietyRow` reads what a call gives where it lies, without a copy.
- Helpers without callers outside of the headers are gone: nextDeparture, arrivalAt, stageDone, draftTaken, mirror.

## Checked

- Old and new C++ side by side on random and spoiled input: 996,000 lines (states, reports, events, refusals) equal, and 523,000 more after the
  changes for speed. `tests/fledge/society.cpp` has the digests of the C++, the same with gcc and clang.
- Times: `docs/fledge/sim.md`. With 40 people, lines, quests or heroes all five are faster than before (0.3 to 0.8 of the time), with 8 about the same or
  faster. SLOWER than before: tiny cases, 2 people 2.3 times, 2 lines 1.6 times, 4 lots 1.4 times, 3 heroes 1.2 times (0.15 to 0.45 us a tick).

- Linux, gcc, release: 4 of 4 CTests passed (`fledge_society`, `library_policy_mechanics`, `fledge_hands`, `fledge_life`).

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.

## Next

`nemilib/systems/Perception.h`, `BehaviorPerception.h`, `BehaviorSmartObjects.h`, `engine/toolkit/Reservations.h`, `engine/mechanics/AiTreatyPolicy.h`.
