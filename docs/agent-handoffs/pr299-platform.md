# PR 299 platform verification

On 83649fff4548046e2f7a4a77b0e36e3f60152c85 the fresh Emscripten Release build completed. docs/evidence/pr299-web.json and its log show an unrequested context loss and successful recovery before the first map frame. The cold-start assertion expected zero restores and timed out. Repeat both browser profiles against the same hashed files without changing the checks.

At b4d265329 the unchanged browser run again restored a context before first load and failed its exact counter assertion (docs/evidence/pr299-web-retry.json). A diagnostic relink with exception messages then forced another context loss after real terrain draws. It reproduced a GameView reload logic_error about a foreign presentation device. Keep that rejection while the view is live or shutdown has failed. Clear the completed binding and avoid deleting invalid GL objects after restore. Verify a second, distinct FakeDevice and rerun both Chrome profiles.
