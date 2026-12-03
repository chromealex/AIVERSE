# PR 299 platform verification

On 83649fff4548046e2f7a4a77b0e36e3f60152c85 the fresh Emscripten Release build completed. docs/evidence/pr299-web.json and its log show an unrequested context loss and successful recovery before the first map frame. The cold-start assertion expected zero restores and timed out. Repeat both browser profiles against the same hashed files without changing the checks.
