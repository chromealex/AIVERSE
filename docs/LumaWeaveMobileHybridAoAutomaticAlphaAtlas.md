# LumaWeave — automatic resource alpha atlas

Base: 6b074471. Completes the next implementation stage of the regional binary cutout tracer. Existing explicit atlas/resolver and opaque-only paths remain available. No change to native RT material semantics or genre-specific systems.

## Host API

Use the existing LumaHost::configureMobileAutomaticAoPbr before renderer draws. In HybridAoAutomaticCaptureSettings, set resourceAlpha.enabled=true and certificate.alphaCutoutCertified=true, along with the existing region/geometry/material/numerical certification. Leave alphaAtlas and alphaPageResolver empty; manual and resource-derived atlas configuration are mutually exclusive.

- resourceAlpha.mode=AllMipsEnvelope (default) represents the conservative global min/max alpha interval across the base and uploaded authored mip values, or across the base range for ordinary convex backend-generated UNORM mips. A mixed alpha mask can therefore yield unknown everywhere. This mode is deliberately conservative, not exact spatial mip parity.
- resourceAlpha.mode=BaseLevel preserves spatial coverage of the uploaded base image and its nearest/bilinear and repeat/clamp policy. Use it when the host explicitly certifies base-level ray coverage; it is not a guarantee of matching raster derivative-selected LOD, anisotropy or virtual page filtering.
- maxTexels defaults to 2,097,152 words, maximum 16,777,216; maxPages defaults to 4096. One constant white texel is reserved at offset 0 for genuinely untextured materials. epoch defaults to 1; change it at a safe view/arena boundary to rebuild an exhausted registry or change resource policies. UV/alpha error margins remain producer-certified.
- Host must still certify the complete scene, binary two-sided material policy and all numerical margins. Unsupported material graph/procedural hair/transmission paths retain their existing fail-closed behavior.

## Resource provenance

ModelAlphaCoverage.h retains compact immutable alpha bytes from a successful RGBA8 upload. Constant base images store a single byte. The shared CPU retention budget is 64 MiB of logical charged bytes across live leases (payload plus coverage record, not full allocator/control-block overhead), dimensions up to 4096x4096. Retention failure does not invalidate a successful raster texture upload; resource AO refuses absent coverage rather than sampling fabricated opaque data.

Model.cpp records the actual successfully uploaded image and filter/address settings before CPU RGBA and authored block data are released. Coverage-preserving mip generation and decoded explicit RGBA mip fallback include the uploaded smaller-mip extrema. Ordinary generated mips rely on the certified convex-filter envelope. ModelTextureCache upload, resident borrow, and speculative GPU promotion propagate the same coverage lease and texture identity as the actual shared GPU owner. ReleaseModel drops the image's provenance. Shared file cache excludes reduced VT fallbacks.

Existing ModelUploadSlices calls the same uploadStandaloneImage path for eligible images; masked images are left to uploadModel as before. Source invalidation/hot reload that creates a new immutable texture lease receives a new atlas page. In-place texture updates preserving a handle are NOT automatically detected by this implementation: native producers must invalidateRayAlphaCoverage on every alias before changing contents or sampler, or prefer immutable replacement. There is no arbitrary GPU-texture readback.

For virtualized masked images, resolve the full-resolution R8 virtualAlphaMask rather than the reduced RGBA colour fallback. Validate the actual live handle, dimensions, format, nearest/repeat policy, provenance and material image binding. Missing full-resolution alpha, retired/procedural image, native GPU block-compressed or HDR texture refuses this automatic resolver. Decoded RGBA8 fallback may be supported when provenance exists. Sparse VT page-table sampling, arbitrary native BC/ASTC/ETC coverage and dynamic GPU-only images remain open.

## Registry and GPU publication

- HybridAoAlphaRegistry is independent of the RHI. HybridAoAutoAlphaAtlas validates live model resource provenance then resolves through this bounded owner-thread registry. Weak shared-owner keys deduplicate texture leases without retaining unloaded source images. A private draft is committed only on successful capture sealing; cancelled capture cannot alter an old atlas. No new pages means reuse of the exact immutable atlas object.
- The append-only registry never moves or reuses offsets during an epoch. Unloaded resources leave their already published pages until an explicit reset. Atlas word capacity and page count are bounded. CPU atlas generations/drafts and retained source coverage are different allocations; the 64 MiB retention counter is not a global cap on all CPU atlas copies.
- Regional owner checks every old word against the new prefix and requires increasing atlas revision before reusing cached BLAS metadata. An append allocates a new immutable full atlas buffer, retains old atlas buffers through their actual last submission fences, and keeps compatible geometry, permutations, and TLAS resident. There are at most two retired buffers plus the current one. No synchronous GPU wait, stale fallback, or in-flight overwrite. A fourth simultaneous generation refuses until a previous one completes.
- Memory admission charges persistent scene, old and new atlas at the transient allocation peak, all retired generations, scratch and quality buffers. Work estimate charges uploaded texel count for automatic append-only atlas generations. This is full buffer reupload on append, not sparse subrange streaming. Changed old prefix, policy/capacity changes or incompatible arena require the existing completed-generation reset, with complete source descriptors. Stats include alphaAtlasUploads, retiredAtlasBytes, alphaBytes, alphaAtlasTexels and alphaAtlasPages.
- Cutout traversal special-cases a constant one-texel page, which is invariant under supported filtering/addressing and need not fail at a UV seam. Existing alpha/geometry uncertainty rules still apply. The actual engine shaders have not been driver-compiled in this session.

## Changed files

- engine/render/ModelAlphaCoverage.h, Model.h, Model.cpp: retention, upload/cache/promote/release integration and mutation contract.
- engine/render/LumaWeaveHybridAoAlphaRegistry.h, LumaWeaveHybridAoAutoAlphaAtlas.h, LumaWeaveHybridAoAlphaAbi.h: bounded resource registry, append-only generation identity and live texture adapter.
- engine/render/LumaWeaveHybridAoRendererCapture.h, Renderer3DRayTracing.cpp, LumaHost.h: automatic configuration and source admission.
- engine/render/LumaWeaveHybridAoRegionalOwner.h, LumaWeaveHybridAoAlphaTrace.h: copy-on-write atlas generations, fence accounting and constant-page traversal.
- tests/render/lumaweave_hybrid_ao_alpha_registry.cpp, tests/render/lumaweave_hybrid_ao_gpu_layout.cpp, CMakeLists.txt: standalone CPU acceptance and recording-RHI scenarios.

## Verification

Standalone C++20 acceptance compiled and executed from exact Git blobs copied into a temporary directory, using clang++ -std=c++20 -O2 -Wall -Wextra -Werror: **123602/123602 PASS**. Recompiled and reran the same source with AddressSanitizer + UndefinedBehaviorSanitizer and leak detection: **123602/123602 PASS**, no sanitizer diagnostics. Exact verified blob SHAs:

- ModelAlphaCoverage.h: 9432507a267eb229837e927c66fb2b2a1142c8ea
- LumaWeaveHybridAoAlphaAbi.h: 369486519b5bccfebef40737c7861d7a420e36d5
- LumaWeaveHybridAoAlphaRegistry.h: 03d707612fcae43881ce8308d7e7edb86baf7481
- lumaweave_hybrid_ao_alpha_registry.cpp: 82f27056aa146a1bab96478eb62b2903e1e6447a

The fixture exercises 512 deterministic publication attempts with growing pages, stable offsets/old snapshots, cancellation, deduplication, explicit mip envelopes, weak source lifetime, capacity/epoch resets and actual allocation-budget exhaustion/release. It is not a complete engine build. Recording-RHI tests for texture provenance, VT mask identity, changed handles, old/new atlas budgets, three in-flight generations, prefix refusal, source-order/Morton reuse and retirement are in the existing GPU layout fixture but have not been run in this session.

Registered independent CTest target:

```sh
cmake --build "$BUILD_DIR" --target aiverse_lumaweave_hybrid_ao_alpha_registry_test aiverse_lumaweave_hybrid_ao_gpu_layout_test --parallel
ctest --test-dir "$BUILD_DIR" --output-on-failure -R '^lumaweave_hybrid_ao_(alpha_registry|gpu_layout)$'
```

No repository checkout/full C++ engine build, CTest invocation against the full project, Metal/Vulkan shader compile, actual GPU acceptance, quality/timing or rendering parity was performed. No main merge.

## Next stages

- Fractional transparency/transmission with bounded multi-hit accumulation, clear material semantics and no incorrect opaque certification.
- Improve spatial mip coverage and sparse/compacted alpha metadata; native compressed, dynamic GPU images and real virtual texture page sampling.
- GLES backend, actual ECS/game/editor opt-in and full scene coverage, full Metal/Vulkan acceptance and integration with current main.

No skill schema/catalog changes. Feature branch remains unmerged; the implemented automatic resource path is not a claim that every texture format or host is supported.
