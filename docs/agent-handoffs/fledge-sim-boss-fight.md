# Fledge: a whole fight with a boss

Area sim of the move to Fledge, 2026-12-29.

## Done

- `boss_fight.fdg`: the fight without pictures of `nemilib/mechanics/EncounterScenario.h`, from `boss_brain.fdg`, `status_rules.fdg`, `telegraph.fdg` and
  `mobs.fdg`. The check of each tick folds the same bytes as `engine/mechanics/EncounterPersistence.h`. C++ side `engine/fledge/BossFight.*`.
- `status_rules.fdg`: a step also moves the ticks of a status, so that words and ticks may be two lists.

## Checked

- Old and new C++ side by side, random rules, settings and seeds: 8000 fights in fixed point, 1200 in each mode with their logs: equal bit for bit.
- `tests/fledge/boss_fight.cpp` keeps digests of the old code. A tick takes 4.7 us, before 9.0 us.

## Not run

`encounter_tests`, the whole engine, the whole test suite, macOS, iOS, Android, Windows, WebAssembly.

## Next

Ways and places of crowds, the parts of PHYSIS that are joined to the ECS.
