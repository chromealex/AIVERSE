# Stage 5o — idle recovery, device reset and admission diagnostics

2026-12-05; branch `feature/studio-preview-sessions`; implementation `5e8f9bc7def2339d5c913323c3b6ec84c7c5bd0e`; edge hardening `a702fa64047870beb51a47ea7e696755a722d6a4`; parent `7fa17fe85cd22587c0b985df3b1fcea15a40c333`.

## Changes
- `apps/studio-native/StudioHost.cpp`
- `apps/studio-native/StudioSceneCaptureGeneration.h`
- `apps/studio-native/tests/StudioSceneCaptureGenerationTests.cpp`
- `apps/studio-web/src/components/ViewportPlaceholder.tsx`
- `apps/studio-web/src/panels/PreviewInputSettings.tsx`
- `apps/studio-web/src/types.ts`
- `docs/features/studio-preview-sessions.json`
- `docs/studio-preview-sessions.md`
- `skills/workflow/aiverse-editor-extension/SKILL.md`
- `tools/studio/test_scene_tools.py`

Focused owning/idle WebView may acquire a fresh idle generation after rejection using native recovery hints and compare-and-swap. Recovery cannot transfer another WebView's active lease and never replays the rejected sample. Client resets held navigation and shortcut edges, pointer IDs, DOM capture, and pad acquisition; neutral pad baseline required. Blur and Escape retire local pending state; late key-up or repeat without a local press is ignored. Overflow marker survives consecutive queued cancellation requests. Native helper records saturating process-lifetime counters (acquire, retire, admission accept/reject, owner conflicts, stale generation, reordered/replayed, unavailable, malformed, validated overflow, recovery). Optional `captureDiagnostics` in existing `studio.sceneInput.get` and collapsible read-only diagnostics in Studio camera navigation settings. No owner handle/raw input/project path in diagnostics. Programmatic/legacy APIs, Game input, SDK and persistence unchanged.

## Verification
- Actual container command `git ls-remote https://github.com/chromealex/AIVERSE.git refs/heads/feature/studio-preview-sessions`: FAIL, exit 128 (Could not resolve host: github.com).
- Exact Git blob checks of `apps/studio-native/StudioSceneCaptureGeneration.h` (402f269e26649669b54f365f10d7931c1ce5835f) and `apps/studio-native/tests/StudioSceneCaptureGenerationTests.cpp` (5da69b288c36b514d3abc565dd5ce8a6eb74708a): PASS, 2/2.
- Actual isolated `g++` 14.2.0 and `clang++` 17.0.0 each ran `-std=c++20 -DNDEBUG -Wall -Wextra -Werror -fsyntax-only -I. apps/studio-native/tests/StudioSceneCaptureGenerationTests.cpp`: PASS, including original generation regression plus recovery/counter assertions. No linked executable run.
- Evaluated 10 implementation and 5 edge-hardening equivalent static source predicates: PASS, 15/15. Not execution of Python unittest or native Studio.
- CMake, CTest, linked StudioHost, Python source contracts, TypeScript/Vite, skill catalog, real keyboard/touch/pad/Undo/WebView/GPU: NOT RUN. GitHub API committed and advanced branch without force. No merge to main, release or SDK pin.

## Remaining
Diagnostics count admission events, not successful authored actions. Overflow count covers generation-validated notifications only, not overflow before acquisition or notifications lost by transport failure. Recovery deliberately discards failed input and does not retry transport errors blindly; a new action may be required. Recovery/renewal is scoped to native WebView identity, not authentication of elements within the same DOM. Actual pointer-capture release timing and focus/device changes must be exercised in browser. Next: extract queue/recovery state into a dependency-light testable adapter and add deterministic async bridge tests for blur/acquire/renew/recover, queued cancellation ACK, overflow, transport failure, held shortcut and pad neutral acquisition. Run unified focused native and web suites, actual Studio/Hospital preview and Mac GPU acceptance, then merged-tree quick gate before squash into main.
