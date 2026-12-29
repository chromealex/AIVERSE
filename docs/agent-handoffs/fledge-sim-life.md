# Fledge port, area sim: survivors, ecology, pipes, herds

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-anatomy.md.

## Done

- `life_body.fdg`: weather, how warm a body feels, wetness, hunger, thirst, stamina, condition, what is wrong with it. `ecology.fdg`: populations that
  grow, eat, starve and move; plants that grow again. `animals.fdg`: grazing, hunting, fleeing, sleep. `pipes.fdg`: pressure in pipes and heat between
  rooms. `herds.fdg`: leader, panic, places to go, herds out of sight, taming.
- `engine/mechanics/fledge/Life.h` and `Life.cpp` are the C++ side. `nemilib/mechanics/Survival.h`, `Ecology.h`, `EcologyAnimals.h`, `EcologyResources.h`,
  `UtilityNetworks.h` and `HerdsTaming.h` keep their names and turn the states into rows.
- The checks of a single body, of the care for one and of a single animal had no callers and are now part of the checks of the whole state.

## Checked

- Old and new C++ side by side on random and spoiled input: 1.25 million lines (steps, states, reports, faults with their texts) equal.
  `tests/fledge/life.cpp` has the digests of the C++.
- Times: `docs/fledge/sim.md`. Pipes 3.4 times, heat 1.8 times, herds 2 times as fast; steps of a single body or a few plants take 0.1 us more, as each
  call from C++ has its price.

- Linux, gcc, release: 7 of 7 CTests passed (`ctest -R "fledge_life|policy_mechanics|rules_host|production_survival|anatomy_damage"`).

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.

## Next

Still C++: `EcologyData.h` (JSON) and `SurvivalPersistence.h` (Archive), `SurvivalConfigured.h`.
