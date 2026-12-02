# LumaWeave: automatic pre-culling renderer geometry capture

Base: d33c6a56. This stage connects the previous regional Morton BLAS/instanced TLAS and PBR software AO implementation to actual renderer submissions. Native acceleration structures and hardware RT support are not required by the automatic software path.

## Host API and coverage contract

- Include engine/render/LumaWeaveHybridAoRendererCapture.h (also included by LumaHost.h).
- After Renderer3D::beginScene and LumaWeavePostProcess::beginView, and BEFORE any model/mesh/custom submission, call LumaHost::configureMobileAutomaticAoPbr(renderer, request, settings, capture, geometryBudget, buildWorkBudget). The capture settings contain sourceId, certificate, region origin, fixed arenaTriangles/arenaNodes/arenaInstances, ordering (Morton by default), maxRefits, maxPrimitives (up to 1024), poseByteBudget/poseVertexBudget, customSourcesCertified and excludeNonOpaque. The certificate must match the exact current view token; its existing opaque/two-sided, coverage and numerical attestations remain required. sourceId is a unique world + renderer capture lifetime namespace; never recycle it for a different renderer/model identity lifetime while the old regional cache can be resident.
- The host still chooses and certifies the complete admitted AO region, including offscreen objects, the full-source AO representation, material semantics and numerical errors. Automatic collection does **not** prove that an ECS system submitted every relevant entity. Submit all required entities or register the offscreen static ones via the existing registerRayTracingModel/Mesh API. No genre-specific dependency is added to the shared renderer.
- Existing explicit CPU/GPU providers and automatic capture are mutually exclusive. Capture resets on beginScene/discard, rejects late setup, model invalidation, stale submission or token and is one-shot. Failed capture does not publish an incomplete/stale software scene. Existing native backend selection/fallback policy is retained.
- customSourcesCertified is an explicit host assertion for opaque/custom callbacks, lines and triangles: matching source producers must cover all occluding geometry, or the host must certify non-occluding effects. It is not inferred merely from a callback count. excludeNonOpaque is an explicit AO policy for blended/water draws. Alpha masks, unsupported vertex displacement/graph materials, BSP/technique selections, dissolve/reveal and thin/volume transmission refuse automatic publication instead of silently omitting occluders.

## Collection and identity

- Renderer3DModels.cpp collects accepted ModelDraws before camera culling, size/LOD selection and batching. Renderer3DRayTracing.cpp shares the existing full-source model/primitive enumeration and pose job preparation, without requiring rtScene_ to exist. ModelDraw::rayTracingModel supplies the stable full STRATA geometry, not the camera-selected ICB/MDI cut. A GPU cut without a declared full source is rejected. Native RT collection remains separate.
- Mesh submissions and persistent offscreen RT registrations are enumerated during the pre-render geometry publication. A submitted persistent model ID supersedes its registered copy. Registered models without a current animation submission are bind-pose sources; the host must not register stale poses as current coverage. Existing custom RT sources/providers can feed automatic capture. Providers already collected by an active native scene are not called again for that scene. If native RT is first enabled after automatic capture, the provider may run again for the native consumer; providers must support that existing frame-scoped contract.
- Custom producers can use wantsAutomaticOpaqueAoGeometry(), addAutomaticOpaqueAoSource() and rejectAutomaticOpaqueAoSource(); addRayTracingSource(item, includeAutomatic=true) supports the existing dual-consumer source path.
- HybridAoRendererCapture builds one local BLAS descriptor for each exact rigid model/primitive identity (ordered key of owner, geometry revision, buffer handles, ranges and layout), with separate transformed instance rows. There is no hash-only equality assumption. IDs are monotonic within the renderer capture lifetime, identity history is bounded, and invalidateModelCachesFor invalidates automatic model identities. Model producers must honor Model::markGeometryChanged() for in-place content changes and normal cache invalidation on asset lifetime changes. Rigid transforms do not change the local geometry revision. Raw mesh/custom sources without a certified immutable revision are conservatively rebuilt per capture epoch. Instance IDs are frame-local ordinals; reordering can rebuild the TLAS, not reuse wrong geometry.
- Actual MotionWeave/skinning, baked clips and morph jobs reuse RtDeform; accepted VIVID ModelDraw::vertexOverride streams use the existing Metal draw admission. A separate pose evaluator prevents interfering with native RT pose collection. Different posed primitives/instances receive separate pose output keys, current submission fences and local geometry revisions. GPU deformation is dispatched only after aggregate capture admission; pose stream bytes and evaluated vertices are charged separately. This per-view pose budget is not a global memory allocator; the existing device GPU allocation budget and pose retirement still apply.
- Explicit producer coverage failures, invalid extents or transform, unsupported storage binding, identity conflict and budget overflow fail closed. No pointers to borrowed materials are dereferenced at publication. Source buffers and job textures must remain alive through encoding as in ordinary renderer submission.
- Existing regional owner handles immutable BLAS reuse, dirty refits/rebuilds, arena/TLAS pinning and publication budgets. Capture publishes descriptors, not proof of GPU completion. Renderer3D::automaticOpaqueAoStats reports primitives, unique geometry, deformed/excluded records, pose bytes/vertices, rejection and descriptor publication.

## Vulkan RHI and terrain integration

- Gfx::BufferInfo adds computeStorageBindable. Metal reports live buffer compatibility. Vulkan ordinary Vertex/Index allocations now include STORAGE_BUFFER usage, including regenerated dynamic versions, and both compute bind/dispatch validation check actual usage and maxStorageBufferRange. The software pose/storage path can now read regular geometry on Vulkan without device addresses or an RT device feature. The whole-buffer descriptor range remains subject to device limits; no implicit oversized-buffer staging is performed.
- GameTerrainRender.cpp uses the generic software source hooks to enumerate all resident base-LOD chunks and the apron independently of the visible set and the native reflection proxy. Missing required base LOD/invalid source fails capture. Native RT continues using its existing coarse proxy. Host must certify the chosen terrain base-surface AO representation, including any CDLOD morph/displacement accuracy. This is not exact evaluation of arbitrary terrain vertex shaders, nor automatic integration of every custom renderer.

## Changed files

- engine/render/LumaWeaveHybridAoRendererCapture.h
- engine/render/Renderer3D.h, Renderer3D.cpp, Renderer3DModels.cpp, Renderer3DRayTracing.cpp
- engine/render/LumaHost.h, LumaWeavePostProcess.h
- engine/gfx/Gfx.h, engine/gfx/metal/GfxMetal.mm, engine/gfx/vulkan/VkResources.cpp, VkCompute.cpp
- engine/view/game/GameTerrainRender.cpp
- tests/render/lumaweave_hybrid_ao_gpu_layout.cpp, CMakeLists.txt

## Verification

Extended the existing registered CTest lumaweave_hybrid_ao_gpu_layout with recording-device automatic capture scenarios for both Metal and Vulkan backend contracts: shared rigid asset, transform-only reuse via the actual regional owner, asset revision, unversioned raw geometry, distinct pose jobs, pose budget, current submission, alpha rejection, model invalidation, Vulkan storage eligibility and retirement. Linked the existing RtDeform.cpp evaluator into the test. Source and GitHub diff reviewed. No full repository checkout, C++ build, CTest execution, real Metal/Vulkan shader compile, GPU image parity or timing was performed in this session. Recording-device scenarios are registered but NOT RUN; they are not real GPU acceptance.

```sh
cmake --build "$BUILD_DIR" --target aiverse_lumaweave_hybrid_ao_gpu_layout_test --parallel
ctest --test-dir "$BUILD_DIR" --output-on-failure -R '^lumaweave_hybrid_ao_gpu_layout$'
```

## Remaining work

- Wire the opt-in automatic request at actual ECS scene/view host call sites; certify complete world/streaming coverage, all supported custom sources, STRATA/VIVID/MotionWeave integration in real scenes. Do not equate pre-culling renderer capture with a universal ECS world query.
- Material-aware alpha/tested and transmission traversal, shader-generated geometry and GLES backend.
- Optimize pose and Morton temporary storage, regional allocator pressure/compaction, adaptive BLAS/TLAS spatial quality and instance ordering.
- Real Metal/Vulkan tests, including non-RT devices, storage-readable vertex/index paths, exact deformation and terrain representation, repeated views, streaming and performance. Integrate current main and validate before merge.
- No main merge or feature-ready claim. No skill schema/catalog change in this stage.
