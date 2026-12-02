# LumaWeave: persistent regional software BLAS/TLAS

Base: 030fdcc0. This stage introduces an opt-in two-level software AO hierarchy for a bounded, fully enumerated region of a streamed world. Independent world-space chunk BLAS versions occupy persistent subranges in GPU arenas; a small top-level tree connects their roots. Unchanged chunks are neither gathered, rebuilt nor copied on the GPU. The existing software tracer consumes the combined hierarchy without a hardware acceleration structure, device address, bindless table or CPU readback.

## Provider API and invariants

- Continue to use Renderer3D::setOpaqueAoGpuGeometryProvider and LumaHost::configureMobileRendererGpuAoPbr. A HybridAoGpuGeometrySnapshot uses either the existing flat sources or the new chunks, never both.
- Regional descriptor: snapshot.chunks contains HybridAoGpuChunk{id, geometryRevision, spatialKey, triangleCount, sources}. id is a nonzero stable chunk/object identity within sourceId (world/coverage domain). geometryRevision is a nonzero monotonically increasing content revision; do not reuse it for different triangles or semantics. spatialKey is an optional producer spatial ordering key; ties break by chunk ID. A chunk's sources describe its exact current opaque world geometry, with current submission fences and explicit Vulkan storage-binding eligibility. The region certificate must cover all admitted AO segments, including offscreen geometry. Do not pass only camera-visible draws or dirty chunks.
- Every publication enumerates every current chunk. An empty chunk.sources list requests the exact resident revision without retaining original mesh buffers. A cache miss or revision/extent conflict rejects the view; it never becomes a certified empty region or old-geometry fallback. To stream in or change a chunk, provide its current full source ranges. To stream out, omit its descriptor. No longer reachable BLAS may remain cached until pressure requires eviction. Change the global certificate.geometryRevision for scene membership, geometry, material or coverage changes.
- snapshot.arenaTriangles and snapshot.arenaNodes are explicit fixed capacities, including simultaneously in-flight old/new versions and TLAS nodes. Each record is 48 bytes. Bounds: at most 4,000,000 triangles and 4,000,000 nodes per arena, 1024 active chunks, 2048 resident chunk versions, 64 top-level allocations and 4096 submitted source ranges. Limits are admission caps, not measured hardware capacity; actual RHI limits may be lower. A capacity change requires all old arena work to have completed. Regional mode currently requires SourceOrder (arrange source triangles spatially when possible); the flat Morton/refit path remains available separately.

## Implementation and lifetime

- HybridAoArenaRanges: bounded first-fit allocation with sorted, coalescing free ranges and overlap/double-release refusal. Node and triangle arenas have independent free lists.
- GPU gather writes a dirty chunk directly into its reserved triangle subrange. The existing bottom-up BLAS builder now accepts triangleBase and nodeBase and writes absolute links. The common node/triangle ABI remains unchanged. Flat build calls keep zero offsets.
- HybridAoRegionalOwner: cache keys include world domain, chunk identity/revision, common local origin and extents. Pin all reused chunks through the current submission before evicting or allocating any ranges. Only completed records are evictable. Dirty versions receive disjoint ranges while earlier readers remain in flight; completed obsolete versions can be recycled. No CPU wait, full-world flattening, compaction, or stale fallback. Fragmentation, live versions or descriptor pressure can refuse a view even when logical active geometry alone fits.
- CPU plans TLAS links only (balanced pair reduction over spatially ordered BLAS roots, with odd root carried forward). GPU computes the union bounds in ordered per-level batches of up to 64 links. Invalid child bounds propagate to the top root. For one chunk the root is its BLAS root and no TLAS nodes are allocated. An exact unchanged region can reuse the most recent TLAS and all BLAS with zero build dispatches. A changed region rebuilds only its dirty BLAS plus the small TLAS.
- HybridAoSoftwareScene::rootIndex identifies the absolute arena root (default zero for flat paths). Trace uses arena capacities for address validation and the published root for reachability; unallocated ranges are not linked. All node visits share the existing ray work/visit budget; exhaustion or invalid bounds produce unknown. Temporal domain 4 plus an exact scene signature/publication serial isolate regional history from flat, CPU and native paths.
- Partial builds and failed views retain their reservations until GPU completion. An uncertain device/fence or exception after mutation quarantines the owner until explicit GPU-idle drain. Inactive arenas can be trimmed only after completion. Geometry budget combines regional, flat GPU and CPU owners; pose/mesh input buffers, AO scratch and driver overhead are separate.
- Diagnostics: LumaWeavePostProcess::hybridAoRegionalStats exposes cached/reused/built/evicted chunks, active triangle/node counts, TLAS nodes/reuse, estimated logical build work, allocated bytes and occupied arena ranges. Ready means encoding accepted, not GPU completion or image correctness.

## Changed files

- engine/render/LumaWeaveHybridAoRegionalArena.h: range allocator, top-level plan and GLSL/MSL bounds reduction.
- engine/render/LumaWeaveHybridAoRegionalOwner.h: persistent regional cache, generation fences, admission, eviction, publication and stats.
- engine/render/LumaWeaveHybridAoGpuBuild.h: chunk descriptors and absolute-offset BLAS generation.
- engine/render/LumaWeaveHybridAoGpuGeometryOwner.h: flat/region mode validation.
- engine/render/LumaWeaveHybridAoSoftwareTrace.h: absolute root and trace uniform ABI extension.
- engine/render/LumaWeaveHybridAoTemporal.h: separate regional history domain.
- engine/render/LumaWeavePostProcess.h and LumaHost.h: renderer routing, aggregate budget and shutdown.
- tests/render/lumaweave_hybrid_ao_gpu_layout.cpp: extend registered CPU test with coalescing/overlap, TLAS connectivity and recording-device scenarios for incremental region publication, in-flight pressure, stream-in/out, failed encoding and retirement.

## Verification

Independent JavaScript CPU stress of the committed first-fit/coalescing algorithm passed 262208 allocator-state checks (64 deterministic churn trials, 4096 mutations each plus final coalescing); independent TLAS connectivity model passed 1024 region sizes and 523776 links, including sparse absolute root indices and odd levels. These are arithmetic/algorithm checks, NOT the registered C++ test or a GPU execution. GitHub diff and source reviewed. Repository is not checked out in this session: full build, CTest, Metal MSL and Vulkan GLSL compilation, real GPU parity and performance are unverified.

```sh
cmake --build "$BUILD_DIR" --target aiverse_lumaweave_hybrid_ao_gpu_layout_test --parallel
ctest --test-dir "$BUILD_DIR" --output-on-failure -R '^lumaweave_hybrid_ao_gpu_layout$'
```

## Remaining work

- Integrate regional Morton ordering and per-chunk permutation refit; object-local shared BLAS with transformed instance TLAS (current chunks bake world positions and are not shared transformed instances). Spatially adaptive top-level build, incremental TLAS refit, fragmentation/compaction policy and large-world coordinate rebasing.
- Actual automatic ECS/renderer source collection, STRATA and GPU deformation producer integration and Vulkan storage-compatible staging.
- Material-aware alpha/transmission and GLES remain open.
- Real GPU tests for dirty-range writes, invalid-root propagation, flat/regional parity, concurrent views, streaming under pressure and timing. Validate against current main before any merge.
- No main merge, feature-ready claim, or skill schema/catalog change in this stage.
