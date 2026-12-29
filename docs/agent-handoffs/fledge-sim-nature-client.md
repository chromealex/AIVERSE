# Fledge, simulation: what a client sees of nature, and plants that the wind breaks

Branch `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. Not connected: the C++ stays until its callers move.

## What there is
- `nature_frame.fdg`: a picture of the world of PHYSIS around the camera: cells, flames, groups of flames, tornadoes and what they throw, scoured ground, the wind for
  plants, burnt grass and its sway.
- `nature_eye.fdg`: the weather at the eye (`update`) and the clouds of the sky (`sky`).
- `nature_falls.fdg`: which entity stands for which plant, the ledger of falls with its saves, `dispatch` of broken plants to the land, `repair`, `reconcile` of bodies,
  poses in the middle of a fall.
- `nature_runtime.fdg`: all of it for a client: `start` with a map, `update` once a picture, `stop`.
- `world_saves.once` refuses a byte of presence that is neither 0 nor 1, as the C++ did. This counts for all saves on `ecs_world.fdg`.

## How to connect
- A client fills `nature_runtime.Targets` with functions for effects, voices, scenery and sky. What is missing is skipped.
- The owner of the land keeps a `nature_falls.Land` (its revision and rooted plants) and passes it to `dispatch` and `repair` after the tick of nature.
- Whoever has the physics of the picture fills `nature_falls.Bodies`. The module knows nothing of Box3D.

## Checked
- A lab program ran the old simulation and the new world on the same random calls: 308 worlds in fixed point and 308 with floating point, about 7,000 ticks in each mode.
  Frames, all calls to a client, the ledger after every tick and all answers were equal, damaged saves too.
- In the lab the client, the forest and the bodies were stand-ins that wrote down each call. The real particle system, sound engine, renderer and Box3D were not run.
- `fledge test` of the four modules, and again of those that use `world_saves.fdg`: snow, PHYSIS from a map, FRACTURE, SHATTER.

## Not done
- Not run: the engine's own tests on this code (nothing calls it), speed, Metal, WebAssembly, MSVC, macOS, iOS, Android.
- `PhysisSnowBox3D.h` goes onto the package box3d of Fledge. `PhysisNereidNatureBridge.h` waits for the water contacts of NEREID.
- A camera at a place that is not a number may give another wind on water than before in the float mode.

## Trap
A call such as `ecs.row(...)` can fail with "`<` does not compare vectors" when another file has the only plain function of that name. The three modules import `seen_frame`,
which goes around it; chromealex/fledge#144 mends the compiler.

## Next
`PhysisSnowBox3D.h` and the capsule walk on the package box3d, then `engine/mechanics` and World Processes.
