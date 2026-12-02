# LumaWeave: renderer-time BVH publication and dynamic snapshot cooking

Base: 45f47416. This stage adds a bounded renderer-time software AO geometry publication path using the existing SDF BVH upload ABI, without a hardware RT dependency or synchronous GPU wait.

## Architecture / API

1. Obtain authoritative world-space opaque triangles (including evaluated deformation), or a bounded immutable GiChunkedGeometrySnapshot. A shadow-only, partial, camera-culled or bind-pose list cannot be certified as complete unless it actually covers every admitted AO ray segment. Renderer draw commands alone are not sufficient evidence: some models and STRATA/custom geometry are GPU-only.
2. On a single CPU owner, optionally off the render thread, use HybridAoGeometryCooker::prepare or prepareWorldSnapshot. Inputs: stable sourceId (world + coverage domain), topology revision, geometry revision, exactly float-representable origin, explicit HybridAoSoftwareCertificate, separate CPU build / packet export limits (and triangle staging limit for the GI adapter). appendHybridAoIndexedTriangles accepts already evaluated world-space indexed positions. Unchanged topology uses the existing SdfBvhController refit; changed topology requires rebuild. The published CPU packet is immutable, previous readers can retain it. On unchanged revision the cached packet is reused, and the world snapshot adapter does not flatten again. A new source requires a new cooker. CPU allocation budgets are stage limits, not a global memory allocator; account for retained packets separately.
3. After Renderer3D::beginScene and pipeline->beginView(token), call LumaHost::configureMobileRendererAoPbr(renderer, request, settings, snapshot, geometryBudget) or install Renderer3D::setOpaqueAoGeometryProvider yourself and use the deferred overload. Certificate.uploadVersion must be zero; the ring assigns it. Certificate.sceneToken must equal the exact current view token; source/geometry revision must change with any semantic, coverage, coordinate frame, or geometry change. Same revision means immutable content; do not mutate a packet or recycle its revision for different content.
4. Renderer3D::render invokes the virtual prepareOpaqueAoGeometry hook after persistent scene staging and before RT scene/MRT admission. The Luma post process consumes the deferred request once, queries the provider, and publishes only a certified current snapshot. Provider registration is cleared on beginScene/discardSceneSubmission. No provider, invalid certificate, insufficient work, exhausted slots or GPU upload failure cannot cause reuse of an old geometry revision. Hardware can still be selected if allowed and supported; softwareOnly disables it.
5. HybridAoGeometryRing owns up to three SdfBvhUpload slots. All allocated logical GPU node/triangle bytes count against geometryBudget. Same immutable revision can be borrowed by multiple views; new revisions reuse only completed storage (same-shape differential update preferred) or allocate a free generation. GPU pin covers upload and AO work, including canceled/partial paths. Quarantined slots require real GPU idle recovery. The ring does not evict in-flight storage, wait for GPU, or substitute stale geometry. A separate temporal history domain and publication serial distinguish ring data from hardware and external BVHs, including world/source switches. The existing external/shared APIs remain supported.
6. Diagnostics: hybridAoPublicationStatus() and hybridAoGeometryBytes() on LumaWeavePostProcess. The latter is separate from hybridNativeAoBytes() scratch. Ready means the snapshot was published, not that composition succeeded. For resource shutdown use the existing Luma host GPU-idle drain and shutdown contract.

## Changed files

- engine/render/LumaWeaveHybridAoGeometryRing.h: bounded publication, per-generation fences, revision and byte accounting.
- engine/render/LumaWeaveHybridAoGeometryCooker.h: CPU refit/rebuild, immutable packet cache, indexed and GI-world sources.
- engine/render/Renderer3D.h and .cpp: per-scene provider and pre-RT render hook.
- engine/render/LumaWeavePostProcess.h and LumaHost.h: deferred request, publication and host convenience API.
- engine/render/LumaWeaveHybridAoComposite.h: settings base validation before geometry is available.
- engine/render/LumaWeaveHybridAoSoftwareTrace.h and LumaWeaveHybridAoTemporal.h: renderer publication history domain.
- tests/render/lumaweave_hybrid_ao_geometry_cooker.cpp and CMakeLists.txt: CPU regression test.

## Verification

Source-level review and GitHub diff verification only; repository checkout/build, CPU test execution and real Metal/Vulkan GPU execution are not available in this session. Added CTest lumaweave_hybrid_ao_geometry_cooker (indexed admission, failed append atomicity, packet reuse, topology/origin conflicts, revision changes, refit immutability, coverage rejection, rebuild and budget). It is registered but NOT RUN. Example after configuring an existing build:
```sh
cmake --build "$BUILD_DIR" --target aiverse_lumaweave_hybrid_ao_geometry_cooker_test --parallel
ctest --test-dir "$BUILD_DIR" --output-on-failure -R '^lumaweave_hybrid_ao_geometry_cooker$'
```

## Remaining work

- Wire authoritative scene producers in actual game/editor hosts, not just opt-in renderer callback. Build exact world/streaming-region coverage and integrate GPU-only, STRATA and GPU skin/morph vertex producers; CPU-evaluated triangles are supported now, automatic extraction of all GPU deforming geometry is not.
- Incremental large-world TLAS/BLAS or chunk-aware software structure instead of flattening changing regional snapshots. No new GPU BVH builder or general alpha/transmission-aware software traversal in this stage.
- Add ring fake-device and real GPU acceptance: allocation/refit/over-budget/in-flight/failed submissions, stale token, source switch, multiview, software/native parity and visual AO composite; validate Vulkan and Metal. Check integration against current main before merge.
- No main merge or feature-ready claim. No skill schema/catalog changes.
