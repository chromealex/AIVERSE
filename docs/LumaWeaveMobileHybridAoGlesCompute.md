# LumaWeave mobile hybrid AO — GLES compute backend

## Scope and baseline

Base: `72f7a5411d5d54938e6d70221a7422fad5429e33` (spatial mip coverage).
Implementation and test-registration head: `fc8e33ffd29b90681267215f38f403a772219431`.
Feature branch only; no main merge.

This stage implements the native GLES 3.1+ low-level compute path. It does NOT enable the final GLES PBR/HDR composite or claim production mobile acceptance.

## Architecture / API

- ComputeDesc now has explicit GLES opt-in and logical SSBO/sampled-resource masks. Device::supportsGlesComputeResources(storageBlocks, sampledTextures) reports admission against real context limits. Existing unsupported backends default to false.
- GlesComputeSource.h translates the deliberately restricted portable GLSL subset to ES 3.10, compacts sparse SSBO/sampler bindings and preserves UBO binding 8. Nonzero descriptor sets, push constants, image writes, unsupported sampler/layout types and missing required declarations are rejected. Only explicitly opted-in kernels use this path.
- GlesComputeRuntime.h handles version/procedure/limit discovery, compile/link, reflection of active SSBOs, samplers and UBOs, uniform snapshots, checked logical dispatch, barriers and graphics-state restoration. GLES 3.0, WebGL2 and desktop GL 3.3 are not advertised as compute-capable.
- GfxGL.cpp provides storage-bindable buffers, checked buffer uploads/copies, fenced bounded asynchronous status readback and debug readback outside frames. Small native storage allocations are padded to the reflected minimum of 16 bytes without enlarging logical source ranges. A missing/failed completion fence does not advance completion. Explicit uncompressed mip chains are validated and uploaded in full (rather than ignoring the supplied level payloads).
- LumaWeaveHybridAoComputeBackend.h separates capability admission from kernel creation. Opaque traversal needs four SSBOs, instancing five, alpha/transmission six, instanced alpha/transmission seven. Receivers also need two sampled textures. Each kernel's actual resource count is checked independently. Unsupported configurations refuse admission instead of silently substituting a different trace mode.
- Portable registrations cover gather/build, Morton operations, regional TLAS, instance build, adaptive quality, receiver/ray generation, weighted resolve, temporal resolve, alpha gather and software tracing. Geometry sources validate actual storage compatibility. RtDeform uses its storage-source variant for GLES; no device addresses, bindless textures or hardware RT required.
- Existing Metal/Vulkan shader contracts and native hardware tracing remain separate. Existing alpha-cutout, fractional-transmission and spatial-mip semantics are retained.

## Changed files

- RHI: engine/gfx/Gfx.h, engine/gfx/GlesComputeSource.h, engine/gfx/gl/GfxGL.cpp, engine/gfx/gl/GlesComputeRuntime.h.
- LumaWeave: engine/render/LumaWeaveHybridAo{ComputeBackend,AlphaGather,GeometryRing,GpuBuild,GpuGeometryOwner,GpuMorton,GpuSources,InstanceBuild,Quality,Rays,Receivers,RegionalArena,RegionalOwner,RendererCapture,SoftwareOwner,SoftwarePublication,SoftwareTrace,Temporal,Weighted}.h.
- Deformation: engine/render/RtDeform.cpp.
- Tests: tests/render/gles_compute_source.cpp, tests/render/lumaweave_gles_compute.cpp, CMakeLists.txt.

## Verification actually performed

Standalone C++20 source admission/remapping test: **2579/2579 PASS**, with -Wall -Wextra -Werror. ASan + UBSan + leak detection also PASS with no reported diagnostics. The local source/header copies were checked against Git blob hashes aa86f59c2deabdae09f478b66ed5d6fa1eeb881f and e49b0d482050ff270497a2ff76eea324767e14e2 respectively.

Direct EGL driver validation: Mesa llvmpipe (LLVM 19.1.7, 256 bits), OpenGL ES 3.2, Mesa 25.0.7-2, surfaceless software-rendering context.

- Sparse SSBO remapping and mixed two-sampler compute: real compile, link, reflection, dispatch, barrier, fence and mapped readback. 128 output words per shader checked, including untouched dispatch tail: **256/256 PASS**.
- Exact LumaWeave generated shader sources were copied locally and cross-checked against the committed source extraction (FNV-1a/length: gather bf10cde4/2061, build a86fb60a/1537, opaque trace 16dcd5a5/6762). Using the committed remapper, all three compiled, linked and executed on the GLES context.
- Gather: 12 output words match the expected triangle.
- BVH build: 12 output words match the expected node bounds and links.
- Opaque trace: 3 rays; hit at distance 1, miss and uncertain vertex-edge hit produce the expected evidence. All passed.

These are real driver executions through direct GL calls, not an execution of the newly integrated GLDevice runtime. llvmpipe is a CPU software GL driver, not physical mobile GPU validation. The complete engine C++ build and integrated EGL CTest could not be run in this environment; the checkout and GLES/EGL development toolchain were unavailable. Do not mark the integrated fixture PASS.

## Reproducible acceptance targets

```bash
cmake --build <build-dir> --target aiverse_gles_compute_source_test aiverse_lumaweave_gles_compute_test
EGL_PLATFORM=surfaceless ctest --test-dir <build-dir> -R '^(gles_compute_source|lumaweave_gles_compute)$' --output-on-failure
```

The native EGL fixture is Linux-only and registered with skip return code 77 for a missing context/version. A supported baseline context with a compute failure is a failure, not a skip. It exercises production GLDevice, nontrivial Morton build/refit, direct trace evidence, fenced readback, receiver/ray/resolve/quality compilation, optional temporal, cutout and fractional/instanced variants according to resource limits. A skipped optional variant is not evidence that that variant works.

## Limits and next steps

1. Finish GLES PBR output: implement a supported image-write or raster-composite route, plus the required depth/G-buffer capture/replay path. Existing HDR/storage-image and exact depth replay gates have deliberately not been relaxed.
2. Run the integrated Linux EGL test and compile the Android GLES backend. Test actual GLES 3.1/3.2 devices, including minimal SSBO limits and unsupported ES 3.0 fallback.
3. Exercise real scene integration in game/editor hosts, pose/deformation, alpha atlas/cutout, transmission, temporal history and resource lifetime under context/fence failure.
4. Run final Metal/Vulkan/GLES GPU acceptance and measure performance and memory on hardware before merge.

No skill/catalog schema change in this stage. No release-ready claim.
