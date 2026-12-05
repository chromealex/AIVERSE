# Studio native preview sessions — stage 2a

Implementation [e50a5159](https://github.com/chromealex/AIVERSE/commit/e50a5159f7f9899ec9bc765ae0385571782808a1), portability/lifetime correction [0c45da40](https://github.com/chromealex/AIVERSE/commit/0c45da4044da7aecf1e9a106f497377eafd0d829). Branch feature/studio-preview-sessions.

## Implementation

- `StudioPreviewRenderer.h/.cpp` in apps/studio-native implements two bounded render slots on the existing render-owner thread. Each slot lazily creates its own StudioScene from a trusted host-supplied offscreen gfx::Device factory, reusing the existing Renderer3D, model streamer, map capture and PRISMA. A different session or document discards the old context only after idle. The source is an immutable MapDoc snapshot provided by the host; path and revision must match the frame ticket. No caller-supplied file loader.
- `StudioScene.h/.cpp`: offscreen readback pumping, explicit resource-idle query. `SceneScreenshotOptions.h`: internal orthographic override, without changing existing screenshot request parsing.
- `StudioPreviewReadback.h`: thread-safe single-completion mailbox, exact dimensions and RGBA byte count, no raw renderer pointer in callback. Stale generations are discarded by the Stage 1 registry after retirement. Shutdown stops submissions and refuses to release unsafe GPU owners; destructor quarantines the entire unsafe slot if the owner fails to complete shutdown.
- `apps/studio-native/CMakeLists.txt` includes the renderer adapter in Studio and registers the portable readback test.

## Actual verification

Focused Linux Release compilation and execution of the exact committed readback header, test source and TestCheck.h:
```sh
c++ -std=c++20 -O2 -DNDEBUG -Wall -Wextra -Werror -pthread -I. apps/studio-native/tests/StudioPreviewReadbackTests.cpp -o "$PREVIEW_TEST"
"$PREVIEW_TEST"
clang++ -std=c++20 -O2 -DNDEBUG -Wall -Wextra -Werror -pthread -I. apps/studio-native/tests/StudioPreviewReadbackTests.cpp -o "$PREVIEW_TEST"
"$PREVIEW_TEST"
```
At e50a5159, GCC passed but Clang rejected nested Result default emplace. At 0c45da40 both returned `Studio preview readback contract PASS`; all three tested Git blob hashes matched the corrected tree. The test exercises asynchronous completion, invalid dimensions, truncated RGBA and duplicate/late callbacks. No renderer or RHI is linked in this test. Full Studio compile, CMake/CTest, real native GPU frames, asset completeness, memory/latency budgets and GPU shutdown acceptance NOT RUN. No visual evidence, no release claim.

## Remaining work

Stage 2b: supply actual offscreen Metal/Vulkan factories and host scheduling, safe project-relative immutable map/rules loading, integrate retirement with shutdown and project/window lifetime. Avoid shared Scene/sourceModel surface; no browser-side file access. Add real two-context GPU acceptance with distinguishable camera frames, readback and close while in flight; prove no change to the authored Scene. The current model streamer may mark rejected assets as loaded, so strict scene completeness needs its own validation. The adapter is a bounded capture path, not a live swapchain; frame cadence, retirement waits and device costs need measurement. Stage 3: owner-scoped bridge, shared HTML5 viewport, stable map-ID picking and MCP/skill registration. Hospital stays on its pinned plugin-enabled host until integration and GPU acceptance.
