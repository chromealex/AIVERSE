# LumaWeave: certified alpha-tested software AO

Base: 4ff20ead. Adds bounded binary alpha coverage to the regional software BLAS/TLAS tracer, including instanced and Morton/refit modes. This is a material-aware cutout baseline, not fractional transmission or a general material shader interpreter.

## Host API / coverage contract

- Explicit GPU snapshot: set HybridAoGpuGeometrySnapshot::alphaAtlas to an immutable shared HybridAoAlphaAtlas and certificate.alphaCutoutCertified=true in addition to the existing complete-coverage, numerical and two-sided binary occluder attestations. Set HybridAoGpuIndexedSource::alpha for each cutout source. All other sources remain ordinary opaque triangles. Flat GPU and shared/CPU SDF publication reject cutout certificates/sources.
- Atlas is a producer-built immutable array of uint32 texels (low 8 bits conservative lower alpha, next 8 bits conservative upper alpha, upper 16 bits zero). Use appendHybridAoAlphaTexels for min/max intervals or appendHybridAoAlphaRgba8 for exact RGBA8 alpha when that coverage representation is certified. No color conversion. Maximum 16,777,216 texels, each page up to 4096 x 4096. Reuse the same const shared atlas object/revision across views; never mutate it after publication. A changed atlas object/revision/capacity requires a fresh arena after previous readers complete, and full source descriptors. No stale atlas substitution.
- HybridAoAlphaSource describes the page offset/dimensions, nearest or bilinear sampling, independent repeat/clamp per axis, UV word offset, optional RGBA8 vertex-alpha word, affine UV transform, factor, cutoff, UV/alpha error margins. Producer must certify the actual effective coverage representation and numerical margins, including filtering/mip/virtual alpha choices. Exact mip-0 data alone does NOT prove parity with all raster mip/filter choices. Bounds/triangle/coverage certificates are still required.
- Automatic renderer path: set HybridAoAutomaticCaptureSettings::alphaAtlas and alphaPageResolver(Model,Material)->optional<HybridAoAlphaPage>, with the cutout certificate. The resolver returns the certified page of the actual effective material image; the engine derives the ordinary Model shader UV transform, alpha cutoff, baseColor alpha and vertex alpha (not baked vertex AO). Same geometry with different cutout descriptors receives distinct exact capture identities. Rigid geometry, accepted deformed streams, and source-order or Morton regional builds share the path. Custom alpha geometry can use explicit snapshot sources; the existing automatic raw custom RT callback remains opaque-only. No automatic extraction of arbitrary GPU-only textures, mip selection or shader graph evaluation yet.
- Ordinary textured masks are supported when their semantics are certified; special team-alpha modes, nonlinear eye optics, procedural hair coverage, shader graphs, thin/volume transmission, dissolve/reveal and other unsupported coverage fail closed in automatic capture. Blended materials retain the preexisting explicit exclusion policy; a masked draw must never silently become an opaque triangle or be skipped as a blended draw. Texture resolution, host region coverage, and actual renderer/asset binding remain host responsibilities.

## Architecture / ABI / resource lifetime

- LumaWeaveHybridAoAlphaAbi.h defines atlas, page, source and 64-byte per-triangle metadata. The existing GPU triangle remains 48 bytes: a.w and b.w are validity markers, c.w=1 for opaque or negative exact float -(absolute source metadata ordinal+1) for a cutout. The tag is bounded by the 4,000,000-triangle arena cap. Invalid gather writes the existing zero sentinel, and invalid bounds propagate to root. GPU builders/Morton recognize valid tags; opaque tracer refuses tagged triangles. CPU SDF packets are not reinterpreted as tagged GPU triangles.
- New cutout gather GLSL/MSL reads UV/optional vertex color from the current validated source stream and writes transformed UVs, per-vertex opacity and page descriptor into the persistent absolute source-ordinal metadata range. Morton scatter copies the tag with each triangle, so the metadata does not need its own sort scratch. Refit refreshes positions and metadata, using the existing saved permutation; old range versions stay pinned by the existing GPU submission fence.
- Regional owner allocates immutable atlas GPU storage and a metadata arena only in cutout mode. Allocation and work checks occur before encoding; same-revision supplied sources must match the exact alpha range signature. Atlas replacement is deliberately conservative: the complete arena is recreated only after prior GPU work completes. No cross-frame atlas mutation or use-after-free.
- Additional logical allocation: 64 bytes per reserved triangle slot plus 4 bytes per atlas texel, including inactive capacity. This is not a compact sparse metadata allocator yet. Additional gather estimate: eight logical work units per cutout triangle; traversal budget uses 512 logical units per visit for either cutout variant (maximum eight triangles per leaf). These are admission estimates, not measured GPU cycles. Opaque-only modes preserve their original allocations and work estimates.
- Separate regional and instanced cutout shader variants, using storage bindings 5 and 6 for metadata and coverage atlas; existing instance binding 4 is used only when instanced. All resource extents and aliases are checked; scene/shader domain mismatch yields unknown. Existing temporal domains 1..5 retained, domains 6/7 added for regional/instanced cutout. No geometry or texture readback.
- At a certified triangle intersection, interpolate UV and vertex opacity by barycentric weights. Compute the transformed UV uncertainty from producer error plus the barycentric guard. For a stable nearest texel or stable bilinear cell, fetch conservative texel intervals (repeat/clamp addressing), and bound bilinear extrema by evaluating the four corners of the fractional uncertainty rectangle. Multiply by bounded vertex/base opacity and apply alpha error. If upper alpha < cutoff, continue to geometry behind; if lower alpha >= cutoff, retain the opaque intersection; otherwise unknown. Crossing an uncertain texel/cell boundary, invalid page/metadata/interval or uncertain geometric intersection cannot become a certified miss/hit. No stochastic alpha or fractional transmittance yet. The heuristic is deliberately conservative and can return unknown at texture seams or cutoff edges.
- Renderer/post-process and software owner select the correct cutout path and enforce the enlarged work budget; activeAlphaTriangles, alphaBytes and alphaPrimitives expose diagnostics. Automatic capture does not prove complete ECS/world coverage.

## Changed files

- engine/render/LumaWeaveHybridAoAlphaAbi.h, LumaWeaveHybridAoAlphaGather.h, engine/compute/shaders/ao_trace.fdg
- engine/render/LumaWeaveHybridAoGpuBuild.h, LumaWeaveHybridAoGpuMorton.h, LumaWeaveHybridAoGpuSources.h
- engine/render/LumaWeaveHybridAoRegionalOwner.h, LumaWeaveHybridAoGpuGeometryOwner.h, LumaWeaveHybridAoGeometryRing.h
- engine/render/LumaWeaveHybridAoSoftwarePublication.h, LumaWeaveHybridAoSoftwareTrace.h, LumaWeaveHybridAoSoftwareOwner.h, LumaWeaveHybridAoOwner.h, LumaWeaveHybridAoTemporal.h
- engine/render/LumaWeaveHybridAoRendererCapture.h, Renderer3DRayTracing.cpp, LumaWeavePostProcess.h, LumaHost.h
- tests/render/lumaweave_hybrid_ao_gpu_layout.cpp

## Verification

- Standalone C++20 compile/run of the exact committed AlphaAbi.h blob 3ab93d85e9f4f83c7c5429b078fb4ed7d544b6dc with clang++ -Wall -Wextra -Werror: 65,797 assertions PASS. Exhaustive 8-bit exact-alpha and min/max pair packing, invalid interval atomicity, source extent/flags/UV/nonfinite guards, metadata size/alignment. This is a standalone ABI/helper test, not the repository build.
- Independent JavaScript numerical reference: 24,000 randomized interval scenarios (nearest/bilinear, repeat/clamp, min/max data, varying vertex alpha, uncertainty); 218,664 sampled point checks inside stable footprints, no contradictory certified hit/discard classification; 4 explicit solid/hole/uncertain/seam checks. This is a numerical model, not shader execution.
- Expanded existing recording-device CTest for material adapter, exact automatic capture identity, atlas/work budget and certificate admission, mixed opaque/cutout regions, source-order/Morton/instanced metadata offsets, changed cutoff revision, cached reuse, trace bindings and atlas replacement fences, across Metal/Vulkan backend contracts. These C++ repository tests are registered but NOT RUN.
- GitHub source/diff reviewed. No full repository checkout, actual engine C++ build, CTest execution, GLSL/MSL compiler or real Metal/Vulkan acceptance available in this session. No image parity or timing claims.

```sh
cmake --build "$BUILD_DIR" --target nemi_lumaweave_hybrid_ao_gpu_layout_test --parallel
ctest --test-dir "$BUILD_DIR" --output-on-failure -R '^lumaweave_hybrid_ao_gpu_layout$'
```

## Remaining work

- Actual asset/image/virtual alpha atlas producer, automatic texture streaming/version handling, certified mip/filter coverage and compact sparse cutout metadata allocation.
- Real GPU shader compile and acceptance with alternating holes/solid pixels, bilinear and wrap seams, masked front surface with opaque geometry behind, deformed textured hair/foliage, mixed views, Morton refit and in-flight atlas changes. Measure unknown rate and traversal cost.
- Fractional transparency/transmission, shader-generated geometry, GLES support, host opt-in and full scene coverage. Integrate current main and validate before merge.
- No main merge, feature-complete claim or skill catalog/schema change.
