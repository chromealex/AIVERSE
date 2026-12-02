# LumaWeave: spatial Morton GPU BVH and topology-stable refit

Base: 39006bc1. This stage upgrades the GPU-only software AO builder with opt-in spatial ordering and bounded permutation reuse. It preserves the existing software traversal, SDF-compatible 48-byte node/triangle layouts, PBR integration and source-order mode.

## Architecture / API

- `HybridAoGpuGeometrySnapshot::ordering = HybridAoGpuOrdering::Morton` enables the new path. Default `SourceOrder` preserves previous memory/work requirements and behavior. Provide a nonzero `topologyRevision` to certify stable source order, per-source triangle order, index mapping and triangle identity across geometry revisions. Increment geometryRevision for changed vertices/transforms/material or coverage semantics. Advance topologyRevision when topology/source order/index mapping changes. Zero topologyRevision disables permutation reuse; maxRefits=0 forces spatial rebuilding on each changed geometry revision. Default maxRefits is eight per completed slot. Same source/revision means immutable certified geometry; changing sort mode does not change geometry content.
- Gather current world-space triangles into a raw GPU buffer. Reduce provisional leaf/internal bounds and use the root to normalize centroids to a 10-bit coordinate per axis. Interleave XYZ into a 30-bit Morton key. Use (key, original triangle ordinal) as a unique deterministic sort key, including equal centroids. Parallel merge-rank dispatches ping-pong two uint2 buffers, without power-of-two padding. Each element binary-searches the other sorted run and writes its unique rank. Scatter raw triangles in Morton order, then regenerate final leaf bounds and internal nodes. The tree is still the existing balanced binary heap with 1..8 triangles per leaf. This is a Morton-ordered BVH baseline, not a radix-tree/Karras LBVH, SAH or a spatially adaptive tree.
- The GPU owner prefers a completed compatible slot of the same source/topology/origin for refit. It gathers **current** triangles, scatters by the saved permutation and updates all leaf/internal bounds, skipping provisional bounds, key generation and merge sorting. Same immutable revision can be reused without dispatch. Busy slots remain unchanged; new geometry may require a full build in another slot. A refit limit per slot bounds reuse of an old ordering; applications can request a new topology revision or disable refit when quality deteriorates. No autonomous quality metric or partial per-leaf refit yet.
- Invalid gathered triangles still carry the existing invalid marker. Invalid provisional root assigns deterministic invalid Morton keys. Scatter retains the original markers; invalid final bounds propagate to root, so software AO returns unknown rather than a certified miss. No CPU readback, hardware acceleration structure or device address required by this path.
- All raw, sorted, node and both key allocations are charged to the existing per-view geometry budget across up to three generations. Per spatial generation: baseline tree bytes + 64 bytes per triangle (48 raw + 2 x 8 keys). Work admission distinguishes build/refit/reuse; logical estimate, not GPU cycles. Budget exhaustion or partial encode never publishes a stale BVH. Both input/output aliases and GPU fence mismatches reject; trim never releases a slot past actual completed work. Combined CPU/GPU geometry budget remains unchanged.
- `LumaWeavePostProcess::hybridAoGpuBuildStats()` exposes last GPU publication operation (None / Reuse / SourceOrder / MortonBuild / MortonRefit), admitted logical work, total allocated GPU geometry bytes for GPU owner, triangle/node counts, merge rounds and per-slot refit count. Ready means commands accepted, not GPU completion or successful AO composition.

## Changed files

- engine/render/LumaWeaveHybridAoGpuMorton.h: keys, merge-rank and scatter GLSL/MSL, plan and checked dispatch helpers.
- engine/render/LumaWeaveHybridAoGpuBuild.h: ordering mode, topology revision and refit policy.
- engine/render/LumaWeaveHybridAoGpuGeometryOwner.h: spatial allocation, build/refit/reuse scheduling, budgets, lifetime and diagnostics.
- engine/render/LumaWeavePostProcess.h: expose GPU build diagnostics.
- tests/render/lumaweave_hybrid_ao_gpu_layout.cpp: extend registered CPU test with merge rank coverage/ties, plan admission and recording-RHI owner state tests for Metal/Vulkan backend contracts.

## Verification

Independent JavaScript CPU emulation of the committed merge-rank formula passed 3093 datasets / 1761795 keys (random, duplicate and all-equal keys, non-power-of-two tail runs through 16385 elements); checked all 1024 single-axis Morton bit expansions against direct interleaving. This verifies the arithmetic model, **not** shader compilation, real GPU sorting or C++ test execution. Source review and GitHub diff checked. The expanded registered CTest and the full repository build were not run in this session. No Metal/Vulkan execution, timings, image parity or main merge. No skill schema/catalog change.

```sh
cmake --build "$BUILD_DIR" --target aiverse_lumaweave_hybrid_ao_gpu_layout_test --parallel
ctest --test-dir "$BUILD_DIR" --output-on-failure -R '^lumaweave_hybrid_ao_gpu_layout$'
```

## Remaining work

- Regional persistent BLAS/TLAS and per-chunk dirty/refit updates, including source identity and streaming eviction. Current builder still gathers all admitted triangles in a generation.
- Spatial radix-tree LBVH / scalable radix sort and quality metrics, adaptive rebuild policy, near-first traversal; this merge-sort/heap baseline has O(N log^2 N) comparisons and significant scratch memory.
- Automatic renderer/ECS source coverage, actual STRATA and VIVID integration, storage-bindable Vulkan geometry staging, material-aware alpha/transmission and GLES remain open.
- Real Metal/Vulkan shader compile and GPU acceptance: sort permutation, invalid input propagation, sorted/source-order and refit parity, quality/visit budgets, multiview and fences under pressure. Validate against current main before any merge.
