# LumaWeave: adaptive regional Morton BLAS quality

Base: a1e4168d. This stage adds optional GPU spatial-quality feedback to the regional Morton BLAS refit/rebuild path, including object-local BLAS shared by instances. Existing flat BVH and regional SourceOrder behavior remain unchanged.

## API and policy

- Set HybridAoGpuGeometrySnapshot::quality.enabled=true (or HybridAoAutomaticCaptureSettings::quality.enabled=true when using LumaHost automatic capture). The policy is opt-in to preserve existing work budgets and behavior until real backend validation.
- HybridAoGpuQualityPolicy defaults: maxProbes=32 per publication (1..32), minRefits=2, costGrowth=1.35, overlapGrowth=0.20. Existing maxRefits remains the hard cap. Quality feedback does not relax topology, revision, fence, memory or complete-coverage contracts.
- For each measured BLAS, compare the latest completed refit against the full-sort baseline. Request an advisory rebuild when average child-area cost has increased by the costGrowth factor with at least 0.05 absolute growth, or average sibling overlap has increased by overlapGrowth. Both results must be usable and have the same expected sample count. Missing, invalid or degenerate results fall back to the existing periodic rebuild policy.
- Only a subsequent dirty revision can consume the quality decision. Static exact revisions and transform-only TLAS updates do not rebuild or probe a BLAS. A quality-triggered rebuild uses a completed compatible slot, never overwrites an in-flight version, and resets its baseline and refit count. If spare work or scratch admission is insufficient, continue the ordinary legal refit and keep a deferred advisory request. A newer usable result can clear that request if quality recovered. Hard refit cap still requires rebuild.
- The metric is a sampled spatial heuristic, not exact SAH, traversal time, or a measured performance guarantee. This stage does not add adaptive TLAS quality, ray-visit counters or GPU-driven indirect dispatch.

## GPU measurement and lifetime

- Up to 64 deterministically spaced internal heap nodes per BLAS (all internal nodes for small trees). Evaluate mean (surface area of both children)/(parent surface area) and mean sibling intersection area/parent area. Normalize extents by the parent maximum axis for numerical range. Boundary-only contact on active axes does not count as overlap; planar bounds are supported. Invalid bounds, inconsistent child links, degenerate sampled parents or nonfinite/out-of-range scores produce unusable results.
- The compute shader reads only final BLAS nodes and writes a 16-byte result per probe. One batch contains up to 32 dirty BLAS; three fixed result-buffer slots, 512 bytes each. A full rebuild queues a baseline and a refit queues a comparison sample when work/space permit. Refits are prioritized under the per-publication probe limit. Single-leaf trees need no probe. Work admission charges a bounded logical estimate, not GPU cycles.
- HybridAoQualityProbe submits only small asynchronous status transfers through Device::readBufferAsync. No synchronous readback or CPU wait. Device transfer staging is separately charged by the existing RHI transfer budget. Geometry owner bytes() includes all allocated quality result buffers (up to 1536 bytes) in addition to scratch/permutation and arena storage.
- Callbacks capture a weak mailbox; consume only on the owner thread after the actual completion fence. Each ticket contains the unique monotonically increasing sort generation, geometry revision, BLAS slot, node range and baseline flag. A baseline can arrive after a later refit of the same sort generation; a comparison sample must match the exact current revision. Old slots/sort generations and malformed or unexpected sample counts cannot trigger a new rebuild.
- Feedback and scratch can be retired independently after proven completion, including under budget reductions. Missing readback support, transfer refusal or a full probe pool do not suppress a valid geometry publication. Device/fence uncertainty quarantines the affected owner until the existing GPU-idle drain.
- Exposed diagnostics in HybridAoRegionalStats: qualityProbed, qualityReceived, qualityInvalid, qualityStale, qualityRebuilt, qualityDeferred, qualityBytes. All counters describe the current publication attempt; qualityProbed counts accepted feedback requests, not completed GPU results.

## Changed files

- engine/render/LumaWeaveHybridAoGpuBuild.h: quality policy and snapshot configuration.
- engine/render/LumaWeaveHybridAoQuality.h: GPU measurement shaders, bounded result ABI, advisory policy and asynchronous ticketed probe owner.
- engine/render/LumaWeaveHybridAoMortonScratch.h: non-mutating optional rebuild scratch admission.
- engine/render/LumaWeaveHybridAoRegionalOwner.h: quality feedback, generation identity, budgeted rebuild selection and retirement.
- engine/render/LumaWeaveHybridAoGpuGeometryOwner.h: reject regional-only quality policy on the flat path.
- engine/render/LumaWeaveHybridAoRendererCapture.h: forward quality policy through automatic capture.
- tests/render/lumaweave_hybrid_ao_gpu_layout.cpp: extend recording-device regression for baseline/refit readback, degraded quality, budget deferral, subsequent rebuild, late/malformed feedback, unsupported readback and completed-resource trim.

## Verification

Independent JavaScript numerical reference passed 20004 metric cases, including identical boxes, non-overlapping contact, planar overlap, degenerate bounds and randomized boxes; 20000 uniform-transform invariance checks and 20000 policy cases. This validates the reference arithmetic/decision model, not GPU shader execution. GitHub source and diff were reviewed. The C++ regression was extended but not run. No full repository build, CTest, real Metal/Vulkan shader compile, GPU image parity or timing was performed in this session.

```sh
cmake --build "$BUILD_DIR" --target aiverse_lumaweave_hybrid_ao_gpu_layout_test --parallel
ctest --test-dir "$BUILD_DIR" --output-on-failure -R '^lumaweave_hybrid_ao_gpu_layout$'
```

## Remaining work

- Actual GPU quality/refit/rebuild parity and measured cost, including readback delay, concurrent views, geometry churn and device errors; validate against current main.
- Material-aware alpha-tested traversal, transmission, shader-generated geometry and GLES backend.
- Actual game/editor/ECS host opt-in and full scene coverage certification; verify STRATA/VIVID/MotionWeave in real scenes.
- Further traversal, pose memory and arena fragmentation optimization; adaptive TLAS quality.
- No main merge or feature-ready claim. No skill schema/catalog changes.
