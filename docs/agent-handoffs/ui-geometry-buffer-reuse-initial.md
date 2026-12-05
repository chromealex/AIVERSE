# The UI reuses its geometry buffers on the GL backends

PR pending.

## Problem
On current main a match in Chrome runs at 13.2 fps on a Galaxy S7 and at 25.1 fps on a OnePlus Nord 2. With the two checks in `createBuffer` switched off locally the same main runs at 17.7 fps on the S7.
- RmlUi compiles new geometry whenever a text or a layout changes and releases the old one. In a match the client creates about 20 `ui-vb` and 20 `ui-ib` buffers a second (99 to 143 of each per 5 s), on average 0.5 kB each. In the measured 25 s of the match no other buffer was created.
- `createBuffer` in `engine/gfx/gl/GfxGL.cpp` checks every allocation with `glGetError` (twice: the drain before and the check after). In Chrome that call is a synchronous round trip to the GPU process.
- Safari and native GLES answer `glGetError` locally, so they do not pay.

## Fix
The allocation check stays as it is. The UI stops creating buffers in the frame.
- `engine/ui/UiSpareBuffers.h` (new): released buffers kept by size class (256 bytes, doubling), at most 256 per kind. Pure logic, no GPU.
- `engine/ui/UiRender.cpp`: on the GL backends `CompileGeometry` takes a kept buffer of the same class and writes it with `updateBuffer`; `ReleaseGeometry` keeps the buffer instead of destroying it. A buffer released in the current frame is not taken in that frame. `shutdown` destroys the kept buffers.
- Other backends: one immutable buffer per geometry, as before.
- `tests/tests.cpp`: `ui_spare_buffers`.

## Why this way
You restored the check for buffer allocations on purpose, so I did not touch it. With reuse every real allocation is still checked, and the frame has none. I found no shared pool of GPU buffers in `engine/gfx` or `engine/render` to reuse, so the list lives in the UI renderer.

## Risk
- UI geometry buffers on GL are now `Usage::Dynamic` and rounded up to a size class: up to 2x the bytes of one geometry, plus at most 256 kept buffers per kind.
- A geometry never reads a buffer that an earlier draw of the same frame used: the frame counter in `beginFrame` guards that.
- After a WebGL context restore the platform calls the shutdown callback, which destroys the kept buffers with the rest of the UI.

## Tests
Match on map 0, spectator, seed 3, 45 s. Before = main at e171e29dc, after = this branch. 3 runs each, interleaved, median.

**Frame rate, fps**

| Device | Before | After | Change |
|---|---|---|---|
| Galaxy S7, Chrome | 13.2 | 17.7 | +34% |
| OnePlus Nord 2, Chrome | 25.1 | 38.0 | +51% |
| iPhone 8, Safari | 12.8 | same | same |
| iPad, Safari | 55.2 | same | same |

**95th percentile frame, ms**

| Device | Before | After | Change |
|---|---|---|---|
| Galaxy S7, Chrome | 184 | 84 | -54% (2.2x faster) |
| OnePlus Nord 2, Chrome | 135 | 34 | -75% (4.0x faster) |
| iPad, Safari | 23 | same | same |

On the iPhone 8 the 95th percentile varies between runs of one build (84 to 169 ms before, 113 to 179 ms after), so it has no row.

**Client stages on the Galaxy S7, ms per frame (`CLIENT_PROFILE`)**

| Stage | Before | After | Change |
|---|---|---|---|
| hud | 16.3 | 1.6 | -90% (10x faster) |
| sim | 10.5 | 6.6 | -37% |
| total | 71.9 | 52.9 | -26% |

✅ Picture: desktop Chrome screenshots of both builds show the same resource bar, buttons and minimap.
✅ Fork CI, Linux x64 gcc with `-Werror`: `aiverse_tests` and `aiverse_ui` build, the tests pass with the new `ui_spare_buffers`.
✅ Fork CI, Web (Emscripten) + Chromium: passes.
⚪ WebGL context loss and restore with kept buffers: not run on a device.
⚪ MSVC, clang, MinGW, macOS, native Android: not run. Native GL and GLES take the new path too and were not run. Vulkan, Metal and Direct3D keep the old path.

Code commit 3a54f84fb.
