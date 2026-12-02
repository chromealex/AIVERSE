# LumaWeave: regional Morton BLAS and topology-stable refit

Base: bc3664f7. This stage extends the persistent regional and object-local instanced software AO hierarchy with spatially ordered BLAS construction and per-chunk permutation reuse. It does not change the trace node/triangle ABI or the instance ABI.

## API and admission

- Continue to use Renderer3D::setOpaqueAoGpuGeometryProvider / LumaHost::configureMobileRendererGpuAoPbr with a complete regional HybridAoGpuGeometrySnapshot.
- Set snapshot.ordering = HybridAoGpuOrdering::Morton to enable spatial ordering independently inside each admitted chunk. SourceOrder remains the default and has no additional sort storage. The existing flat Morton path is preserved.
- New appended HybridAoGpuChunk::topologyRevision (default zero) certifies stable source ordering, index mapping and triangle identity **within that chunk** across geometry revisions. Increment topologyRevision when any of these changes. Zero disables permutation refit. Existing snapshot.maxRefits limits consecutive refits of an individual completed BLAS generation (zero forces sorting every dirty revision). The snapshot-level topologyRevision remains the flat-path contract, not the regional one.
- Continue to advance chunk.geometryRevision for content/pose changes and certificate.geometryRevision for scene changes. An exact unchanged revision is immutable; incompatible triangle counts/topology revision reject. Empty sources request an exact cached revision, not a dirty refit. All dirty chunks need their current complete indexed sources.
- Applies to both world-space regional chunks and unique object-local geometry used by multiple TLAS instances. For transform-only motion or instance-region origin changes, object-local BLAS stay resident; only TLAS generation changes. Different deformed local geometry requires its own revision/identity.

## GPU implementation and lifetime

- Shared Morton shader parameters add three absolute binding-element offsets (zero by default). Key generation reads the selected raw triangle range and its provisional root; each merge round works only on the chosen key subrange; scatter reads the saved local ordinal permutation and writes the selected final triangle range. All three bindings are independently range/extent checked.
- The regional owner allocates a raw triangle arena and two uint2 Morton-key arenas, indexed by the same triangle allocation ranges. A dirty chunk gathers current triangles, builds provisional bounds, creates 30-bit keys, merge-sorts by (Morton key, original local ordinal), scatters and rebuilds final BLAS bounds. This remains a Morton-ordered balanced heap, not a radix-tree LBVH.
- Refit selects a completed compatible slot of the same world/chunk, origin, topology and triangle/node extents with remaining refit allowance. It skips provisional bounds, key generation and all merge rounds. It gathers current vertices into its own range, scatters by its saved key permutation and updates the complete BLAS bounds. It does not yet update only selected dirty leaves. An in-flight old version cannot be modified: allocate a separate generation and rebuild instead, or refuse if the budget/ranges are exhausted.
- All reused chunks and all selected refit candidates are pinned before any allocation or eviction. A failed in-place update clears readiness before writes, retains the fence, and cannot publish old or partially updated geometry. Other cached chunks and previous in-flight TLAS versions remain unaffected. The refit cap or changed topology forces a fresh sort. The existing TLAS builder still rebuilds top bounds for changed regions; an exact unchanged region can reuse the most recent TLAS.
- Additional logical allocation in Morton mode is 64 bytes per reserved triangle slot (48 raw + 2 x 8 keys), including unused capacity and in-flight generations. Node and instance arenas retain their previous charges. Mode/capacity changes require the previous arena's work to complete; no blocking wait, shared scratch across submissions, hidden budget overrun or stale fallback. This intentionally reserves more memory than a future compact permutation + pooled scratch implementation.
- Work admission sums each dirty chunk's full Morton build or refit estimate, its source ranges and top-level work, before mutation. Existing max visits and AO budgets apply. These are logical estimates, not measured GPU timings.
- LumaWeavePostProcess::hybridAoRegionalStats exposes mortonRebuiltChunks, refittedChunks, mergeRounds and mortonBytes in addition to the prior regional diagnostics.

## Changed files

- engine/render/LumaWeaveHybridAoGpuBuild.h: per-chunk topology token.
- engine/render/LumaWeaveHybridAoGpuMorton.h: offset-aware key/merge/scatter shaders and checked dispatch ABI.
- engine/render/LumaWeaveHybridAoRegionalOwner.h: spatial arenas, per-generation refit selection, fence-safe pinning, build admission and diagnostics.
- tests/render/lumaweave_hybrid_ao_gpu_layout.cpp: extend registered test with recording-RHI offsets, static reuse, in-flight copy-on-write, independent dirty chunk refits, refit cap, changed topology, partial failure, ordering switch and instanced Morton compatibility.

## Verification

Independent JavaScript CPU model of the offset-indexed merge/scatter arithmetic passed 1024 regional sort cases / 261140 keys and 1024 permutation refits over 256 four-range layouts, including nonzero sparse offsets, ties, non-power-of-two lengths, and checking that neighboring ranges were unchanged. This is arithmetic-model validation, NOT a C++ test run or GPU execution. Source and GitHub diff reviewed. The registered CTest, full checkout/build, actual Metal/Vulkan shader compilation, GPU image parity and performance remain unverified in this session.

```sh
cmake --build "$BUILD_DIR" --target aiverse_lumaweave_hybrid_ao_gpu_layout_test --parallel
ctest --test-dir "$BUILD_DIR" --output-on-failure -R '^lumaweave_hybrid_ao_gpu_layout$'
```

## Remaining work

- Automatic authoritative ECS/Renderer source enumeration and real integration of STRATA/VIVID/deformation producers; storage-compatible Vulkan mesh staging.
- Pooled compact sort scratch, spatial quality/adaptive rebuild metric, TLAS spatial sorting/refit, allocator fragmentation/compaction, large-world coordinate policy. This stage uses explicit producer spatialKey for TLAS order.
- Alpha/transmission-aware software traversal and GLES are open.
- Real GPU acceptance across flat/regional/instanced modes, offset isolation, unchanged/refit/rebuild parity, lifetimes and performance; integrate current main before any merge.
- No main merge, feature-ready claim or skill catalog/schema change.
