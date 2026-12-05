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

## Stage 2 — Mac verification (tested SHA a87c3b06bfa4fcd46701dea7505f709490d72f3e)

- Mac job 13 (SHA 2caa578f3): library_vehicles_sports + example PASS; `fps` FAILED at `tests/fps/vehicles.inc` (the
  restored copy did not receive the post-restore inputs: a test bug, not an engine bug). Job 14 re-ran the old SHA
  (stale worktree FETCH_HEAD in the job template); fixed in job 15 by pinning the SHA.
- Mac job 15 (SHA a87c3b06b, RESULT 0): library_vehicles_sports, library_vehicles_sports_example, fps,
  actor_vehicle_region_group_test 4/4 passed; `aiverse_tests` filters driving 131, traffic 31774, race 37,
  vehicle 9103 checks, 0 failed. Evidence: `docs/evidence/v1-vehicles-mac-a87c3b06b.json` (log excerpt, private paths
  replaced by `$WT` / `$BD`).
- docs/capability-status.json: V1 -> `core` (acceptance: braking / skid / suspension telemetry, timestep stability,
  replay; force feedback stays a separate device item).
- Not verified: MCP and Studio (no vehicle-specific tools or panels; settings are rules/map JSON), inspector fields in
  the running editor, platforms other than macOS, the merged-tree Mac quick gate. The roadmap entry stays
  `in-progress` until those manifest checks are done.

Remaining (owner): V1-4 motorcycle model (C), V1-5 steering-wheel force feedback (B, needs a device), PHYSIS
weather-to-surface mapping in hosts, a Studio panel / MCP tool for vehicle tuning if wanted.
