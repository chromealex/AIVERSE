# PR 299 platform verification

On 83649fff4548046e2f7a4a77b0e36e3f60152c85 the fresh Emscripten Release build completed. docs/evidence/pr299-web.json and its log show an unrequested context loss and successful recovery before the first map frame. The cold-start assertion expected zero restores and timed out. Repeat both browser profiles against the same hashed files without changing the checks.

At b4d265329 the unchanged browser run again restored a context before first load and failed its exact counter assertion (docs/evidence/pr299-web-retry.json). A diagnostic relink with exception messages then forced another context loss after real terrain draws. It reproduced a GameView reload logic_error about a foreign presentation device. Keep that rejection while the view is live or shutdown has failed. Clear the completed binding and avoid deleting invalid GL objects after restore. Verify a second, distinct FakeDevice and rerun both Chrome profiles.

### View lifetime fix
81586c3c07436bb9039fd3e1a1fe6aaa4b7cdb6f changes engine/view/game/GameView.cpp, engine/platform/web/PlatformWeb.cpp and tests/deferred_loading.cpp. The diagnostic exception was GameView rejecting a new device after successful teardown. Keep both the live-owner and idle-failure refusal, then release the view lease and pointer at the end of shutdown. Storage completing during context loss now defers initialization. git diff --check passed. Next run the two-device native test and WebGL loss and restoration.

The 1210abb5b build again observed an unsolicited loss before the first map frame (docs/evidence/pr299-web-lifetime.json). Recording the initial generation separately showed successful recovery after a second, deliberate loss and a reload. The console still contained 228 invalid deletes, so this attempt is not accepted. Next require balanced loss and restore events, exactly one additional forced restoration and renewed terrain draws, with INVALID_OPERATION included as a hard failure.

### Recheck after construction sync
6a2268affebb15c95aac8d7d28eb6f5b07884f6f records docs/evidence/pr299-web-main.json. Chrome Release skirmish cold, restored and reloaded terrain draw counts were 24, 60, 20 in each profile. Each forced loss was followed by one restoration. See docs/evidence/pr299-views for scripts and captures. Touch is emulated.
6159ecfca64fc44d3fb8ec1f7fc70410cfabeaee records docs/evidence/pr299-platform-main.json. API 26 NDK syntax both ways, iOS 15 generated Xcode target, job limits, synthetic Windows SDK/serial selection, Release and browser probes passed. A host child-process fixture used the Android exit branches with simulated devices. Each of six combinations exited 0 twenty times. Failed waits retained the owners and skipped exit handlers. Timings include spawn, exclude driver cost. This is not a physical S7 exit test.
Gallery and closeups under docs/evidence/pr299-views are historical M3 Ultra readbacks from 5e0c8f102 before the binding-order repair. Oak is the isolated leaf from the original mesh. Browser museum is the pinned site version, not a new production publication. Next verify asset hashes and registration, then run strict checks after the full gate.

### Museum asset integrity
2469e8c59f37f344f6a9bc04e08d6fb8f44546f4 records docs/evidence/pr299-site-registration.json. Local and hosted CTest metadata matched. A direct comparison failed for index.html because tools/site/web_demos.py versions it. Verify both the raw hash via unversioned_index and exact reapplication of versioned_index, plus unchanged bytes for the other 79 files.
