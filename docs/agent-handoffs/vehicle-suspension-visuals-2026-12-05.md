# vehicle-suspension-visuals — stage 1 handoff (2026-12-05)

Owner: mechanics (presentation of vehicle-controllers). Branch: `feature/v1-visuals-dec05` (from main after the V1
squash). Capability area V1 (docs/capability-status.json); follows `vehicle-suspension-surfaces`.

Problem: V1 put the sprung-body motion into `VehicleState` (`vehicleBody`: heave, pitch, roll) and per-wheel
compressions into `VehicleTelemetry`, but no renderer applied them, so the suspension was invisible.

## Stage 1 — implementation (SHA: the commit that adds this file)

Architecture (presentation only, simulation untouched and deterministic):
- `engine/view/VehicleBodyPresentation.h` (new, genre-neutral, header only): `VehicleBodyPose` (pitch, roll rad; drop =
  heave - static sag, since models are authored at rest; pivot = `cgHeight`; per-wheel `wheelLift` = compression -
  sag), `vehicleBodyPose(def, state)` (flat-ground compressions) and `vehicleBodyPose(def, state, telemetry)` (host
  road / kerb heights included), `lerp`, `vehicleBodyFrame(pose, ground, forward, unitsPerMetre)` (world-space
  premultiplier), `vehicleWheelHub`. Axes: the library's right of a world forward (fx, fz) is (fz, 0, -fx).
- Grid-map host view (`engine/view/game`): `SceneObject::vehicleBody` / `vehicleUnitsPerMetre` filled in
  `sceneFromSim` from the Driving car (type with suspension only), with a per-entity two-tick history
  (`GameScene::vehicleBodyTracks`, purged like `facingTracks`) blended by the frame alpha. Applied in `drawObject`
  (GameViewDraw.cpp; the static placement cache is bypassed for suspended vehicles), in the animation-contact
  obstacle frames and in the Studio hierarchy bases (children follow the body). Planet placements keep their frame.
- Wheel nodes: new procedural preset `"suspension"` (`ProcAnim::Suspension`, `"node"` + `"wheel"` index) translates the
  node by the wheel's lift; `GameAnimate` converts metres to model units (`vehicleUnitsPerMetre / (scale * |fix up|)`),
  `amp` corrects extra parent scale. Existing models get it by adding the entry (not automatic: no reliable
  node-to-wheel mapping exists).
- Actor host: `ActorHost::vehicleType(type)` and `vehicleTelemetry(entity)` (a never-saved view cache written by the
  `VehicleWorld::stepped` override). `apps/fps/client.cpp` draws a suspended typed vehicle as a narrower body box with
  the body frame plus four wheel boxes at their hubs (kerbs from telemetry) when a local server exists; remote clients
  get no body state through the unchanged snapshot (documented limit).
- Surface feedback: none. The `vehicle-fx` library has `TyreTrails`, but no host view draws it and no ground-FX owner
  consumes the wheel telemetry, so nothing was invented.

Tests (added; C++ builds run only on the Mac queue — container did `g++ -fsyntax-only` of every changed source):
- `vehicle_body_presentation` (`tests/view/vehicle_body_presentation.cpp`, CPU only): rest = identity, plain car
  inactive, braking dive lowers the drawn nose and compresses the front wheels, roll sign for two facings, drop in
  host units, kerb telemetry lifts the kerb wheel and keeps every hub one radius above its own road (two facings),
  lerp; grid host: `sceneFromSim` carries the tick's pose, 1 / metersPerCell, walkers inactive, checksum unchanged,
  interpolation between ticks.
- Capture fixture `aiverse_vehicle_body_capture` (`tests/view/vehicle_body_capture.cpp`): soft road car (18 kN/m,
  cg 0.6 m) brakes from 3 s of full throttle with the front-right wheel on a 12 cm kerb; renders the deepest-dive
  tick (three-quarter view with a parked reference car, and `side`). Prints the drawn pose.

Next: Mac job `macjobs/queue/*-v1-visuals-*.sh` (build `aiverse_vehicle_body_presentation_test`,
`aiverse_vehicle_body_capture`, `aiverse_game_view`, FPS client objects via the `fps` test target; run the test,
the driving filters and the two captures); record evidence; then publishing (site / web demo) and an AiverseGame
capture on a project map with a suspended car.
