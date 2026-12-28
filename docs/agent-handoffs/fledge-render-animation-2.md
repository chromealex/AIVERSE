# fledge-render — stage 5: rigs

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-animation-1.md.

- `engine/fledge/rig_settings.fdg` reads the settings of rigs, `pose_rig.fdg` moves bones, `reach_body.fdg` is the full-body IK, `touch.fdg` the
  contacts, `surface_walk.fdg` the walking on surfaces.
- `engine/render/AnimationRig.cpp`, `AnimationContacts.cpp`, `FullBodyIK.cpp`, `SurfaceLocomotion.cpp` keep the interfaces and call the library;
  `RigParts.h` has what they share.
- `SurfaceLocomotionState` has the body in its member `body`. `AnimationContacts` has only `report()`; its steps are inside the body solver now.
- `tests/fledge/rig.cpp`: random rigs with and without faults, bodies, walkers with 3 to 8 legs, a moving floor of the host. Old against new: 49 500
  rigs with five seeds, the same settings, messages and bits (numbers under 1e-30 count as 0).

Checked on Linux, GCC, Release: `ctest -R "fledge_|animation|motion|unity_anim|retarget|graph"`: all of what can be built here passes. Not built here: what
needs EGL or GLES headers or a GPU, and five tests that start the `nemimcp` binary.

Speed: docs/fledge/render.md. Everything that runs in a frame is faster than the C++; reading the settings takes 10 microseconds instead of 6.

NOT RUN: a frame, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.

Next: AnimationController, AnimationGraph.
