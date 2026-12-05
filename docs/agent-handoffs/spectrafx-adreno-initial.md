# SpectraFX Adreno • 2026-12-04
Base bc798ccec. SM-A057F rejected Vulkan evolution before dispatch. VkResources excluded RGBA32F even when the physical device supports sampled and storage flags. Permit 2D storage only with both capabilities and repeat the Metal kernel fixture on Android.
