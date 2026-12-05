# Stage 5q — bounded physical input RPC and device gates

2026-12-05; branch `feature/studio-preview-sessions`; implementation `b0fa25d4baf60f67ad292f16c2eae7da638591d1`; parent `7c70b517e0406ba5256a350ece31d4d62df5a705`.

## Changes
- `apps/studio-native/CMakeLists.txt`
- `apps/studio-web/package.json`
- `apps/studio-web/src/bridge.ts`
- `apps/studio-web/src/components/ViewportPlaceholder.tsx`
- `apps/studio-web/src/sceneInputDevices.ts`
- `apps/studio-web/tests/bridge.test.mjs`
- `apps/studio-web/tests/sceneInputDevices.test.mjs`
- `apps/studio-web/tests/sceneInputQueue.test.mjs`
- `docs/features/studio-preview-sessions.json`
- `docs/studio-preview-sessions.md`
- `skills/workflow/aiverse-editor-extension/SKILL.md`
- `tools/studio/test_scene_tools.py`

Physical Scene RPC kinds alone have a 1500 ms reply deadline. The pending RPC entry is deleted before rejecting; late replies are ignored. The existing queue failure path best-effort cancels a known generation, with the same bounded deadline. No automatic replay, no guessing of unknown generations. Programmatic viewport operations, interactive native dialogs and long-running shared RPC behavior are unchanged. Extracted pressed-edge and neutral-pad acquisition state into dependency-light `sceneInputDevices.ts` and connected it to the React viewport. Fresh pointer/touch capture resets pad acquisition; invalid physical values and controller changes require neutral acquisition. Existing native InputFlow remains the action owner. Added timeout tests exercising actual bridge source with mocked host/timers, device fixtures, and 256-gesture/1024-RPC deterministic queue stress. Integrated into npm and CTest. No native protocol, SDK, Game, permissions, persistence or history change.

## Verification
- Actual `git ls-remote https://github.com/chromealex/AIVERSE.git refs/heads/feature/studio-preview-sessions`: FAIL exit 128 (Could not resolve host: github.com).
- Actual isolated Node.js v22.16.0: `node --experimental-strip-types --test tests/sceneInputQueue.test.mjs tests/sceneInputDevices.test.mjs tests/bridge.test.mjs`: PASS 34/34; 0 failed/cancelled/skipped; 19 bridge, 11 queue, 4 device. Stress fixture completed 256 gestures and 1024 requests, without reset. Fake timers and controlled replies, not hardware latency measurements.
- Actual TypeScript 5.8.3: `tsc --strict --noUnusedLocals --noUnusedParameters --target ES2022 --module ESNext --noEmit src/sceneInputQueue.ts src/sceneInputDevices.ts`: PASS.
- Actual `git hash-object` results compared with fetched committed blobs, all six match:
  - `src/bridge.ts`: 4d51521c31f54398e5efa15eb392068b5614a47a
  - `tests/bridge.test.mjs`: 6431c89f375cf267603ec68b10699d8acd5889f1
  - `src/sceneInputQueue.ts`: 4e5a5468f88f0e220f4f3eb3b5d69e7fd3c6d794
  - `tests/sceneInputQueue.test.mjs`: eda6271be76d9e2cb303536ad5fdece59e2f6122
  - `src/sceneInputDevices.ts`: 1c3e90e12f68ead507c1be556e37ed3ad074f832
  - `tests/sceneInputDevices.test.mjs`: 7461d818975edde8a1b4d27f8418842b5337f78a
  Paths above relative to apps/studio-web.
- Full React TypeScript 5.9/Vite, npm test:web, CMake/CTest, Python source contracts, skill catalog, native Studio, real focus/device/Undo and GPU: NOT RUN. GitHub API committed and advanced branch without force. No merge to main, release or SDK pin.

## Remaining
1500 ms is a chosen initial deadline, not a measured platform-specific optimum. A timed-out request may have already executed natively; cancellation is best effort. If the bridge is completely unavailable, local FIFO drains but remote capture cannot be guaranteed to retire until native lifecycle reconciliation or a fresh focused recovery. The first action after an unknown lease can be discarded to recover safely. Actual WebView timer scheduling and controller hardware are not simulated by the fixture. Next: native lease liveness/watchdog with explicit heartbeat semantics while held, ensuring stationary gestures are not spuriously cancelled; verify native timeout diagnostics and recovery under real focus/transport loss. Then full matching native/web build, focused CTest, Studio/Hospital hardware and GPU acceptance and merged-tree Mac quick gate before squash into main.
