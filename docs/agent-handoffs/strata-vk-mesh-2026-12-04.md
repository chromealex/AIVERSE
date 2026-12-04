# STRATA Vulkan mesh stage — 2026-12-04

Implementation `13c4cbb6005aa757cf006f5b55d49284f28adbf7` on `codex/strata-vk-mesh`, base `386f44a1d7c0cb469432e0dd1c6017ba35fe36ea`. Integrate after the companion `codex/strata-metal-mesh` change that adds `Device::drawMeshTriangles`, `Device::meshDrawCount` and the rigid GLSL marker in `engine/render/Renderer3DModels.cpp`. Tests used its three-line `engine/gfx/Gfx.h` change in the working tree. That shared change is deliberately outside this commit.

## Ownership

- `engine/gfx/vulkan/GfxVulkan.cpp`, `engine/gfx/vulkan/VkDevice.h` negotiate the optional mesh feature and manage frame-slot descriptor lifetime.
- `engine/gfx/vulkan/VkDraw.cpp` builds a mesh pipeline variant and consumes the selected VB/IB with pooled offsets. `engine/gfx/vulkan/VkResources.cpp` and `engine/gfx/vulkan/VkCompute.cpp` extend synchronization to mesh reads.
- `engine/gfx/vulkan/VkShaderCompiler.cpp` and `engine/gfx/vulkan/VkShaderCompiler.h` link the certified rigid shader to the same fragment permutation. Workgroups emit 16 triangles, including partial tails. No task shader, leaf-table vertex reuse, or extra CPU mesh conversion.
- `CMakeLists.txt`, `tests/render/strata_vk_mesh.cpp`, `docs/vulkan.md`, `docs/devlog/systems.json`, `docs/agents/feature-policy.json`, `docs/features/strata-vk-mesh.json` and `docs/agent-handoffs/strata-vk-mesh-initial.md` cover tests and delivery.

## Evidence

Mac arm64, focused harness at `$BUILD_VOLUME/AIVERSE-builds/strata-vk-mesh`. Harness compiles the nine Vulkan backend translation units with vendored Vulkan headers and glslang. This does not test a complete app build.

- `cmake --build $B/check --target aiverse_strata_vk_mesh_tests vk_baseline -j6` passed.
- `AIVERSE_VK_SPV_DIR=$B/spv $B/check/aiverse_strata_vk_mesh_tests` passed LDR/HDR MeshEXT + fragment, marker refusal, indexed fallback. All eight output modules passed `spirv-val --target-env vulkan1.1spv1.4`.
- `$B/check/vk_baseline` reported zero translation errors and skipped GPU work. `$B/check/aiverse_strata_vk_mesh_tests --gpu` skipped (77) because no Vulkan loader was found. The same test with `AIVERSE_REQUIRE_MESH=1` returned 1 as required.
- `git diff --check` and `python3.11 tools/agents/check_feature.py docs/features/strata-vk-mesh.json` passed. Strict `--ready` refused the working-tree header overlay. The automatic approval reviewer declined removing this uncommitted overlay. It remains in the isolated worktree.

Next run `AIVERSE_REQUIRE_MESH=1 ctest -R '^strata_vk_mesh_gpu$' --output-on-failure` on a real MeshEXT device with validation, then compare full scene parity, frame time, memory and the forced indexed path. The merged-tree Mac quick gate and final readiness review remain outstanding.
