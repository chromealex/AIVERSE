# Detect phones and tablets at web start

PR 295. On web `platform::isTouchDevice()` became true only in the first touch event, after `GameClient::init` had already picked the quality tiers, so phones and tablets got the desktop tiers.

Implementation paths: engine/platform/web/PlatformWeb.cpp, apps/client/GameClient.cpp.

- `run()` sets the touch state when `navigator.maxTouchPoints > 0` and the primary pointer is coarse. A touch laptop has a fine primary pointer and stays a desktop until its first touch event, as before.
- With the touch state known at init, the hardware shadow compare branch in `GameClient::init` would switch on for WebGL for the first time. It stays off there unless `AIVERSE_HW_SHADOW=1`: in a local test build Chrome on ANGLE D3D11 drew no sun shadow with it, and Chrome on a Mali-G77 ran at 8.2 fps against 11.2. Other platforms are unchanged.

Verification at 416016d21: Web Release build with `aiversebuild` inputs on Windows 11 (emsdk 6.0.13), skirmish map 0, `--spectate`, `AIVERSE_TERRAIN=medium`, 45 s, 3 runs each.
- OnePlus Nord 2 (Chrome, Mali-G77): main 12.3 fps (10.1-12.9), this branch 11.2 fps (11.1-11.3).
- iPad A16 (Safari): main 17.5 fps (17.3-17.6), this branch 21.6 fps (21.3-21.6).
- Galaxy S7 (Chrome, Mali-T880): main and this branch both lose the WebGL2 context on the first map frame. The GPU name is still masked there, so the weak GPU tier cannot apply.

`platform/web/smoke.mjs` (headless Chromium on SwiftShader, no touch) gives the same result on main and on this branch: the frame is drawn, and the only console error is the `[pack] mounted` line of a packed build, which main logs too.

Fork CI (VirtualMaestro/AIVERSE run 47098810810): Linux x64 gcc build with -Werror and all non-GPU CTest entries passed. The Android APK built and passed the emulator smoke step.

Not run: an iPhone with this build, desktop browsers with touch, a touch laptop, Linux, Android, macOS, Windows native builds. The non-web branch of the `GameClient.cpp` change keeps the old condition.
