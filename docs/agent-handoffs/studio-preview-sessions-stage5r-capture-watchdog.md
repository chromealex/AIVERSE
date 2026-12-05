# Stage 5r — native capture watchdog and ordered heartbeat

2026-12-05; branch `feature/studio-preview-sessions`; implementation `dca81bb709ba4bf966a67e205829d7d2aae1cce6`; parent `9b0c03fe2041333341383e8ac755f14aa59fb62b`.

## Changes
- `apps/studio-native/StudioHost.cpp`
- `apps/studio-native/StudioHost.h`
- `apps/studio-native/StudioSceneCaptureGeneration.h`
- `apps/studio-native/tests/StudioSceneCaptureGenerationTests.cpp`
- `apps/studio-web/src/bridge.ts`
- `apps/studio-web/src/components/ViewportPlaceholder.tsx`
- `apps/studio-web/src/panels/PreviewInputSettings.tsx`
- `apps/studio-web/src/sceneInputQueue.ts`
- `apps/studio-web/src/types.ts`
- `apps/studio-web/tests/bridge.test.mjs`
- `apps/studio-web/tests/sceneInputQueue.test.mjs`
- `docs/features/studio-preview-sessions.json`
- `docs/studio-preview-sessions.md`
- `skills/workflow/aiverse-editor-extension/SKILL.md`
- `tools/studio/test_scene_tools.py`

The native composite Scene capture generation records last admitted activity against a steady monotonic clock. After 4000 ms without accepted activity the watchdog retires its generation and calls the existing full capture cancellation path (rollback active stroke, clear pointer/gizmo/touch/pad and shortcut state). The UI tick and admission path check expiry before accepting late input. Wrong owner, wrong generation and repeated sequences do not extend the lease. Focused HTML5 Scene schedules lease-only heartbeat every 500 ms when the FIFO is idle, including stationary gestures. Heartbeat uses the existing 1500 ms physical RPC deadline, has no action payload, does not acquire a lease or automatically reacquire after rejection, and is ordered with all other samples. The native host checks surface availability before physical action and heartbeat. Added process-lifetime heartbeat and watchdog expiration counters to Scene InputFlow diagnostics. No new history, persistence, SDK package privileges or gameplay input implementation. The heartbeat is a composite Studio shell protocol addition; use matching native and web bundles.

## Verification
- Actual `git ls-remote https://github.com/chromealex/AIVERSE.git refs/heads/feature/studio-preview-sessions`: FAIL exit 128 (Could not resolve host: github.com).
- Actual isolated GCC 14.2.0 and Clang 17.0.0: compiled and executed `StudioSceneCaptureGenerationTests.cpp` with `-std=c++20 -O2 -DNDEBUG -Wall -Wextra -Werror -I.`: PASS on both compilers. Includes compile-time and executable checks of generation, recovery/counters, stationary heartbeat, exact expiration boundary, invalid owner/generation/sequence, and no repeated expiry.
- Actual Node.js v22.16.0: `node --experimental-strip-types --test tests/sceneInputQueue.test.mjs`: 14/14 PASS. `node --experimental-strip-types --test tests/bridge.test.mjs`: 20/20 PASS. Both isolated test executions, no failures or skipped tests. Bridge fixture uses fake host/timers; queue uses deferred acknowledgements. Existing 256-gesture stress remains covered.
- Actual TypeScript 5.8.3: `tsc --strict --noUnusedLocals --noUnusedParameters --target ES2022 --module ESNext --noEmit src/sceneInputQueue.ts`: PASS.
- Exact `git hash-object` output matched six committed blobs:
  - `apps/studio-native/StudioSceneCaptureGeneration.h`: d9de8bbf7c40d42968c39077a54e3bd275522cb3
  - `apps/studio-native/tests/StudioSceneCaptureGenerationTests.cpp`: 7517699ab55f06d40df154aa36b385dd28a76403
  - `apps/studio-web/src/sceneInputQueue.ts`: 9382b901f07effdb3802b42ecf94422d8c6f5744
  - `apps/studio-web/tests/sceneInputQueue.test.mjs`: 99c9f86bf9d9e2d2b4ea6f3bcac5b989bf0c2975
  - `apps/studio-web/src/bridge.ts`: 6094de006cbcd59324ec43a1879ac160dfb9d279
  - `apps/studio-web/tests/bridge.test.mjs`: b726735a0cc8868373da690963de978bbd760b0d
- Linked native StudioHost, React/Vite full typecheck/build, full npm test:web, CMake/CTest, Python source contracts, skill catalog, real WebView, device, Undo/Redo, Hospital SDK and GPU: NOT RUN. GitHub API committed and advanced the branch without force; no merge to main, release or SDK pin.

## Remaining
500 ms and 4000 ms are chosen initial policy, not hardware measurements. Watchdog runs on the native UI thread; if that thread stalls, cancellation is deferred until execution resumes, with pre-admission expiry rejecting late input. It cannot undo a completed action. The isolated native regression tests the lease helper, not actual MapDoc rollback or render-thread behavior. Validate stationary gizmo/brush/touch/pivot beyond the lease interval, actual bridge loss, focus/window transfer, UI stall, cancellation and single Undo/Redo on a matching native/web build. Next prioritize integrated QA, including unified CTest runner, web suite and skill catalog, Studio/Hospital independent preview GPU/package acceptance, and the merged-tree Mac quick gate before squash into main. Do not mark the feature ready from isolated tests alone.
