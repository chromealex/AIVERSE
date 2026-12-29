# Fledge port, area sim: carrying, pushing, ropes, doors, platforms, breakables, boats

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-life.md.

## Done

- `handling.fdg` has what they share: settings and their faults, limits, the box that moves in the world of the owner, what happened. `carrying.fdg`,
  `pushing.fdg`, `ropes.fdg`, `door_moves.fdg`, `platforms.fdg`, `breaking_things.fdg` and `boats.fdg` (boats and aircraft) have the rules.
- `engine/mechanics/fledge/Hands.h` and `Hands.cpp` are the C++ side; the nine headers of `nemilib/mechanics` keep their names.
- Rows that keep their memory (`CallRows` in `engine/fledge/Perks.h`) look up the store of the thread once for a call; `LifePlaces` is the same class now.
- Helpers without callers outside of the headers are gone: carryAnchor, stepFlight, ropePinned, ropeInverseMass, doorSpan, doorFraction, platformWait,
  physSweep, physClamp*, physMilli.

## Checked

- Old and new C++ side by side on random and spoiled input: 1.3 million lines (states, reports, events, faults with their texts) equal.
  `tests/fledge/hands.cpp` has the digests of the C++, the same with gcc and clang.
- Times: `docs/fledge/sim.md`. Ropes, aircraft, boats, doors and pushing are faster than before with 40 things. SLOWER than before: idle ticks with
  things that are carried (1.9 times) or that break (1.8 times), platforms (1.25 times), and all with a single thing (2 to 4 times, 0.1 to 0.15 us).
  The cause is not the rules but the maps of the C++ state, which become rows and back in each tick. It goes away once the state lives in Fledge.

- Linux, gcc, release: 11 of 11 CTests passed (`fledge_hands`, `fledge_life`, `fledge_diplomacy`, `library_policy_mechanics`, `library_action_bots`,
  `library_chronos_ecs`, `library_palimpsest`, `library_parallax`, `destruction_adapters`, `library_production_survival` and its example).

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.

## Next

Still C++: `InteractionPersistence.h`, `InteractionData.h`, `InteractionConfigured.h`, `Parallax.h`.
