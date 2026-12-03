# Skip glGetError on per-frame GL uploads on WebGL

PR 297. WebGL `getError` is a synchronous round trip to the browser's GPU process. Three callers reach it every frame: the minimap and the particle slots through the void `updateTexture` (4 calls per upload), and the UI geometry through `createBuffer` (2 calls per buffer). In a Chrome CPU profile it was 77% of the engine's frame callback.

Implementation paths: engine/gfx/gl/GfxGL.cpp.

- `kCheckFrameUploadErrors` is false under `__EMSCRIPTEN__` and true elsewhere.
- The body of `updateTextureRegion` moved to `uploadRegion(h, u, checked)`. The bool `updateTextureRegion` calls it checked, as before. The void `updateTexture` calls it with the constant; its callers never used a result, and argument validation still runs.
- `createBuffer` skips the drain and the check with the same constant. The `if(!b.id)` test stays, and Emscripten returns id 0 when the browser creates no buffer.
- Context loss on web arrives through the `webglcontextlost` event in `PlatformWeb.cpp`.

Verification at 86678c5ae (built before a comment-only amend): Web Release build on Windows 11 (emsdk 6.0.13), skirmish map 0, `--spectate`, `AIVERSE_TERRAIN=medium`, 45 s.
- OnePlus Nord 2 (Chrome, Mali-G77), 3 runs each, interleaved: main 11.0 fps (10.0-12.4), frame callback 88 ms; this branch 22.5 fps (22.2-22.9), 42 ms.
- iPad A16 (Safari): 18.0 fps (2 runs) against 17.5 on main. `getError` costs nothing measurable in Safari.
- Local test build (these lines plus the touch detection, the GPU name, a render scale and a `glGetError` counter), Nord 2, 3 runs each:
  - all checks as on main: 12.1 fps with the mobile tiers, 10.4 fps with the desktop tiers, about 215 `getError` calls per second;
  - checks kept on `createBuffer` only: 24.2 fps, about 90 calls per second;
  - no checks on the two paths (this change): 36.2 fps with the mobile tiers, 21.9 fps with the desktop tiers, 0.3 calls per second;
  - no checks at all in `GfxGL.cpp`: 35.9 fps.
- `platform/web/smoke.mjs` (headless Chromium on SwiftShader): the same result as main; the frame shows the minimap, the UI and particles.

Fork CI (VirtualMaestro/AIVERSE run 47106407317): Linux x64 gcc build with -Werror and all non-GPU CTest entries passed. Android: the NDK arm64 native library compiled; the APK step did not finish in two attempts (Maven answered 429, then the hosted runner lost communication), so the emulator smoke did not run.

Not run: Firefox, desktop browsers with this branch, Android emulator smoke, macOS, Windows native builds. Risks on web:
- A GL error on these two paths is no longer attributed to the call; the next checked section drains it and logs it once as a stale error.
- An out-of-memory `glBufferData` returns a valid handle.
- The per-frame drain used to clear errors raised by any other GL call once a frame. They now stay queued until the next drain, and the two checks that do not drain first (`beginRenderTargets`, the MSAA resolve in `endPass`) would see them.
