# LumaWeave: GPU-built software AO BVH and deformation sources

Base: 7d8d7e1e. This stage implements an opt-in GPU-only triangle gather and BVH construction path using the existing SDF node/triangle ABI. No CPU vertex readback, hardware acceleration structure, device address or bindless textures are needed by the BVH builder itself.

## Pipeline

- HybridAoGpuIndexedSource: producer-owned float32 XYZ vertices and uint32 indices, byte/word extents, valid evaluated vertex range, affine column-major transform, current submission fence. Vulkan inputs must be storage-bindable; Metal accepts direct vertex/index bindings. The provider owns their lifetime and certifies opaque two-sided full coverage and arithmetic margins. No implicit alpha/transmission support.
- HybridAoGpuGeometrySnapshot: bounded list of sources, exact current fence and view certificate, source domain and geometry revision, local origin. Identical source/revision means immutable geometry and numerical semantics; advance revision on any change. Never certify a camera-specific STRATA cut.
- HybridAoGpuBuild.h: one gather dispatch per source range, transforms current positions into the shared BVH coordinate frame. Invalid index or coordinate writes invalid triangle. Leaf bounds (1..8 triangles) and internal bounds are generated in separate bottom-up dispatches. Invalid leaves propagate invalid root bounds; existing AO tracer validates root bounds before culling and emits unknown. Node and triangle records remain 48 bytes. Tree is a balanced heap over source order, not a spatially sorted LBVH/SAH. Feed spatially ordered ranges where possible. Max 4,000,000 triangles, 4096 sources, plus explicit logical work and memory limits.
- HybridAoGpuGeometryOwner: three fence-gated GPU generations; no overwriting in-flight buffers, no blocking wait, no previous-revision fallback. Reuse immutable revision or completed same-size allocation. Failed partial encoding is retained through submission; uncertain fence/device health quarantines the slot. CPU and GPU publication owners share the view geometry budget; completed inactive generations can be trimmed. Input/pose buffers and scratch are separate budgets. History domain 3 distinguishes GPU-built geometry from CPU publication, external BVH and hardware RT.
- Renderer3D::setOpaqueAoGpuGeometryProvider installs a per-scene provider mutually exclusive with the CPU geometry callback. It is invoked before RT/MRT admission, after persistent scene staging. Clear on beginScene/discard. The provider may encode its deformation work during this hook, outside passes. LumaHost::configureMobileRendererGpuAoPbr(request, settings, geometryBudget, buildWorkBudget) arms the deferred view; overload with renderer and snapshot installs the immutable descriptor list. Call after beginScene and beginView. Set softwareOnly for forced compute. Hardware is still preferred if allowed; missing/failed software publication does not create stale AO. Ready means commands accepted, not GPU validation or successful PBR composite.

## Source adapters and deformation

- makeHybridAoGpuIndexedSource converts the existing AccelTriangleGeometry descriptor without creating a hardware BLAS. Validates format, index type, extents, affine transform and current submission.
- makeHybridAoGpuStableModelSource reads the stable full rigid primitive (e.g. ModelDraw::rayTracingModel for STRATA) with GlobalGeometryPool offsets/limits. It rejects morph/skinned primitives. Host certifies exact material semantics and complete regional coverage; this is not the camera-selected ICB/MDI list.
- encodeHybridAoDeformSource dispatches a current RtDeformJob, uses the resulting pose storage, and limits index admission to that job's freshly written vertex span. Job frame must match. Distinct overlapping pose ranges with different transforms/palettes require distinct pose keys. Job producer must supply valid parameters/texture ranges and current pose-space transform. Input geometry and pose owner must live through submission.
- RtDeform retains the existing Vulkan device-address shader for RT geometry. New sourceStorageBindable selects an ordinary storage binding (binding 14 / logical slot 2), enabling the same morph, skin and baked animation kernels without RT device addresses on Vulkan when the source really supports storage binding. Metal uses its existing direct buffer shader on compute-capable devices without requiring RT. AO adapter requests checked parameter upload; dynamic parameter buffers preserve prior in-frame updates. Range checks prevent reading past source and evaluated output. Ordinary Vulkan vertex/index buffers without storage usage are NOT automatically converted or made storage-bindable.
- The API accepts already evaluated external GPU vertex streams (e.g. VIVID) via indexed descriptors as well. Automatic collection of all renderer draw jobs, STRATA source residency and material/visibility coverage certification is not implemented here.

## Changed files

- engine/render/LumaWeaveHybridAoGpuBuild.h
- engine/render/LumaWeaveHybridAoGpuGeometryOwner.h
- engine/render/LumaWeaveHybridAoGpuSources.h
- engine/render/LumaWeaveHybridAoGeometryRing.h
- engine/render/LumaWeaveHybridAoSoftwareTrace.h
- engine/render/LumaWeaveHybridAoTemporal.h
- engine/render/LumaWeavePostProcess.h
- engine/render/LumaHost.h
- engine/render/Renderer3D.h, Renderer3D.cpp
- engine/render/RtDeform.h, RtDeform.cpp
- tests/render/lumaweave_hybrid_ao_gpu_layout.cpp, CMakeLists.txt

## Verification and next steps

Registered CPU CTest lumaweave_hybrid_ao_gpu_layout (heap/leaf coverage for 1..8192 triangles, limit/overflow checks and structural invalid-data shader guards). Source review and GitHub diff checked; no complete checkout/build or execution of the CTest, Metal MSL, Vulkan GLSL or GPU acceptance in this session. No feature-ready or main merge. No skill schema/catalog change.

```sh
cmake --build "$BUILD_DIR" --target aiverse_lumaweave_hybrid_ao_gpu_layout_test aiverse_lumaweave_hybrid_ao_geometry_cooker_test --parallel
ctest --test-dir "$BUILD_DIR" --output-on-failure -R '^lumaweave_hybrid_ao_(gpu_layout|geometry_cooker)$'
```

Next: integrate the existing renderer's authoritative full-scene primitive and pose job collection independently of RT, including actual STRATA and VIVID producers; expose or stage storage-bindable regular Vulkan geometry safely; implement per-chunk BLAS/TLAS with spatial Morton/LBVH or other quality builder and incremental refits rather than flattening every moving scene. Add real GPU parity tests (rigid/deformed, invalid indices, bounds propagation, multi-view/slot pressure, backend switching and no-RT Metal/Vulkan), then integration with current main and acceptance. General alpha/material-aware software tracing and GLES remain open.
