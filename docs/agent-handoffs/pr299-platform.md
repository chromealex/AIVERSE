# PR 299 platform verification

On 83649fff4548046e2f7a4a77b0e36e3f60152c85 the fresh Emscripten Release build completed. docs/evidence/pr299-web.json and its log show an unrequested context loss and successful recovery before the first map frame. The cold-start assertion expected zero restores and timed out. Repeat both browser profiles against the same hashed files without changing the checks.

At b4d265329 the unchanged browser run again restored a context before first load and failed its exact counter assertion (docs/evidence/pr299-web-retry.json). A diagnostic relink with exception messages then forced another context loss after real terrain draws. It reproduced a GameView reload logic_error about a foreign presentation device. Keep that rejection while the view is live or shutdown has failed. Clear the completed binding and avoid deleting invalid GL objects after restore. Verify a second, distinct FakeDevice and rerun both Chrome profiles.

### View lifetime fix
81586c3c07436bb9039fd3e1a1fe6aaa4b7cdb6f changes engine/view/game/GameView.cpp, engine/platform/web/PlatformWeb.cpp and tests/deferred_loading.cpp. The diagnostic exception was GameView rejecting a new device after successful teardown. Keep both the live-owner and idle-failure refusal, then release the view lease and pointer at the end of shutdown. Storage completing during context loss now defers initialization. git diff --check passed. Next run the two-device native test and WebGL loss and restoration.

The 1210abb5b build again observed an unsolicited loss before the first map frame (docs/evidence/pr299-web-lifetime.json). Recording the initial generation separately showed successful recovery after a second, deliberate loss and a reload. The console still contained 228 invalid deletes, so this attempt is not accepted. Next require balanced loss and restore events, exactly one additional forced restoration and renewed terrain draws, with INVALID_OPERATION included as a hard failure.
