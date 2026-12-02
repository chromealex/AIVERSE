# LumaWeave — scalar layered transmission in software AO

Base: 8b1891ea. Adds explicit fractional-opacity sheet traversal to the regional software BLAS/TLAS implementation, including Morton/refit and object-local instancing. This is a bounded scalar straight-ray transmission model for ambient visibility, not a refractive, spectrally coloured or volumetric light transport solver.

## Host API and material contract

- Set HybridAoSoftwareCertificate::transmissionCertified=true together with alphaCutoutCertified=true and all existing snapshot, complete-coverage, numerical and two-sided-occluder certifications. transmissionTolerance defaults to 0.02 (absolute interval width in [0,1]); nonfinite or out-of-range values refuse admission.
- Explicit regional GPU producer: use the existing immutable alpha atlas and HybridAoGpuIndexedSource::alpha. For an independent fractional sheet, set enabled/certified, flags |= kHybridAoAlphaFractional and cutoff=0. factor is opacity, not transmission. A constant white atlas page with factor=1-T represents a host-certified scalar sheet of transmission T. Texture alpha and optional vertex alpha multiply this factor, with the existing UV transform and conservative error/coverage rules. Opaque triangles and binary cutouts can coexist with fractional sheets.
- Automatic renderer: use the existing automatic resource atlas or manual atlas/page resolver; enable the transmission certificate. Ordinary AlphaMode::Blend materials derive opacity from baseColor alpha * texture alpha * vertex alpha (unless vertex alpha stores AO) * draw tint alpha. Different opacity/material descriptors have different exact capture identities; matching immutable geometry and semantics still share BLAS. The alpha page resolver cannot select material mode. Existing supported binary masks remain binary. Unsupported additive/graph/procedural coverage, physical subsurface/transmission materials and other unsupported model blend modes refuse this path. Existing explicitly excluded water/fade/custom effects remain subject to the host coverage policy. Raw/custom thin sheets can be provided through the explicit snapshot API.
- Material::thinTransmission and SubsurfaceMode::Thin/Volume are NOT automatically mapped to scalar opacity: they have different rendering semantics. No physical refraction, Fresnel interface transport, Beer-Lambert volume thickness, coloured extinction, scattering, or raster transparency replacement is implemented here. The host must certify each sheet crossing as an independent event (no accidental duplicate/coincident surface submissions).
- Native hardware AO is not an equivalent fallback for fractional evidence. LumaHost automatic and explicit snapshot overloads select softwareOnly for transmission, including failed publication. A successfully queried generic deferred snapshot also disables native fallback when it declares transmission. A custom deferred provider that may fail before returning its certificate must request softwareOnly from the outset. Flat GPU and CPU/shared SDF publication reject fractional certification.

## Traversal and evidence

Each ray walks the same bounded BVH segment and evaluates existing conservative UV/alpha intervals at each certified intersection. For fractional opacity a_i at distance t_i and radius R:
- Unweighted scalar throughput T = product(1-a_i) across the complete segment; any certified opaque or surviving binary cutout makes T=0.
- Distance-weighted AO heuristic V = product(1-a_i*(1-smoothstep(0,1,t_i/R))) for fractional crossings, multiplied by the existing nearest binary blocker's distance falloff if there is one. All fractional crossings in the segment contribute, including those behind a binary blocker. This commutative heuristic is not an ordered first-event probability estimator. It deliberately keeps the original nearest-binary AO behavior and avoids allocating/sorting per-ray hit lists.
- Lower/upper opacity and intersection distance intervals yield lower/upper factors. Float products are widened by 1e-5 per multiplication and clamped to [0,1]. Existing numerical certification remains required. Up to 32 fractional intersections per ray, with the existing node visit/stack caps; overflow, malformed metadata, uncertain geometry/UV/cutout, or excessive accumulated interval width returns unknown instead of guessing. Both throughput and visibility widths must fit transmissionTolerance.
- New evidence mode validity.y=2: distance[0] is midpoint V, distance[1..2] bound V, distance[3] is midpoint unweighted T. This is not a nearest-distance hit record. Weighted resolve explicitly selects mode counts.w=1 for transmission, uses V for bent-normal weighting, and accumulates lower/upper visibility bounds with unknown rays contributing [0,1]. Native/opaque resolve stays in mode 0. Unweighted T is retained in per-ray evidence; the current PBR composite uses weighted AO, not a general transmission lobe.
- Separate Metal/Vulkan shader variants and temporal history domains 8/9 for regional/instanced fractional AO; previous domains unchanged. Changing transmission tolerance or mode invalidates the publication revision as appropriate. Opaque or cutout-only scenes cannot reuse cached fractional BLAS under a weaker certificate.
- Existing triangle/node/alpha metadata/evidence strides are unchanged. The software trace uniform block grows to 80 bytes, with a transmission settings row. No additional per-ray layer buffers. Fractional logical trace admission is 768 units per visit (binary alpha remains 512). These are conservative work accounting estimates, not measured GPU cycles.
- New diagnostics: activeTransmissionTriangles and transmissionPrimitives. Resource atlas generation, memory budgets and GPU fence rules remain unchanged.

## Changed files

- engine/render/LumaWeaveHybridAoAlphaAbi.h, LumaWeaveHybridAoAlphaTrace.h
- engine/render/LumaWeaveHybridAoSoftwareTrace.h, LumaWeaveHybridAoSoftwareOwner.h, LumaWeaveHybridAoSoftwarePublication.h
- engine/render/LumaWeaveHybridAoWeighted.h, LumaWeaveHybridAoOwner.h, LumaWeaveHybridAoTemporal.h
- engine/render/LumaWeaveHybridAoRegionalOwner.h, LumaWeaveHybridAoGpuGeometryOwner.h, LumaWeaveHybridAoGeometryRing.h
- engine/render/LumaWeaveHybridAoGpuSources.h, LumaWeaveHybridAoRendererCapture.h, Renderer3DRayTracing.cpp
- engine/render/LumaWeavePostProcess.h, LumaHost.h
- tests/render/lumaweave_hybrid_ao_gpu_layout.cpp, tests/render/lumaweave_hybrid_ao_transmission_math.cpp, CMakeLists.txt

## Verification

Standalone C++20 reference compiled and executed from exact Git blobs copied to a temporary directory, using clang++ -std=c++20 -O2 -Wall -Wextra -Werror: **274615/274615 PASS**, 8192 randomized rays and 131072 sampled double-precision truth checks. Recompiled/reran with AddressSanitizer, UndefinedBehaviorSanitizer and leak detection: **274615/274615 PASS**, no sanitizer diagnostics. Exact verified blob SHAs:

- LumaWeaveHybridAoAlphaAbi.h: f4d3239bb93e926f51820089eb1080967c681049
- lumaweave_hybrid_ao_transmission_math.cpp: 429fc413d7a18513b6023e6382075c4228a0b1ff

This fixture validates the source ABI and independent scalar interval reference, including traversal reorder, opaque termination of raw transmission, ambiguity, invalid material flags and the 32-layer cap. It does NOT execute GLSL/MSL or the engine traversal. Recording-RHI regressions were added for blend material admission, exact capture identity, mixed opaque/mask/fractional BLAS, SourceOrder/Morton/instanced publication, budgets, cached downgrade refusal, temporal revision, weighted resolve mode and resource lifetime. They have not been executed in this session.

```sh
cmake --build "$BUILD_DIR" --target aiverse_lumaweave_hybrid_ao_transmission_math_test aiverse_lumaweave_hybrid_ao_gpu_layout_test --parallel
ctest --test-dir "$BUILD_DIR" --output-on-failure -R '^lumaweave_hybrid_ao_(transmission_math|gpu_layout)$'
```

No repository checkout/full engine C++ build, full project CTest, actual Metal/Vulkan shader compilation, GPU image parity or timings were performed. No main merge.

## Remaining work

- Actual GPU acceptance for overlapping sheets, mixed binary/fractional scenes, UV interval boundaries, instanced and deformed geometry, high layer counts and native/opaque regression parity. Measure unknown rate and GPU cost.
- Spatial mip coverage optimization and more compact/streamed alpha metadata, native compressed and dynamic GPU images.
- Physically richer transmission (ordered transport, spectral/coloured extinction, thickness, refraction) if required beyond scalar AO.
- GLES backend, actual ECS/game/editor opt-in and complete world coverage, integrate current main and final acceptance.

No skill schema/catalog changes. This is the scalar software AO transmission implementation stage, not a feature-complete physically based transparent renderer.
