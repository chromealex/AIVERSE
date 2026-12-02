# Serialize browser save flushes

PR 286, issue 260. Overlapping IndexedDB flush requests schedule a single follow-up flush.

Implementation paths: apps/client/ClientFx.cpp, engine/platform/web/PlatformWeb.cpp, platform/web/smoke.mjs.

Combined native and platform verification is pending.

Source verification for https://github.com/chromealex/AIVERSE/pull/286 at 1a40cac60. The author verified the Web smoke in Chromium on SwiftShader with 2639 distinct sampled colours. A local Node VM check on macOS exercised the actual EM_JS body with deferred FS callbacks: timer, visibility and pagehide coalesced, the trailing flush ran after an error and a later request completed. The source smoke did not cover browser reload.

The Node callback fixture also tested retry after a failed flush. Source PR verification covers Emscripten and Chromium on SwiftShader.

Local browser acceptance used the storage initializer extracted directly from engine/platform/web/PlatformWeb.cpp, compiled with Emscripten and linked to its real IDBFS. Chrome wrote two distinct values while the first flush was pending; three flush requests produced two serialized operations. Reloading the page in the same context restored the second value without a sync warning.

CI run 46934339389 produced a valid frame (2639 colours, mean 139); the smoke failed on a 2475.6 ms profiler line written to stderr. Renderer3D now routes this informational timing line to stdout for Emscripten. Native tools retain the documented stderr behavior. Browser console error checking remains enabled.
