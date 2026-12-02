# LumaWeave — spatial conservative alpha mip coverage

Base: 622061c7. Adds an opt-in spatial alternative to the existing global all-mip alpha envelope, shared by binary cutouts and scalar fractional transmission. Geometry, alpha metadata and ray evidence strides, existing arena/fence rules and the genre-independent renderer contract are unchanged.

## API and selection

- Enable the existing automatic resource atlas and certificate, then choose HybridAoResourceAlphaMode::SpatialMipEnvelope in HybridAoAutomaticCaptureSettings::resourceAlpha.mode. Existing AllMipsEnvelope (default) and BaseLevel policies remain unchanged. As before, policy/epoch changes require safe arena reset; the host certifies actual texture sampling, numerical margins and complete scene coverage.
- SpatialMipEnvelope selects a spatial grid only when exact uploaded mip provenance exists, the grid improves the global interval, and its pages fit the current atlas budget. If the source has opaque driver-generated mip data, spatial retention is unavailable, the grid adds no information, or it is too large for the remaining atlas budget, use the conservative global interval instead. A source without mips retains existing base-level behavior. If even the fallback page cannot fit, refuse capture as before.
- Supported exact provenance: coverage-preserving RGBA8 mip uploads and explicitly uploaded decoded RGBA8 authored mip chains. Full-resolution virtual R8 alpha masks also support optional deterministic CPU-authored mip chains: set Image::virtualAlphaExplicitMips before upload, or pass explicitAlphaMips=true as the new last argument of configureModelVirtualMaskedFallback. The default remains the existing backend-generated mip policy. The explicit R8 option changes the mip filtering kernel to integer area averaging (including NPOT tails); it is not a promise of bit-identical driver-generated mip values. If an explicit allocation or level upload fails, retire the failed texture and use the prior generator/global-envelope path. Native compressed textures, procedural GPU-only sources and actual sparse VT page sampling retain prior limitations.

## Conservative spatial representation

- Each grid dimension is min(source base dimension,64), so at most 4096 cells per texture. Each cell covers a closed normalized UV rectangle. For each actual uploaded mip, compute all possible nearest/bilinear source tap indices over that rectangle using integer rational arithmetic, apply the actual repeat/clamp mode, and union the byte extrema. The resulting min/max interval encloses every convex interpolation of the included texels, including trilinear interpolation between adjacent levels. It may be deliberately loose because it uses tap extrema, not exact filter-weight extrema.
- The full sampled mip chain must be known, including any authored coverage adjustments. No spatial claim is derived by reconstructing unknown hardware-generated mips. The global range remains the fallback. The host still certifies sampler/filter and arithmetic error, and must not infer anisotropic or arbitrary procedural filtering from this representation.
- Retained spatial cells cost up to 8192 payload bytes per immutable CPU alpha lease (two bytes per cell), charged within the existing 64 MiB retained-alpha budget. They do not retain all decoded mip pixels. Failure to allocate or fit the optional cells falls back to the existing base/global lease if possible. Base-level constant alpha is preserved even if an explicitly authored smaller mip differs. A source atlas page costs up to 16384 payload bytes (four bytes per cell); all atlas generations retain existing GPU budgets and submission fences.
- New kHybridAoAlphaSpatialCells flag identifies nearest-indexed spatial hulls, not an actual change to source sampler filtering. The existing 64-byte metadata carries it, with dimensions bounded to 64 and nearest cell addressing required. On a hit, union up to 2x2 cells intersecting the certified UV uncertainty rectangle, including repeat seams and clamp boundaries. Wider uncertain footprints remain unknown. This keeps at most four atlas fetches per spatial hit, within the prior logical trace-work estimates. Existing exact nearest/bilinear pages keep their original handling.
- Existing append-only registry keys, immutable generation reuse and prefix verification are unchanged. New pages append without shifting old offsets; old atlas buffers remain pinned by fence. Renderer capture stats expose alphaSpatialPages (number of registered spatial pages in the current atlas registry, not a count of visible rays).
- The improvement is spatial discrimination versus a global interval, not guaranteed exact opacity for every mip. A fully mixed texture may remain unknown, especially where coarse mips span holes and solid regions. No GPU performance or unknown-rate improvement is claimed without real rendering acceptance.

## Changed files

- engine/render/ModelAlphaSpatialCoverage.h: bounded exact mip views, rational conservative hulls and optional deterministic R8 mip generator.
- engine/render/ModelAlphaCoverage.h, Model.h, Model.cpp: immutable retained provenance, budget accounting and upload integration.
- engine/render/ModelVirtualTextureFallback.h: optional explicit virtual-mask mips.
- engine/render/LumaWeaveHybridAoAlphaRegistry.h, LumaWeaveHybridAoAlphaAbi.h, LumaWeaveHybridAoGpuSources.h, LumaWeaveHybridAoAlphaTrace.h, LumaWeaveHybridAoRendererCapture.h: policy, spatial page flags, bounded traversal and diagnostics.
- tests/render/lumaweave_hybrid_ao_spatial_mips.cpp, CMakeLists.txt: standalone C++20 acceptance and CTest registration.

## Verification

Copied the exact committed source blobs into a temporary local directory; verified their Git blob hashes. Compiled and ran with clang++ -std=c++20 -O2 -Wall -Wextra -Werror. The initial strict compile found a misleading-indentation warning in the registry counter; corrected in 41dd7dd3. The final run passed **657426/657426** checks, including **524288** sampled nearest/bilinear/trilinear values across randomized exact mip chains, NPOT dimensions, repeat/clamp and bounded UV guards. The same exact sources passed with AddressSanitizer, UndefinedBehaviorSanitizer and leak detection, no diagnostics.

Exact tested blob SHAs:
- ModelAlphaSpatialCoverage.h: d7c83ae456836233b27481bd7dfc54239b31ae3f
- ModelAlphaCoverage.h: 994771a59a83bfcfe579162e1ad3ce2a61cf5df8
- LumaWeaveHybridAoAlphaAbi.h: 27ff9832414d518cdfebf3caf744e53dd8f01492
- LumaWeaveHybridAoAlphaRegistry.h: 58735e677b9a535cd188f3af4d12ab5fa7ce21b2
- lumaweave_hybrid_ao_spatial_mips.cpp: c28c2ee2fcc98a0b7eefc7c803fc4a0de6869e4e

The fixture also exercises a striped alpha mask for which a spatial interval can certify a region that a global interval cannot, stable append prefixes, atlas budget fallback, explicit chain validation, base-level constant preservation and CPU retention release. It does not compile Model.cpp or execute the shader. Full repository engine build, CTest invocation against the configured project, real Metal/Vulkan R8 upload/driver shader acceptance and measured rendering performance remain unverified.

```sh
cmake --build "$BUILD_DIR" --target aiverse_lumaweave_hybrid_ao_spatial_mips_test aiverse_lumaweave_hybrid_ao_gpu_layout_test --parallel
ctest --test-dir "$BUILD_DIR" --output-on-failure -R '^lumaweave_hybrid_ao_(spatial_mips|alpha_registry|transmission_math|gpu_layout)$'
```

## Next stages

- GLES compute backend and storage/dispatch capability admission (ES 3.1+; no promise of software compute on ES 3.0).
- Actual ECS/game/editor opt-in and complete world coverage; validation of real STRATA/VIVID/MotionWeave/terrain scenes.
- Real Metal/Vulkan/GLES acceptance of the shader and texture upload path, including GPU-generated fallback mips, VT R8 explicit chains, cutouts and fractional opacity, plus measured unknown rate and cost.
- Native compressed/dynamic GPU texture provenance and more compact/streamed alpha metadata remain future improvements. No main merge or release-ready claim.
