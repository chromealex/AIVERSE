# Fledge port, area sim: buildings that break, wounds, trains, care of vehicles, race drivers, diplomacy

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-encounters.md.

## Done

- `engine/fledge/structures.fdg`, `wounds.fdg`, `rails.fdg`, `vehicle_harm.fdg`, `vehicle_seats.fdg`, `road_grip.fdg`, `race_driver.fdg`,
  `diplomacy.fdg`, `ai_choices.fdg`: the rules of `StructureDestruction.h`, `WoundsDisease.h`, `Railways.h`, `VehicleDamage.h`,
  `VehicleSeats.h`, `VehicleSurfaces.h`, `RaceBot.h`, `Diplomacy.h`, `AiSocialPolicy.h`. Types, functions and saves are as before.

## Checked

- Old and new code with the same random input, 300 runs for each of two seeds, both numbers, with broken input: 0 differ. Digests of the old
  code are in `tests/fledge/harm.cpp`, `vehicle_care.cpp`, `race_driver.cpp`, `diplomacy.cpp`.
- CTest: see the commit.

## Slower than before

Wounds 1.3 times, trains 1.2, care of vehicles 1.2 to 1.6, diplomacy 1.4: small rules, where turning maps of the C++ into rows and back
takes the time. It ends when who calls them moves to Fledge.

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android, Vulkan and the whole suite.

## Next

Offers of treaties, timing of attacks, race sessions, then the rest of the mechanics.
