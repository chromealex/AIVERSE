# Integrated STRATA rendering checks, December 4

The implementation through a893d19610910ce124c0b836f46a6a82948bfc30 was exercised on Apple M3 Ultra and Samsung Galaxy A05s. See the SHA and command in each evidence JSON. The test runner and output stay on external drive. All later changes before these checks are handoff and evidence files.

* Editor and runtime. apps/editor/core/GeometryOps.cpp, engine/render/StrataCooked.cpp, StrataModelAdapter.cpp, GeometryScene.cpp and StrataPortableRender.cpp. Version 3 cooks leaf and parent remaps on save. The game reads the same asset, retaining original geometry on a missing or stale file. V1 and V2 remain readable. Studio web panel tested in an isolated browser host using a real MCP server and a quad. It saved STRATA and reloaded the choice. Full native Studio shell was outside this test.
* Metal. engine/gfx/metal/GfxMetal.mm, engine/render/ModelShaders.h, Renderer3DModels.cpp. With validation, 8 focused CTests passed. Three 44-frame fixtures exercised cooked dispatch (35/35), raw dispatch (0/35 cooked) and indexed rendering (0 dispatches). Fine and coarse captures compared byte for byte. The MCP registry passed and the editor saved a 422-byte v3 fixture.
* Vulkan. engine/gfx/vulkan/VkDraw.cpp, VkShaderCompiler.cpp, VkResources.cpp and VkCompute.cpp. 12 SPIR-V modules compiled and validated. Adreno 610 ran both compact settings, the middle fade of a four-level chain under depth replay and four indexed comparisons. No VK_EXT_mesh_shader on that device. The strict hardware test remains open.
* GPU command generation. engine/render/GpuSceneDrawCommands.h, GpuSceneDrawCommandsVulkan.h, GpuTwoPassOcclusion.h, GpuOcclusionVulkan.h and Renderer3D.cpp. Compatible static opaque chains have at most two active levels. Shared material, bounds and indirect command requirements still apply. STRATA retains cluster selection and hysteresis. Depth replay requires stored, sampleable, single-sample offscreen attachments.

## Metal scene timing

tools/strata/metal-hiz-scene.py links tests/render/metal_hiz_scene.mm to the arm64 parity build. 1,728 tiles, seven walls, 3,538,958 source triangles, 960 by 540 pixels. Three A/B/A runs per mode. Median across the three runs for each leg in milliseconds. A is the control, B enables the indicated route. Timed legs have 96 frames. All sixteen captured poses in each comparison matched. The separate concurrent-build series is in docs/evidence/strata-four-level-aba.json.

| mode | CPU encode A/B/A | isolated GPU A/B/A | wall A/B/A |
|---|---|---|---|
| mesh | 0.861 / 1.367 / 0.807 | 1.553 / 3.269 / 2.086 | 1.281 / 2.748 / 1.473 |
| hiz | 1.054 / 1.556 / 1.031 | 1.535 / 1.399 / 1.560 | 1.238 / 1.653 / 1.143 |
| lod | 1.432 / 2.105 / 1.451 | 1.582 / 1.734 / 1.304 | 1.545 / 2.192 / 1.593 |
| lod-hiz | 1.484 / 3.095 / 1.466 | 1.921 / 1.571 / 1.806 | 1.797 / 3.186 / 1.795 |

All 1,728 mesh draws used tables. Command and depth resources in the combined LOD and Hi-Z run use 10,188,292 bytes. Do not infer a speedup from GPU dispatch or image equality. The current second pass replays indirect slots, including zero-instance commands. Next profile CPU submission and mesh workgroup cost, then repeat with a MeshEXT device before main.

## Final gate and storage

Merged branch f6ac55da3ae778fdd8627ff582f359372f5a6b03 on macOS. Ran ./run-tests.sh --quick --build-dir $BUILD_VOLUME/AIVERSE-builds/strata-metal-mesh/all-tests --jobs 14 --ctest-jobs 5. Configure, build and CTest passed. 623 passed, 0 failed and 6 skipped in 1114.24 seconds. All 18 STRATA entries passed. Skipped museum_range_assets, material_technique_frame, model_triplanar_frame, prisma_compositor_metal, quake3_bsp_frame and lens_metal_frame. Logs in $BUILD_VOLUME/AIVERSE-builds/strata-metal-mesh/all-tests/test-reports/20261204-105543-88473. The earlier run started before chain integration and is superseded.

Architecture layers, genre registry and 310-skill catalog passed. The four manifests pass audit_compliance.py --allow-partial. check_feature.py --ready rejects Metal mesh, GPU LOD and Hi-Z on measured performance, and Vulkan mesh on hardware testing, platforms and performance. The branch remains separate from main. All five worktrees and an incremental Git bundle are on external drive. The common object store stays with the original project.
