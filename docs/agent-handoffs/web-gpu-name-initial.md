# Read the real GPU name on WebGL

PR 296. Browsers mask `GL_RENDERER` ("WebKit WebGL" in Chrome), so `Device::info().name` never matched the weak mobile GPU list in `engine/gfx/GpuTier.h` on web.

Implementation paths: engine/gfx/gl/GfxGL.cpp.

- Under `__EMSCRIPTEN__` the `GLDevice` constructor enables `WEBGL_debug_renderer_info` and reads `UNMASKED_RENDERER_WEBGL` (0x9246). When the browser does not offer the extension the masked name stays, as before.
- The quality defaults read the weak list only for a touch device, so on phones the tiers change only together with the touch detection of PR 295. There is no code dependency.
- The `llvmpipe` / `SwiftShader` test in the quality defaults does not depend on touch. Software-rendered Chrome now reports SwiftShader in the name, so it gets the Low tiers those defaults already intend for it. That includes `platform/web/smoke.mjs`.

Verification at 376621371: Web Release build on Windows 11 (emsdk 6.0.13), skirmish map 0, `--spectate`, `AIVERSE_TERRAIN=medium`, 45 s, 3 runs on a OnePlus Nord 2 in Chrome: 10.4 fps (9.9-10.7). Main on the same phone: 12.3 fps (10.1-12.9) earlier in the same session and 10.4 fps in the morning session; the runs of this branch came last and were not interleaved.

The same lines in a local test build that also has the touch detection, a render scale and a log line for the name, Chrome on a Galaxy S7:
- with them: `[gfx] GLES3 Mali-T880 / OpenGL ES 3.0 (WebGL 2.0 (OpenGL ES 3.0 Chromium))`, the weak list matches, the match runs (10 fps);
- name left masked: `[gfx] GLES3 WebKit WebGL / ...`, no match, the WebGL2 context is lost on the first map frame (2 of 2 runs).
Names seen through the extension: `ANGLE (ARM, Mali-G77 MC9, OpenGL ES 3.2)` (Nord 2), `Mali-T880` (S7), `Apple GPU` (Safari on iOS), `ANGLE (NVIDIA, NVIDIA GeForce RTX 4080 Laptop GPU ... Direct3D11 ...)` (Chrome on Windows).

iPad A16 (Safari, name `Apple GPU`): 17.3 fps against 17.5 on main, 3 runs each.

`platform/web/smoke.mjs` (headless Chromium on SwiftShader): the same result as main, the frame is drawn. The slow-frame line of the first map frame no longer lists `reflection.water` (1107 ms against 1618 ms on main), which matches the Low tiers.

Fork CI (VirtualMaestro/AIVERSE run 47098820643): Linux x64 gcc build with -Werror and all non-GPU CTest entries passed. The Android APK built; the emulator smoke step failed once with "app died after launch". The change is not compiled on Android, and the same step passed for PR 295 on the same base, so it was not rerun.

Not run: this branch alone on the S7, Firefox, Linux, Android, macOS, Windows native builds.
