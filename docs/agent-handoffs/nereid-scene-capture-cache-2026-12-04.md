# Shared opaque scene capture cache — 2026-12-04

Base fe760e3deb0fe7e67c2282a5c5b54c915c81f10a. Separate branch codex/nereid-capture-cache-dec04 preserves the ongoing native GLES CI on the original branch.

Implemented deterministic LRU, age expiration on hit and miss, four-pair bound and a soft 128 MiB estimated resident budget for full-resolution color/depth captures. Active pair always retained, including oversized allocations; failure preserves prior cached pairs. Uses existing GPU-fenced retirement; actual allocation peaks and pending retired bytes are not bounded by the soft limit. Generic Renderer3D API setSceneCaptureCacheBudget(uint64_t), no genre or backend dependencies, no ECS changes, no new textures beyond existing captures. Per-capture renderbench cache telemetry reports hits, allocations, failures, evictions, resident entries/estimated bytes/budget and over-budget state.

Added pure policy CTest covering arithmetic, LRU, age, soft budget and resize churn. Full runtime build and native camera/image/performance tests pending. No automatic GPU approval or main merge. A separate reduced-resolution optical color proxy remains deferred until bandwidth measurements justify it. Next: integrate the cache branch after original CI, run policy and native gates and measure resource retirement under rapid resize.

Changed paths: engine/render/{SceneCaptureCachePolicy.h,NereidCapturePolicy.h,Renderer3D.h,Renderer3DTrace.cpp}, apps/renderbench/Bench.h, tests/render/scene_capture_cache_policy.cpp, CMakeLists.txt, docs/nereid/ocean-lod.md, this handoff.

## Additional verification

Copied the policy header and test body into a local standalone C++20 harness, compiled with -Wall -Wextra -Werror -fsanitize=undefined, and ran successfully: PASS scene capture cache policy (including 200 resize epochs). This is not a full repository build. Added native LENS gate assertions for exact size/HDR keyed reuse and resident bytes, and registered the policy test in the focused branch CI runner. The new branch has its own concurrency group; it does not cancel the original CI.
