# NEREID adjacent visible range batching — 2026-12-04

Continued from a74f8774a31f514dd60c33becb91bac34557240a on codex/nereid-fragment-profile-dec04. Plan 7d241b66ed5a7e4c6d0fbaa0b9a1d43862afe7fd; implementation 5f279a13e11859000b4a3e2ab192d3006a3efeaf; A/B and regression cases 8327e8e874b26b39cb1537b978b0cdfc859ff457.

## Architecture / API

NereidRangeBatch.h provides an overflow-safe contiguous triangle index range extension and exact draw state comparison. It compares VB/IB handles, mesh extent and index capacity, transform, flags, color/optics, all ripple and wake values, wind, hydraulics, rapid color, texture handle/rectangle and shared ownership of the live flow lease. LENS copies Mesh descriptors, so pointer identity is deliberately not required. No cross-mesh, unknown-bound, invalid-lease, gap, overlap or partial-triangle merge. No new GPU allocation or per-frame dynamic container.

Renderer3D's existing main translucent loop first applies per-camera rejection and capture-only control. A single pending range accumulates consecutive compatible surviving source ranges; any culled/opaque/nonwater/diagnostic barrier or state mismatch flushes it. No change in source submission order, camera packets, shader layout, reflection plane selection, resource residency or serialized data. The draw helper accepts a merged count without mutating its source item. Existing per-camera triangle accounting uses the actual encoded count. Debug draw IDs and Studio debug modes disable merging. Native diagnostic setNereidRangeBatchingEnabled defaults true on this branch, renderbench --nereid-no-range-batching disables it.

Stats drawn/skipped/culled continue to count source ranges so earlier capture-control and culling checks remain comparable. New encodedDraws and encodedTriangles count main translucent indexed calls and their triangles. Renderbench reports them and the batching enable flag per sample. The reactive mask retains the previous stage's exact-range replay and is not batched by this change.

## Verification actually performed

- First combined test/document edit aborted before writing because the expected documentation substring was not unique; corrected with an append and committed.
- Copied the new NereidRangeBatch.h into an isolated C++20 harness with minimal packet, GPU handle, matrix and flow lease stubs. Built and ran using -O1 -Wall -Wextra -Werror -fsanitize=address,undefined. PASS: 100000 randomized interval comparisons against a uint64 arithmetic oracle (41822 valid merges), five fixed interval cases, and 12 state/lease checks including copied descriptors, wind/ripple/wake/transform differences, flow texture/rectangle/lifetime mismatch, revoked lease, different index buffer and unknown bounds.
- Copied validate_range_batching and self_test_range_batching from remote source into a Python 3 process. PASS: 13 synthetic assertions, including identical source coverage, draw reduction, unchanged triangle count, wrong flag, lost coverage, invalid counts and empty rows.
- Read back implementation and tests. Added repository renderer contract cases; optional --range-batching-ab compares 30 frozen frames per run at three cameras, requires exact PPM parity, source-range and triangle conservation, and at least one actual draw reduction.
- These isolated tests are not full native builds. Repository CTest, full Python script invocation, GPU parity, real renderbench, LENS captures, physical Adreno FPS, Metal quick and feature compliance NOT RUN. The previous historical device result remains 14.9–15.3 FPS; no measured performance claim or main merge.

## Reproduce / next

```sh
python3 tests/render/verify_nereid_ocean_lod.py --self-test
python3 tests/render/verify_nereid_ocean_lod.py "$BUILD_ROOT/aiverse_renderbench" "$OUTPUT_ROOT/ocean-batching" 3 --range-culling-ab --range-batching-ab --capture-control
```

Build renderer contract, ocean LOD, camera snapshot/LENS and clipmap targets first. Compare encoded draws and triangles, CPU submission cost and GPU timings. Check retained secondary cameras, debug draw IDs and real water image parity. Evaluate whether the same ordered contiguous policy should be reused for reactive mask only after native results. Run exact merged-tree Mac quick and compliance before squash to main.

Changed paths: engine/render/{NereidRangeBatch.h,Renderer3D.h,Renderer3D.cpp}, apps/renderbench/Bench.h, tests/ecs_nereid_renderer_contract_test.cpp, tests/render/verify_nereid_ocean_lod.py, docs/nereid/{ocean-lod,HANDOFF}.md, docs/features/nereid-ocean-acceptance.json and this handoff. Roadmap remains in-progress.
