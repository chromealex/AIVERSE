# fledge-actors — stage 14: the triangle under the pointer

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/actors.md.

- `sculpt_ids.fdg` holds the pass: shaders, targets, buffers of a look, kernels, order of draws, reads, what stays after a failure. Its state is one row of
  numbers that `SculptGpuIdPass` keeps; the `DeviceDoor` lives as long as the pass, because its tickets belong to it.
- `SculptGpuIdPass.h` was a header with all of the code, now it is the class alone; `SculptIds.cpp` turns models into rows.
- `tests/fledge/SculptScene.h` is the scene that `sculpt_draw.cpp` and `sculpt_ids.cpp` share.

Checked on Linux, gcc: `tests/fledge/sculpt_ids.cpp` gives the digest of the C++ before; `tests/vivid/vulkan_sculpt_id.cpp` passes on Mesa lavapipe and
`tests/vivid/gles_sculpt_id.cpp` on Mesa llvmpipe (`EGL_PLATFORM=surfaceless`), so the pixel and its number come from a real rasteriser there.

NOT RUN: `tests/vivid/metal_sculpt_id.mm`, the only one with corners from the card on a real device; a full build and the tests of the merged tree (main port
thread), WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: seats of cars and the rest of `engine/actor`, then `GpuActorStream` and `GpuMorph*` of `engine/character/vivid`.
