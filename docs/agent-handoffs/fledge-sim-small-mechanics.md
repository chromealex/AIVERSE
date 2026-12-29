# Fledge: small mechanics

Area sim of the move to Fledge, 2026-12-29.

## Done

- `small_arms.fdg` (`engine/mechanics/Weapons.h`), `wave_rests.fdg` (`EncounterPacing.h`), `magnets.fdg` (`Polaris.h`, for both kinds of numbers), `treaty_offers.fdg`
  (`AiTreatyPolicy.h`, with the rules of `diplomacy.fdg`), pedals in `vehicle.fdg` (`VehicleDrive.h`). C++ sides `engine/mechanics/fledge/`.
- `stock.fdg` (`engine/toolkit/Reservations.h`), `sightings.fdg` and `stages.fdg` (`nemilib/systems/Perception.h`, `Sequence.h`, `Interactions.h`,
  `nemilib/bots/SensesPerception.h`). C++ sides `engine/toolkit/fledge/`.

## Checked

- Old and new C++ side by side on random numbers, fixed and floating point: equal bit for bit.
- `tests/fledge/mechanics_kit.cpp` keeps digests of the old code.
- Times: `docs/fledge/sim.md`. Treaties of machines are faster (3 offers of 8 factions 2.7 and 1.5 microseconds), the small calls are slower.

## Not run

The whole engine, the whole test suite, macOS, iOS, Android, Windows, WebAssembly.

## Next

The fight of a scenario, smart objects, the parts of PHYSIS and LIQUA that are joined to the ECS. The houses and worlds of blocks of `engine/toolkit` went to the thread of the Studio
shells.
