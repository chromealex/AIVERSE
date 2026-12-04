# Vulkan GPU LOD pair integration

Stage `d7cec786e03fdd5e0c7331c57b11fd6ab9ad3cf7`, base `111013cd2`, branch `codex/strata-vk-table`.

## Ownership and paths

`engine/render/GpuSceneDrawCommands.h` now admits Vulkan compute with indirect first-instance support. The new `engine/render/GpuSceneDrawCommandsVulkan.h` matches the 176-byte records, 20-byte indexed arguments and 24-byte dense output. Records and outputs use existing immutable Storage buffers. Vulkan writes use checked transfers and publish the frame slot only after dispatch succeeds. The existing Vulkan compute-to-indirect barrier orders raster reads. The three submission pools cover the two Vulkan frames in flight.

`engine/render/Renderer3DModels.cpp` still owns model eligibility and CPU fallback. `engine/render/ModelShaders.h` decodes the two tag intervals only for Vulkan single-instance LOD draws. A zero tag keeps the CPU coverage. `engine/gfx/vulkan/VkShaderCompiler.cpp` excludes mesh stages from the vertex-only instance builtin. Vulkan selection uses the GL clip-space near plane before remapping depth. No additional production readback.

Other paths are `CMakeLists.txt`, `tests/render/vulkan_lod_fade.cpp`, `docs/features/gpu-lod-crossfade.json`, `docs/devlog/systems.json`, `docs/strata.md`, `docs/agent-handoffs/gpu-lod-vulkan-initial.md`.

## Verification

Focused harness under `$BUILD_VOLUME/AIVERSE-builds/strata-vk-mesh/table` (B). Built the Vulkan RHI and production shaders with vendored glslang, no source overlays. Android NDK 27.0.12077973 arm64-v8a, API 26, static C++ runtime.

- `cmake --build "$B/android" --target aiverse_vulkan_lod_fade_tests -j8` passed. Pushed the standalone test to a temporary shell path on Samsung Galaxy A05s, without installation. With `AIVERSE_REQUIRE_GPU_LOD=1`, ran twice with `AIVERSE_GPU_COMPACT_DRAW_RECORDS=0` and `=1`. Both passed on Adreno 610, Vulkan 1.1.128. Each exercised 9 x 16 complementary pixels, paired base-instance tags, base vertex and first-index offsets, disabled and frustum-rejected records, reversal, shadow floor, scale, negative visible Z and near-plane fallback. Compact mode additionally checked the visible count.
- The fixture uses the production command generator and model vertex shader. It compiles the production fragment shader and renders its dither code with an additive diagnostic colour. It is an offscreen RHI fixture, not a complete game or combined Hi-Z run.
- `cmake --build "$B/mac" --target aiverse_vulkan_lod_fade_tests aiverse_strata_vk_mesh_tests -j8` passed. CPU shader compilation passed. Mac Vulkan runtime skipped 77 (no loader). `"$B/mac/aiverse_strata_vk_mesh_tests"` passed the mesh, table and indexed shader regression.
- `clang++ -std=c++20 -arch arm64 -mmacosx-version-min=15.6 -DAIVERSE_STRATA_STAGING_ENABLED=1 -I. -Ithird_party/imgui -Ithird_party/meshoptimizer/src -Ithird_party/lua -fsyntax-only engine/render/Renderer3DModels.cpp` passed.
- Structural manifest check passed. Strict readiness remains blocked by performance, broader platform coverage and the older Metal report's different source tree.

Next verify combined Hi-Z and model pairs in the integrated tree, run same-scene measurements and the merged-tree Mac quick gate.
