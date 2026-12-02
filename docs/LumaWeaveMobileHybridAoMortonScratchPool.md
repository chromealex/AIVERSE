# LumaWeave: compact regional Morton permutations and transient scratch pool

Base: f3b3028c. This stage reduces the persistent GPU allocation for regional Morton BLAS, preserving the existing flat Morton, regional SourceOrder, instanced TLAS and renderer capture APIs.

## Architecture / API

- Previous regional Morton mode reserved an extra 64 bytes per triangle slot in the whole arena (48 raw triangle bytes + two 8-byte key arrays). This included static, unused and in-flight triangle ranges.
- The new regional owner reserves a single persistent uint32 ordinal permutation (4 bytes per triangle arena slot). A complete rebuild generates Morton keys in transient buffers, merge-sorts them, compacts the sorted original ordinals into the persistent range, then scatters the gathered triangles into their final absolute range and builds bounds. Refit gathers current vertices and scatters directly using the saved ordinals. It never needs the Morton keys or sorting.
- The new HybridAoMortonScratch owner pools up to three transient slots. A publication preflights the largest dirty BLAS size and whether any dirty BLAS needs a rebuild. A slot contains raw triangles (48 bytes per capacity element) and, only when needed, two uint2 sort arrays (16 more bytes per element). A refit-only allocation can therefore omit both key arrays. Previously allocated sorting-capable scratch may be reused for refit if it fits the budget.
- All chunks of one publication reuse scratch at offset zero in ordered compute dispatches; persistent permutation and output use each chunk's absolute triangle range. Separate compute encoders / RHI dispatch barriers preserve read/write ordering. The temporary permutation compaction pass adds N logical work units for a rebuild of N triangles; it is not charged on a refit. The flat Morton path retains the previous key-pair scatter and work model.
- Scratch can be reused within the current submission or after its fence has completed. Different overlapping submissions use different slots. All reserved bytes (including partially allocated and in-flight scratch) count against the existing regional geometry budget. A fourth overlapping generation, insufficient memory or incomplete allocations refuse publication; no waits or stale geometry fallback. Uncertain device/fence state quarantines scratch along with the regional owner until the existing GPU-idle drain.
- Completed scratch can be trimmed independently while retaining all persistent BLAS data. A static view needs no new scratch; it may retain or release completed scratch according to its memory budget. Mode/capacity changes continue to require completed prior arena work. The original source-order path has no permutation or Morton scratch allocation.
- New helper hybridAoRegionalMortonMemory(arenaTriangles, dirtyTriangles, sorting) reports the minimum persistent permutation and transient bytes for one scratch slot. Existing HybridAoRegionalStats exposes permutationBytes, scratchBytes, scratchSlots, peakDirtyTriangles; mortonBytes is their combined byte allocation. allocatedBytes and regional owner bytes() now include all scratch slots. No host configuration or material ABI change.

## Memory model

For arena capacity T triangles, largest dirty BLAS D triangles and K equally sized in-flight sort slots:
- Old additional Morton allocation: 64*T bytes.
- New additional Morton allocation: 4*T + 64*D*K bytes.
- For refit-only scratch substitute 48*D per raw-only slot.
- After all scratch completes and is trimmed: 4*T bytes.

Example: 1,000,000 reserved triangles, largest dirty BLAS 10,000 triangles, one sort slot: 64 MB -> 4.64 MB extra Morton memory (decimal MB, approximately 92.75% less). This is an analytical allocation example, not measured VRAM or total scene memory. Actual slots can have different capacities; very large dirty BLAS or several overlapping builds can reduce or eliminate savings. Final triangles, BVH nodes, TLAS, instance records, input geometry, driver overhead and pose memory are separate. The full rebuild adds one compaction dispatch. No runtime speedup is claimed without GPU timings.

## Changed files

- engine/render/LumaWeaveHybridAoGpuMorton.h: compact ordinal and ordinal-scatter GLSL/MSL variants, binding stride/extent validation.
- engine/render/LumaWeaveHybridAoMortonScratch.h: bounded scratch pool and logical admission/trim/fence policy.
- engine/render/LumaWeaveHybridAoRegionalOwner.h: persistent compact permutation, peak dirty scratch planning, refit/rebuild, diagnostics and resource lifetime.
- tests/render/lumaweave_hybrid_ao_gpu_layout.cpp: extend recording-RHI regional Morton and instanced scenarios; direct scratch allocation, overlapping fences, same-submission reuse, refit-only storage, independent trimming, budget refusal, partial allocation and recovery.

## Verification

Independent JS CPU model of the committed scratch-selection policy completed 131072 admission steps (60777 accepted, 70295 rejected) across deterministic randomized fence/budget/capacity churn. Checked accepted byte budgets, compatible slot capacity and sorting, no mutation or release of in-flight slots, and no reuse across unfinished submissions. A separate compact permutation / ordinal scatter CPU model passed 2048 range/refit cases over 1049600 ordinals, checking neighboring ranges remain unchanged. These are arithmetic/state-model checks, NOT a C++ test run or GPU execution.

GitHub source and diff reviewed. The existing registered CTest was extended but not executed; no full repository C++ build, real GLSL/MSL compilation, Metal/Vulkan driver validation, image parity or timings were performed in this session.

```sh
cmake --build "$BUILD_DIR" --target aiverse_lumaweave_hybrid_ao_gpu_layout_test --parallel
ctest --test-dir "$BUILD_DIR" --output-on-failure -R '^lumaweave_hybrid_ao_gpu_layout$'
```

## Remaining work

- Adaptive spatial quality policy for refit/rebuild (quality metric, bounded async decision and periodic rebuild), traversal quality and actual timing instrumentation. Current per-generation refit cap remains.
- Additional pose memory optimization, allocator fragmentation/compaction and large-world coordinate policy.
- Alpha-tested and transmission-aware software traversal, shader-generated geometry, GLES support.
- Actual opt-in ECS/game/editor host wiring and authoritative coverage certification. STRATA/VIVID/MotionWeave integration in real scenes.
- Real Metal/Vulkan acceptance, scratch isolation under concurrent views, refit/rebuild parity, performance and integration with current main. No main merge or feature-ready claim. No skill schema/catalog changes.
