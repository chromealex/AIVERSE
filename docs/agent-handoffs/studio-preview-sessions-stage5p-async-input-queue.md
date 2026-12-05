# Stage 5p — deterministic asynchronous Scene input queue

2026-12-05; branch `feature/studio-preview-sessions`; implementation `5944484769e4aa4b339e695beb3dc46b5a603f81`; parent `0b2afe7f7b89f03c0f6bd3be223c78587fa7201f`.

## Changes
- `apps/studio-native/CMakeLists.txt`
- `apps/studio-web/package.json`
- `apps/studio-web/src/components/ViewportPlaceholder.tsx`
- `apps/studio-web/src/sceneInputQueue.ts`
- `apps/studio-web/tests/sceneInputQueue.test.mjs`
- `docs/features/studio-preview-sessions.json`
- `docs/studio-preview-sessions.md`
- `skills/workflow/aiverse-editor-extension/SKILL.md`
- `tools/studio/test_scene_tools.py`

Extracted the existing composite transport FIFO, lease, sequence, local epoch, acquisition/recovery, cancellation and failure handling into dependency-light TypeScript `SceneInputQueue<S>`. The React viewport uses one instance, passing bridge RPC, physical reset, DOM focus eligibility and result/error callbacks. There is no second input-action resolver: native InputFlow retains all action and document ownership. The queue stays bounded at 128 pending samples, preserves an already queued cancel/overflow marker during Escape supersession, fences stale acknowledgements, does not acquire on orphan move/release, and never replays a rejected physical sample. On transport failure it best-effort cancels a known lease with the next sequence; an unknown generation is never guessed. No native protocol, SDK, Game, permissions, persistence or history change. New deferred-bridge fixture is in npm test:scene/test:web and ordinary CTest inventory as `studio_scene_input_queue` when Node is available.

## Verification
- Actual container command `git ls-remote https://github.com/chromealex/AIVERSE.git refs/heads/feature/studio-preview-sessions`: FAIL, exit 128 (Could not resolve host: github.com).
- Actual isolated TypeScript 5.8.3: `tsc --strict --noUnusedLocals --noUnusedParameters --target ES2022 --module ESNext --noEmit src/sceneInputQueue.ts`: PASS.
- Actual isolated Node.js v22.16.0: `node --experimental-strip-types --test tests/sceneInputQueue.test.mjs`: PASS, 10 passed / 0 failed / 0 skipped. The exact adapter and test files were copied from the candidate into an isolated fixture; `git hash-object` output matched the committed GitHub blob IDs `4e5a5468f88f0e220f4f3eb3b5d69e7fd3c6d794` and `d1b9b3911ed78cb2db4a794ab1166dbf569d5789` (2/2). These are actual executed async tests, not a native-host/WebView integration test.
- Full React TypeScript 5.9/Vite, npm test:web, CMake/CTest, Python source contracts, skill catalog, native Studio/InputFlow, real DOM/device/focus/Undo and GPU: NOT RUN. No matching host/web bundle built. GitHub API committed and advanced branch without force; no merge to main, release or SDK pin.

## Remaining
The isolated transport fixture does not test actual native admission, WebView transport delivery or React pointer-capture/keyboard/pad reset. The tests use controllable promises, not timeouts or real devices. A lost response after native action execution cannot undo that action; the queue deliberately avoids replay. A transport that never settles may still block the FIFO, because the shared bridge has no RPC timeout. Next: design bounded input-specific timeout and recovery without changing shared long-running RPC semantics; extract/test held shortcut edges and neutral pad acquisition, then run full matching native/web suites, hardware focus/Undo and independent Studio/Hospital preview GPU/package acceptance. Merged-tree Mac quick gate remains mandatory before squash into main.
