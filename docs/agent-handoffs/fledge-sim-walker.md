# Fledge port, area sim: the capsule that walks

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-workflows.md.

## Done

- `capsule_walk.fdg` has the rules of `engine/physics/Character.cpp`: ground, steps, slopes, platforms, pushes, the step in turned axes, the sweep of
  swimming and flying, the settings and the packed input. `Character.h` is as it was.
- `Character.cpp` only answers the questions of the walk in Box3D: touch, cast, ray, motion of a body, the solver of planes. Box3D stays a library.
  The numbers go through one row on the stack, touches, planes and pushes lie where Box3D and the caller have them.

## Checked

- Old and new C++ side by side in random worlds of Box3D (boxes, balls, slopes, sensors, platforms that turn, loose boxes, other people; spoiled settings and
  input): 3.4 million lines, each the bits of the whole state and of the pushes, equal.
- Times in ns with a loaded cloud machine, old and new: a step 3,481 and 3,562, in turned axes 3,607 and 3,665, the sweep 1,440 and 1,240.
- In the engine (Linux, gcc, release, Box3D built with it): `nemi_physics_scene_tests` and `nemi_physics_tests` pass, both with `examples/physics/scene.json`.
- Not run: the collision test of caves on planets (terraweave with physics), macOS, Windows, Android, iOS, web.

## Good to know

- The sweep never clipped the speed: Box3D clips only by planes that its solver pushed, and the last contacts were never solved. The result is the same as
  before without that work; the guides of the caves promise the clipping, so a host that needs it must do it.
- In the compiler of 004810e0fb the result of `a ? b : c` with vectors or f32 is not taken for a built-in type: name the type
  (`let way: vec3 = ...`).

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.
