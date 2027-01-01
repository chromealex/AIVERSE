# Vehicle race resource and respawn positions

Base e22fdd0e63. Registration 205b1a33b4 and db56f7d36d.
Implementation 3aa44d375d. Shared reading 31.4% switched, 59.5% written.

## Scope

Compared engine/vehicles/VehicleRace.cpp and VehicleRace.h to the actor
and grid hosts. game/vehicle_race.fdg now owns the common installation
of race settings, steering lock, lap override and state. Both readers
clear the previous resource before reading. The actor admission call
in game/actor_vehicles.fdg now asks the same owner for possible locations.
It keeps the current grid or last checkpoint for every active racer and
may drop the next checkpoint only outside the 3D reach of the controller.
Missing, invalid, unseen or externally moved drives retain that candidate.
The native query sorts by x, y, z and returns each point once. The old
actor-only loop emitted duplicates in racer order. The new code also
avoids deep copying the course and packing the race twice.

Added racer lookup and checked a view's 64-bit id before any narrowing.
The archive reader rejects out-of-range phase bytes before enum conversion.
game/persistence.io_race_resource applies the native session and started
checks. The match entry still requires the exact canonical blank record
before tick one, see [tick zero](fledge-world-race-restore.md). Native
resource IO accepts a valid nonempty session flagged unstarted and rejects
the unused blank resource. The match preflight intentionally does the
opposite for that flag. Both use the same fields and writer.

## Checks

Used the existing x86_64 nemi_vehicles, nemi_engine and nemi_fledge
archives for the corresponding mode. Built only each test translation
unit with C++20 and contraction disabled. No common build or regeneration.

- tests/world/race_region_respawn_gate_test.cpp passed fixed and float.
  The first case of tests/fledge/modules/race_positions_test.fdg covers
  that query sequence, the grid, last and next gate, missing drive, stale
  sample, disabled pruning, finished racer and absence of state.
- tests/fledge/compare/old_sums/race_positions.cpp checks four racers
  including equal and out-of-order locations, a gate at exactly the
  vertical travel limit, fresh and stale samples, invalid controller,
  start of the next lap, spectator, countdown and door queries, checksum,
  active archive bytes and invalid phase rejection. The native digests
  9795717686767774723 fixed and 14759537573247399193 float matched Fledge.
- Pinned 7e23e18aa9 interpreter ran 13/13 checks per mode with filter
  race and imports race_positions_test, race_restore_test and
  race_session_test. vehicle_frame_test passed 3/3 in each mode with
  CPATH set to the repo root. Initially the scratch package lacked
  region_cold.fdg and the test closure needed a declared function type.
  Fixed both before running the comparisons.

VehicleRace.cpp and VehicleRace.h are Ready for callers. Keep the files
until native hosts switch. The separate host templates in VehicleSystems.h
and the rest of the vehicle stack still need their own switch review.
