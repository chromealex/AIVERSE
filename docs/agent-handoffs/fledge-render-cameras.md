# fledge-render — cameras

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-frame-choices.md.

- `camera_ground.fdg`: behind a character and by the mouse. `camera_boom.fdg`: the boom with its profiles. `camera_rail.fdg`: rails and an even speed on them.
  `camera_planet.fdg`: around a planet. `camera_lens.fdg`: shaking and two eyes. `camera_rig.fdg`: the rig of a scene.
- `engine/fledge/Cameras.cpp` is what is left between the headers and Fledge. `engine/gameplay/Camera.h` and `ThirdPersonCamera.h` went with it.
- Still C++: reading settings from Json, `CameraRigEvaluator`, `CameraDirector::choose`, small helpers of vectors.

Compared with the C++ before, on random and spoiled inputs, with GCC and with Clang: the same bits. Digests: tests/fledge/cameras.cpp.
Speeds: docs/fledge/render.md.

RUN: cloud Linux x64, GCC, build with the engine: ctest 199 of 199 selected tests (rendering, MACRO, shadows, cameras, games, Fledge); nemi_tests 280962 checks and nemi_gameplay_tests without a failure.
NOT RUN: Studio, the client, MSVC, macOS, iOS, Android, WebAssembly. Next: shadow pages of the sun and of lamps.
