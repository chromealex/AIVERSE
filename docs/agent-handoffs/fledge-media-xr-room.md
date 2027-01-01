# fledge-media — the room that a phone sees, WebXR and OpenXR

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-xr-player.md.

- `ar.fdg`: planes and what a ray meets on them, what changed since the last frame, anchors, the frame of a film at a moment.
- `ar_camera.fdg`: poses from ARKit and ARCore, light, frustum, the camera picture, distances. `ar_record.fdg`: films as JSON and the tools on them.
- `webxr.fdg`: the row of numbers of `webxr.js`. `xr_runtime.fdg`: the bindings of OpenXR, its values as buttons, vibration.
- `xr_tools.fdg`: fields for the inspector, the log line of the device check. `places.fdg`: a number with a few places, as `%.4f` rounds it.
- `engine/xr/*.cpp` keep entities, maps and the types of the headers. The SDKs of the phones are behind `ArNativeCalls`, a table of six
  functions, so `ArSession` is the same code with and without them.

Checks: one program, built with the old headers and with the new files, gives the same bits for 3.1 million numbers with gcc 13 and clang 18.
`tests/fledge/xr_ar.cpp` is that program with the sums of the old C++.

Times: docs/fledge/media.md. Slower than before are only single poses, by the price of a call; a change of the compiler that makes calls a
third cheaper waits in chromealex/fledge.

NOT RUN: MSVC, macOS, iOS (`ArKitBackend.mm`), Android (`ArCoreBackend.cpp`), a browser, a headset. Both phone files changed only in how their
functions are handed over.

Next: `engine/platform` (settings, plugins, crash reports, device vitals), then the server of a match.
