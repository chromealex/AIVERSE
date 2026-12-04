
## Metal and Vulkan kernel parity • 2026-12-04

Head 6b5759223944903b96d2d0a241eefd11e414ee5c

- docs/agent-handoffs/spectrafx-adreno-initial.md
- docs/devlog/systems.json
- docs/features/spectrafx-evolution-parity.json
- docs/spectrafx.md
- engine/fx/SpectraFxComputeShaders.h
- engine/gfx/vulkan/VkResources.cpp
- tests/SpectraFxKernelParity.h
- tests/render/vulkan_tests.cpp
- tests/spectrafx_cpu_gpu_parity.mm

SM-A057F first failed storage capability, then duplicate GLSL #version. Retain device format checks and allow only 2D RGBA32F. The Adreno 610 Vulkan 1.1.128 run of tests/render/vulkan_tests.cpp succeeded with 12/12 buffer versions and zero backend errors. Apple M3 Ultra MTL_DEBUG_LAYER=1 spectrafx_cpu_gpu_parity.mm passed including emitter playback. The shared 4096-slot test, 180 steps with non-contiguous and overwritten births, matched 1449 live slots, max position error 1.55e-6 m and zero age error on both devices. Auto Vulkan remains CPU. GPU sort and impact callback are Metal-only. Next verify the Vulkan billboard raster path and rerun combined Mac suite.
