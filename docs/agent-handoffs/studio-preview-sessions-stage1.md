# Studio native preview sessions — stage 1

Implementation: [42809d4c](https://github.com/chromealex/AIVERSE/commit/42809d4cc873bb084b66f53512a43322c03e4750). Branch feature/studio-preview-sessions, based on main e171e29dcbd07ed2e21d6877d579ba1faf78cbf7. Roadmap and feature manifest registered first in a8926a94fb3478602ff627447548135dc42a19bb.

## Implemented

- `apps/studio-native/StudioPreviewSessions.h`: generic owner-bound session registry, immutable frame tickets with document identity and independent camera snapshot, generation invalidation, explicit completion/retirement. Owner is supplied by the trusted host, not a JSON client. All calls are serialized on the coordinator thread.
- At most eight open sessions, two outstanding frames globally and one per session; frame dimensions <= 2048 per axis, <= 2,097,152 pixels. Closing a session or replacing its document/camera invalidates its outstanding frame but does not release the in-flight reservation until completion. Duplicate or stale completion cannot publish pixels. No GPU allocations or renderer calls yet.
- `apps/studio-native/tests/StudioPreviewSessionsTests.cpp`, `apps/studio-native/CMakeLists.txt`: focused regression for ownership, independent cameras, document revision, close, stale/duplicate callbacks, bounds and limits. Registered CTest name studio_preview_sessions.

## Actual verification

Compiled and ran the exact source and its two repository headers in an isolated Linux directory using both GCC (c++) and Clang (clang++):
```sh
c++ -std=c++20 -O2 -DNDEBUG -Wall -Wextra -Werror -I. apps/studio-native/tests/StudioPreviewSessionsTests.cpp -o "$PREVIEW_TEST"
"$PREVIEW_TEST"
clang++ -std=c++20 -O2 -DNDEBUG -Wall -Wextra -Werror -I. apps/studio-native/tests/StudioPreviewSessionsTests.cpp -o "$PREVIEW_TEST"
"$PREVIEW_TEST"
```
Both returned `Studio preview session ownership and frame retirement PASS`. Git blob identities for both new files and the two included repository headers match the committed tree exactly. Full CMake/CTest, Studio build, real native rendering, GPU memory/performance, MCP, WebView integration, Mac quick gate and visual acceptance NOT RUN. No screenshots or release claims.

## Next stage

Connect the registry to the existing native render-owner infrastructure, with an independent renderer/context, a bounded immutable project/map source, and explicit completion on success, error or cancellation. Never release a reservation merely because the UI closes; confirm render retirement. Never steal the existing Scene/sourceModel viewport. Then expose owner-scoped bridge calls, camera controls, selection by stable map ID and a shared UI mount. Test two extensions, redock, project close, map revision and GPU resource lifetime. Hospital currently pins the separate plugin-enabled host at 925d081383c6ef6ea7cce12a13e3f53f1651eefc; do not change its lock until compatible host integration and real GPU acceptance. No merge to main or publish. Stage 1 is infrastructure only, not a working embedded preview.
