# STRATA Vulkan indexed release scope

Isolation commit ce0fa7959b9d065f7bed10d1f6608a4bf909addd on codex/strata-isolate-meshext. The full experiment is preserved at 866ae3350cfa6225730b6985e714e5828842da5b on codex/strata-vk-table. Only the isolation commit is needed on integration. No changes to plugins, public Device, Metal dispatch or the archive format.

Removed the extension-specific Vulkan device, pipeline, shader compiler, barriers, renderer marker, tests, CMake targets, roadmap and policy entry, docs/features/strata-vk-mesh.json and related usage instructions. Relative to origin/main the Vulkan backend changes are confined to engine/gfx/vulkan/VkCompute.cpp, VkDevice.h and VkResources.cpp for indirect synchronization, R32F and depth replay metadata. Retained canonical indexed fallback in engine/render/Renderer3DModels.cpp, Vulkan LOD instance decoding in ModelShaders.h and the editor cook.

Focused builds and logs under $BUILD_VOLUME/AIVERSE-builds/strata-vk-mesh/table/isolate. Reused glslang archives. cmake --build "$D/mac" -j5 and cmake --build "$D/android" -j5 passed, including vulkan_tests, vulkan_two_pass_hiz and vulkan_lod_fade. On macOS arm64 both shader compilation checks passed. GPU work skipped due to missing Vulkan loader. Separate NDK arm64-v8a API 26 binaries executed via adb from a temporary shell directory on Samsung SM-A057F. The directory and binaries were removed afterwards. See device.log.

Adreno 610 Vulkan 1.1.128 passed 33x17 two-pass Hi-Z including both middle slots and disocclusion. Ran AIVERSE_REQUIRE_GPU_LOD=1 with AIVERSE_GPU_COMPACT_DRAW_RECORDS=0 and 1, each passing grouped=0 and 1. A separate temporary harness used the unmodified gpuParity(true) function from the preserved branch's tests/render/strata_vk_mesh.cpp to compare four indexed frames with pooled offsets, raw indices, tables and invalid range. All four matched. vulkan_tests reported 12/12 dynamic buffer frames and zero errors.

Structural check_feature.py passed for strata-metal-mesh, gpu-lod-crossfade and strata-two-pass-hiz manifests. Integration owner runs merged-tree validation and readiness.
