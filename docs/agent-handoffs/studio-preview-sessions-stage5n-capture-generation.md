# Stage 5n — capture generation and ordered physical input

2026-12-05; branch `feature/studio-preview-sessions`; implementation `fe0d11c2bee6f46d84067c556c3e44343a8696c2`; queue hardening `78c2e53e0ca6ba278a2935c2e1034c73b93d7ce3`; parent `c7906dcf65bed6efd4e125d0ecd77936a12e9393`.

## Changes
- `apps/studio-native/CMakeLists.txt`
- `apps/studio-native/StudioHost.cpp`
- `apps/studio-native/StudioHost.h`
- `apps/studio-native/StudioSceneCaptureGeneration.h`
- `apps/studio-native/tests/StudioSceneCaptureGenerationTests.cpp`
- `apps/studio-web/src/components/ViewportPlaceholder.tsx`
- `apps/studio-web/src/types.ts`
- `docs/features/studio-preview-sessions.json`
- `docs/studio-preview-sessions.md`
- `skills/workflow/aiverse-editor-extension/SKILL.md`
- `tools/studio/test_scene_tools.py`

Native `StudioSceneCaptureGeneration` grants monotonic decimal-string generation IDs bound to the real focused WebView sender; strictly increasing sequence numbers reject replay, wrong generation, wrong owner and out-of-order input before any native action or cancellation. Fresh pointer down/first touch renews its generation; native cancellation retires it. Same-owner idle renewal preserves held pivot state. All composite physical Scene inputs (pointer, key, touch, wheel, keyboard tick and pad) share the bounded ordered FIFO and acquisition handshake `sceneCaptureAcquire`. Local queue epochs discard superseded asynchronous acquisition work; cancellation acknowledgement does not discard a following fresh gesture. No retry or automatic reacquisition on release/update; Escape drops unsent earlier work. Native OS input, existing explicit programmatic/legacy handle commands, independent Preview API, SDK and Game input unchanged. The physical composite Scene protocol requires a new shell bundle matching the native host; old generation-less physical packets are rejected. This is input admission, not a new authentication or history mechanism.

## Verification
- Actual container command `git ls-remote https://github.com/chromealex/AIVERSE.git refs/heads/feature/studio-preview-sessions`: FAIL, exit 128 (Could not resolve host: github.com).
- Exact Git blob checks for `apps/studio-native/StudioSceneCaptureGeneration.h` (053090be885ab48baccb5f2fdd440c9b783391ba) and `apps/studio-native/tests/StudioSceneCaptureGenerationTests.cpp` (9378b995ee57b63dd5f6afb62c078f63b4b76c07): PASS, 2/2.
- On those exact isolated source files, `g++` 14.2.0 and `clang++` 17.0.0 each ran `-std=c++20 -DNDEBUG -Wall -Wextra -Werror -fsyntax-only -I. apps/studio-native/tests/StudioSceneCaptureGenerationTests.cpp`: PASS, including compile-time regression for same-owner renewal, old/replayed sequence, retirement, and owner transfer. No linked executable run.
- Evaluated seven implementation and four queue-hardening equivalent static source predicates: PASS, 11/11. This is not execution of Python unittest or native Studio.
- CMake, CTest, linked StudioHost, Python source contracts, TypeScript/Vite, skill catalog, real focus/touch/pad/Undo/WebView/GPU: NOT RUN. GitHub API committed and advanced the branch without force. No merge to main, release or SDK pin.

## Remaining
A stale first action following an unobserved native retirement may be discarded, requiring fresh input; rejected actions are intentionally not replayed. A command already processed before cancellation cannot be recalled. Native generation checks do not authenticate DOM elements inside a trusted WebView. Validate old bundle rejection, acquire/blur/acquire ordering, duplicate release, pointer ID reuse, new gesture after cancellation acknowledgement, wheel/tick ordering, real focus transfer, Escape during acquisition, queue overflow, renderer/document change and neutral pad acquisition on actual platforms. Run focused CTest including `studio_scene_capture_generation`, build the matching Studio web/native bundles, and run independent Preview GPU/package/ownership and merged-tree Mac quick gate before squash into main.
