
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

## Billboard raster comparison • 2026-12-04

Head b0a51405f6dfc87098f6f855f547920e74552ccf

- docs/spectrafx.md
- tests/render/vulkan_tests.cpp

Two physical SM-A057F Vulkan backend runs passed. Three consecutive 64x64 frame pairs using 256 additive sprites showed 535, 552 and 562 bright red pixels. Mean absolute RGB error was zero for every pair. The shared kernel, readback and 12/12 buffer version checks passed. No release behaviour changes. Next rerun Mac quick with the combined changes.
