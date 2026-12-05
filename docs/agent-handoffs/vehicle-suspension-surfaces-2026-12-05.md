# vehicle-suspension-surfaces — stage 1 handoff (2026-12-05)

Owner: mechanics (vehicle-controllers). Branch: `feature/v1-vehicles-dec05`. Capability area V1 (docs/capability-status.json).

## Stage 1 — implementation (SHA: see the commit that adds this file)

Architecture: no new solver, no new record kind. `VehicleState` (kind 88) stays the one authority; a wheeled car's
sprung-body motion uses the slots the other kinds use for their own state (`vehicleBody` / `setVehicleBody`: sink =
heave, airspeed = heave rate, pitch / trackLeft, roll / trackRight). Without suspension they stay zero, so existing
states, host saves (FPS v10, grid RTS pools), hashes and region transfers are byte-identical. `valid(VehicleState)` now
accepts a signed `airspeed` (the flight step clamps it to >= 0 itself).

API:
- `engine/mechanics/VehicleControllers.h`: `VehicleSuspensionConfig` (`wheeled.suspension`), `vehicleStaticSag`,
  `VehicleBodyMotion`, `vehicleBody`, `setVehicleBody`, `VehicleWheelContact{grip, rolling, height, surface}`,
  `VehicleContacts::{rolling, surface}`, `VehicleTelemetry` / `VehicleWheelTelemetry` in `VehicleStepResult::telemetry`,
  `vehicleResolvePair`. Suspension sub-steps: at most 1/240 s, at least two per period of the stiffest mode, max 64.
- `engine/mechanics/VehicleSurfaces.h` (new): surface table (built-ins), zones, `vehicleWheelSurfaces`.
- `engine/mechanics/VehicleData.h`: `wheeled.suspension`, top-level `surfaces`, `readVehicleSurfaces`, `readVehicleSurfaceZones`.
- `engine/mechanics/VehiclePersistence.h`: suspension hashed only when enabled (old definition hashes unchanged), io for surfaces and telemetry.
- `engine/vehicles`: `DriveRules::surfaces` (`driving.surfaces`), `VehicleHost::stepped` (telemetry hook), a bouncing suspended body keeps a parked car awake.
- Grid host `engine/game/Driving.cpp`: map `surfaces` zones (cells) -> per-wheel contacts; car-car velocity exchange now calls `vehicleResolvePair` (same arithmetic for equal masses).
- FPS host `engine/actor/ActorVehicles.cpp`: `actor.vehicleCollisions` (opt-in car-to-car), map `surfaces`, collider `surface` tags, per-wheel casts for suspended types.
- Inspector: `WorldInspect` VehicleDrive shows pitch, roll, heave.

Tests (added, NOT RUN here: the owner moved all C++ builds to the Mac queue; container compiles are refused):
- `library_vehicles_sports` (`tests/libraries/vehicle_suspension_surfaces.inc`): rest at static sag and settling,
  squat / dive / roll / anti-roll / kerb / airborne + landing, ice lock-up skid telemetry, host surfaces (asphalt > gravel
  > ice, split-mu yaw, neutral surfaces bit-identical to legacy, invalid reports refused), 30 / 60 / 120 Hz agreement and
  a stiff setup at 20 Hz, save replay with identical telemetry hashes and rollback re-simulation after a mispredicted
  input, car pairs (equal and unequal mass), JSON readers and errors, definition hash unchanged without suspension.
- `aiverse_fps` `vehicleContactsAndSurfaces` (`tests/fps/vehicles.inc`): head-on cars pass without the option and stop
  with it, suspended body pitches, ice zone and gravel collider slow the car, twins identical, mid-run save restores.
- Regression to watch: driving tests (shared pair rule), `typedVehicles`, `raceMode`, region transfer tests.

Risks: tolerance constants in the timestep test are derived, not measured; the FPS car shape is a fixed 4 x 2 m body
(same as its wall sweep). Motorcycle (V1-4) and force feedback (V1-5) are out of scope.

Next: Mac job `macjobs/queue/*-v1-vehicles-*.sh` builds `aiverse_library_vehicles_sports_tests` and the FPS/driving
tests; fix failures, record evidence, then move V1 to `core` in docs/capability-status.json.
