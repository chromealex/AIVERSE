# Studio native preview sessions — Stage 2b, host integration (partial)

Implementation: [b9b0536a](https://github.com/chromealex/AIVERSE/commit/b9b0536ac91cd39303dd5b15f0c49c32cd1a9dc1). Branch `feature/studio-preview-sessions`; based on 67ce94d0. No merge to main.

## Implemented

- StudioHost.h/.cpp: trusted UI-thread native open/update/submit/poll/close/close-owner methods. All renderer work is serialized via the existing StudioRenderThread and platform sceneThreadScope where GPU work occurs. The renderer is lazy and does not create the main Scene drawable. Metal uses createMetalDevice(nullptr); Vulkan uses VulkanWindow::Kind::None (default constructed). The unsupported branch reports an explicit error.
- Only the currently opened authored map is supported at this stage. Map data/path/revision are copied on the UI thread, alongside rules, level height and project post settings, and bound to the current document identity. No external path, map loader or raw owner JSON API. pollPreviewFrames is a trusted host-wide pull interface; callers must route by authenticated owner/session in the next stage.
- StudioPreviewSessions.h and StudioPreviewRenderer.h/.cpp: non-destructive generation/session queries, cancellation before starting obsolete work, idle cache reclamation after session close, and retirement only after resource-idle confirmation. Cache replacement also considers rules, project post settings, level height and map mode. Normal project/window close blocks if retirement cannot be proved. Forced shutdown logs and retains the existing quarantine fallback.
- Updated StudioPreviewSessionsTests.cpp covers stale/current tickets, closed sessions and retained reservations before retirement.

## Verification actually performed

Reconstructed the exact committed test sources/headers in an isolated Linux directory and checked Git blob hashes:

- StudioPreviewSessions.h: 4bb30484e290b53ffda4e7dd1d020a940a642fbc
- StudioSceneDocument.h: 407bae56e5f464a3eae70945557b8dff5ace1a83
- StudioPreviewSessionsTests.cpp: 9bc8f395f53757743a816659d416a68bb09e12dc
- tests/TestCheck.h: fd05bba9eac84629863a9892278c1e0ecc1745ca

```sh
c++ -std=c++20 -O2 -DNDEBUG -Wall -Wextra -Werror -I. apps/studio-native/tests/StudioPreviewSessionsTests.cpp -o preview_test
./preview_test
clang++ -std=c++20 -O2 -DNDEBUG -Wall -Wextra -Werror -I. apps/studio-native/tests/StudioPreviewSessionsTests.cpp -o preview_test
./preview_test
```

Both printed `Studio preview session ownership and frame retirement PASS`. This is a standalone registry test, NOT compilation of the native host or GPU renderer. Full CMake, Studio link, Metal/Vulkan GPU execution, real images, latency, memory, and GPU retirement acceptance NOT RUN.

## Next

Finish stage 2b: safe project-relative alternate map/rules loading (including sidecars and asset completeness), invalidation for rules-only changes during a frame, automatic render pumping with bounded output delivery and reliable retries of retirement, real two-context GPU acceptance including distinct camera pixels, cancellation during GPU readback, and authored Scene isolation. Current host uses explicit synchronous owner-thread poll calls; no continuous frame scheduler, owner-scoped output routing or extension/window binding exists yet. The forced-shutdown quarantine is a last-resort leak, not a successful retirement. Then Stage 3: authenticated extension bridge, shared HTML5 viewport, stable map-ID picking, skill and MCP registration. Hospital pin remains unchanged until compatible host integration and real GPU acceptance.
