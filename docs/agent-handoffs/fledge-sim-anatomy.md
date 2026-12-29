# Fledge port, area sim: bodies in layers

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-houses.md.

## Done

- `anatomy.fdg`: checks of profiles and bodies, blows through layers, fractures, wounds, limbs that come off and burst, repairs, what a body can still
  do and how it stands, ready layers, wounds for the rules of health. `anatomy_hits.fdg`: shots, blasts, the box around a body. `anatomy_file.fdg`: profiles
  from JSON with the place of the first fault.
- `engine/mechanics/fledge/Anatomy.h` has the types and functions, `Anatomy.cpp` brings a profile and a body to Fledge in memory of the thread and
  writes back what a step changed. `nemilib/mechanics/anatomy` keeps its names as thin headers; the passes, the context, the damage policy, repairs and
  support are gone from it. The headers now also compile when the simulation counts in floats.
- `combat.fdg`: `shape_at`, `pose_at`, `placed` and `to_core` are open to other files.

## Checked

- Old and new C++ side by side on random and spoiled input: 2.1 million lines (steps, states, shots, blasts, boxes, saves, faults with their texts) equal,
  apart from the text for whole numbers beyond 64 bits (docs/fledge/sim.md). `tests/fledge/anatomy_damage.cpp` has the digests of the C++.
- Times: `docs/fledge/sim.md`. A step with blows takes 1.15 to 1.2 times as long as before, as the body crosses to Fledge and back; a shot half as long.

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android, the demo `anatomy-fps-spas` and the whole suite.

Linux, gcc, release: 8 of 8 built CTests passed (`ctest -R "anatomy|combat|fledge_house_files|fledge_building_lifts"`); `fledge_anatomy` of the demo was not built.

## Next

Still C++: `AnatomySpatialIndex.h` (over `engine/spatial/Bvh.h`, with the exact test of a segment against a box), `AnatomyPersistence.h` (Archive), `AnatomyEcs.h`,
`AnatomyProfileBuilder`. They move with the tree of `engine/spatial`, the saves and the ECS.
