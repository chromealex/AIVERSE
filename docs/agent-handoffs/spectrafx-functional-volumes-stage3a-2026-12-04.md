# Functional Volumes stage 3A — shared GPU sampler

Branch: feature/spectrafx-functional-volumes-20261204.
Source/fixture head: f4159d4f9db3e0091466e5736d143df11d5d8426.
Paths: engine/fx/SpectraFunctionalGpuData.h, SpectraFunctionalRenderShaders.h,
SpectraGpuVolumeRenderer.h, SpectraVolumeRenderShaders.h; tests/spectrafx_functional_volume_test.cpp;
docs/spectrafx-functional-volumes.md and feature manifest.

compileGpuProgram resolves timed parts and masks, transforms and conservative
bounds; 128-byte part, 48-byte mask, 32-byte header. drawFunctional uses existing
GpuVolumeRenderer, HDR/depth and material/lighting settings and same integration
shader body with analytic field sampling and RGB emission. Gas draw remains
supported, grid solver unchanged. Per-draw immutable buffer snapshots use the
canonical allocation ledger; actual lifetime and upload behavior must be
verified on RHI. No separate HDR renderer, external dependency, game authority,
dense functional field or precomputed frames.

Verification: source inspection and fixture additions only. Exact-source
CMake/CTest, MSL/GLSL compilation, Metal/Vulkan execution, GLES, device
performance and visual acceptance NOT RUN. No new native images. Source
changes may still contain compile/runtime defects. Current implementation
does not route functional effects through ECS scene/Graph v2 or support
hybrid mixing. Next: native shader and GPU regression, bounded upload reuse,
graph/asset/scene integration, mobile backend and capture. No merge/publish.
