# LumaWeave — GLES PBR / HDR indirect diffuse composition

Base: 6636dc105b41e29c3b61135f291bee875d52300f.
This stage connects the previous low-level GLES software AO compute path to the
existing renderer-owned HDR diffuse sideband. It does not port the separate
LumaWeave screen direct-light producer or activate every game/editor host.

## Architecture and capability contract

- GLES uses the existing same-pass opaque MRT: RGBA16F scene color, surface
  G-buffer and exact indirect diffuse lobe, with the original depth attachment.
  The existing Renderer3D target admission, per-material lobe certification,
  MRT failure fallback and budget (16 logical bytes/pixel for lobe + output)
  remain in force. No new depth replay is claimed: supportsExactDepthReplay()
  remains false on GLES, and the combined specular-MRT/replay route remains
  gated. No hardware RT dependency.
- The existing shared guided composite shader reconstructs positions/normals
  from depth/surface, evaluates the four low-resolution AO/history samples,
  rejects incompatible guides and preserves unknown/rejected contributions.
  It adjusts ONLY the certified indirect diffuse lobe in linear HDR, before
  the resumed transparent/mirror/overlay phase and downstream tone mapping.
  It preserves scene alpha. Existing weighted and temporal layouts are reused.
  No multiplication of the entire scene, or fabricated lobe from lit color.
- LumaWeaveHybridAoComposite.h opts that exact GLSL shader into native ES 3.10
  using one SSBO, five sampler2D inputs, one std140 UBO and a separate write-only
  rgba16f image2D. Actual AO buffer extents are checked. GLES composite admission
  requires compute, HDR, MRT and RGBA16F image storage capability as well as the
  chosen trace mode's existing SSBO/sampler limits.
- HybridBackendResources::softwareGlesReady is an explicit effect-specific
  flag. GLES can select SoftwareCompute only for an admitted AO path; other
  fused hybrid effects are not implicitly ported. ES3.0/WebGL2 continue to
  refuse compute. No implicit downgrade of fractional visibility to native RT.

## GLES RHI

- ComputeDesc::glesRgba16fOutput is opt-in. The portable source remapper
  accepts only the single write-only RGBA16F image2D at image binding 0, in
  the mixed resource layout; it preserves the independent sampler and SSBO
  namespaces and UBO binding 8. Missing or extra image declarations,
  other formats, nonzero image bindings, read-write images and unsupported
  layouts refuse translation. Other portable kernels retain their old ABI.
- GlesComputeRuntime queries real ES version/entry points, compute image
  uniform count, image-unit and combined-output limits. It checks reflection
  of the declared image type/slot and existing UBO/sampler/SSBO resources.
  A dispatch without the required image or with a sampled/write alias is
  refused; the image binding is released at endCompute and graphics caches
  are invalidated through the existing GLDevice path. Ordered memory
  barriers cover the compute image writes and subsequent framebuffer copy.
- GLDevice supports only single-level, single-sample, 2D RGBA16F storage
  render targets here. Allocation uses immutable glTexStorage2D, validates
  framebuffer completeness, and reports the storage flag in resource
  diagnostics. No other storage format, multisample/mip image, or GLES3.0
  capability is inferred. HDR copyColor is a checked same-size/same-format
  offscreen framebuffer blit with no sampling/output feedback, format
  conversion or default framebuffer fallback. It rejects active passes,
  compute encoders, aliased/mismatched resources and incomplete FBOs/errors.
  Ordinary RGBA8 copy remains supported. GPU/fence health rules remain.

## Explicit AO-only host API

- LumaWeavePostProcess::initializeSoftwareAoOnly(device) initializes the
  composite without creating the Metal/Vulkan screen direct-light producer.
  aoReady() reflects AO capability; ready() retains its existing direct-light
  producer meaning. softwareAoOnly() reports the mode. Direct-light enabled
  state cannot be turned on in AO-only mode. The wrapper continues forwarding
  the downstream post-process and existing light/render hooks.
- LumaHost::enableMobileSoftwareAoOnly(device, downstream, legacy) creates
  the AO-only wrapper. The caller must install host.pipeline as the view's
  PostProcess (rather than choosing the wrapper solely based on host.enabled).
  host.enabled stays false, so existing legacy direct-light routing and update
  behavior remain unchanged. mobileAoAvailable() admits the AO-only host or
  the existing direct-light owner; softwareAoOnlyEnabled identifies the new
  mode. Shutdown resets the mode and drains existing fence-owned resources.
- After beginScene and pipeline->beginView(token), configure the existing
  software/shared/deferred/automatic AO request before rendering. The complete
  scene/coverage, numerical and exact-lobe certificates and independent budgets
  remain required. GLES is software-only and still refuses unsupported rigid
  motion-raster requests; external certified motion and the already ported
  temporal kernel are not implicitly validated on a real scene by this stage.
- Actual game/editor/ECS call sites still need explicit opt-in, current-view
  authoritative source enumeration and acceptance. Full native direct lighting,
  native RT and unrelated fused effects remain separately gated.

## Changed files

- engine/gfx/Gfx.h, engine/gfx/GlesComputeSource.h,
  engine/gfx/gl/GlesComputeRuntime.h, engine/gfx/gl/GfxGL.cpp
- engine/render/LumaWeaveHybridAoComposite.h,
  engine/render/LumaWeaveHybridBackendPolicy.h,
  engine/render/LumaWeavePostProcess.h, engine/render/LumaHost.h
- tests/render/gles_compute_source.cpp,
  tests/render/lumaweave_gles_pbr.cpp, CMakeLists.txt

## Verification actually performed

Standalone C++20 remapper regression from exact Git blobs copied locally:
**2589/2589 PASS** with clang++ -std=c++20 -O2 -Wall -Wextra -Werror.
Recompiled with AddressSanitizer, UndefinedBehaviorSanitizer and leak detection:
**2589/2589 PASS**, no reported sanitizer diagnostics.

Verified source Git blob SHAs:
- GlesComputeSource.h: f043519cf8d9f8a03b1710d710cc9512005c284b
- gles_compute_source.cpp: aad95ba0ecd5400f5e395d71d4b479549d4997cc

Real surfaceless EGL driver smoke test: Mesa 25.0.7-2, llvmpipe LLVM 19.1.7,
OpenGL ES 3.2 (CPU software GL driver, NOT physical mobile GPU). Extracted
the exact composite GLSL from the committed shader fragments, cross-checked
the source length (3645 bytes) and FNV-1a (fb48e3e2), and translated it using
the exact committed C++ remapper. Compile/link and reflection of the image
and all five sampler slots passed. Used native GL calls to bind a real depth
texture, RGBA16F inputs, SSBO/UBO and immutable RGBA16F output. Dispatch and
barrier followed by float readback matched all 64 channels of an 8x2 fixture:
ordinary AO, invalid lobe, zero confidence, sky, replay reference mismatch,
darken-only rejection, partial confidence and invalid surface. A native
same-format framebuffer blit back to the separate HDR scene matched all 64
channels again, exactly. HDR values above 1 and alpha 0.75 were preserved.

These are real driver operations, not execution of the production GLDevice
C++ integration. The environment has EGL runtime but no complete repository
checkout or EGL/GLES development headers. The new production fixture is
registered but NOT compiled/run here. It uses the runtime archive, synthetic
same-pass MRT draw with depth, guided composite, alias/non-storage refusal,
HDR copy/readback, raster reopen, and AO-only host/deferred request lifecycle.
It is not a full scene/actual model shader acceptance. No measured GPU
performance or physical-device claim.

## Acceptance commands (Linux EGL)

```bash
cmake --build "$BUILD_DIR" --target aiverse_gles_compute_source_test aiverse_lumaweave_gles_compute_test aiverse_lumaweave_gles_pbr_test --parallel
EGL_PLATFORM=surfaceless ctest --test-dir "$BUILD_DIR" --output-on-failure -R '^(gles_compute_source|lumaweave_gles_compute|lumaweave_gles_pbr)$'
```

The PBR test reports SKIP 77 for a missing context/version or unavailable
HDR/compute capability. A supported context failing the admitted integration
is a failure. The skip is not acceptance evidence.

## Next stages

- Wire explicit AO opt-in to real game/editor/ECS view hosts while preserving
  legacy lights, complete source coverage and per-view resource ownership.
- Compile full engine, Android GLES and Linux EGL integration; validate
  actual Renderer3D model/terrain/STRATA/VIVID/MotionWeave MRT and deferred
  AO in real scenes, with Metal/Vulkan regression and physical mobile GLES
  acceptance. Measure GPU costs and unknown rates, and integrate current main.
- Additional native compressed/dynamic textures, actual sparse virtual
  texture sampling and richer transmission remain outside this stage.

Feature branch only; no main merge, skill/catalog schema change or
production-readiness claim.
