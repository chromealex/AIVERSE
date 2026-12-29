# Fledge port, area sim: weapons and the bots that use them

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-items.md.

## Done

- `shots.fdg` has penetration, explosions, throws and lead; `feeds.fdg` magazines, belts, heat, charge and parts; `duels.fdg` the bots of `MeleeBot.h` and
  `RangedBot.h`, whom they see and cover. The C++ sides are `engine/mechanics/fledge/Shots`, `Feeds` and `Duels`; the five headers keep their names, types
  and functions. `traceLayers` asks `SpatialWorld` and stays C++ until that moves.
- `botJitter`, `botChance` and `strafeSide`, which only the two bots called, are functions of the Fledge file now.
- Targets, covers, hits of an explosion, magazines and charges are read and written where the structs of C++ lie.
- A fault of the C++ is mended: without gravity, for a target that a shot reaches in less than 1/256 s, `solveLaunch` never came back. Now the shot takes 1/256 s.

## Checked

- Old and new C++ side by side on random and spoiled input: 146,000 lines equal, and as many again after the changes for speed (the old with the fault
  above mended). `tests/fledge/weapons.cpp` has the digests of the C++, the same with gcc and clang.
- Times: `docs/fledge/sim.md`. Slower by 20 to 60 ns: calls that are over in tens of ns; more where maps of C++ are copied to rows. That ends when weapons are in Fledge.
- On Linux with gcc in the engine: `fledge_weapons`, `library_action_bots`, `library_policy_mechanics` passed.
## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.

## Next

`RaceSession.h`, `SecretState.h`, `SensesPerception.h`, `ProcessOptimizer.h`, laststanding, data readers.
