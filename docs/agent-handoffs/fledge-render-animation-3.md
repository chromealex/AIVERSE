# fledge-render — stage 6: controllers

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-animation-2.md.

- `engine/fledge/controller_settings.fdg` reads a controller, `controller.fdg` plays it.
- `engine/render/AnimationController.cpp` keeps the lists of the library and does the steps of a pose. The structs of motions, states and transitions
  are gone from `AnimationController.h`: nothing outside used them.
- `tests/fledge/controller.cpp`: random controllers with and without faults. Old against new: 53 000 with five seeds, the same messages, states,
  times and bits of the poses.

Checked on Linux, GCC, Release: `ctest -R "fledge_|animation|motion|unity_anim|retarget|graph"`: all of what can be built here passes. Not built here: what
needs EGL or GLES headers or a GPU, and five tests that start the `nemimcp` binary.

Speed: docs/fledge/render.md. Everything that runs in a frame is as fast as the C++ or faster.

NOT RUN: a frame, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.

Next: AnimationGraph.
