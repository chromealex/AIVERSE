# fledge-engine — stages 34 to 36: VIVID, hidden objects, draw commands, STRATA, triangles for rays

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-13.md.

VIVID and sculpting:

- `engine/compute/shaders/vivid.fdg`: shapes and skin of vertices, packed vertices, corners for sculpting with and without a mask.
  `engine/render/shaders/sculpt_id.fdg` and `sculpt_mask.fdg` draw the triangle under the brush.
- Deleted: `VividComputeShaders.h`, `GpuMorphMeshShaders.h`.

The scene on the GPU:

- `depth_levels.fdg`, `hidden_box.fdg`, `scene_occlusion.fdg`: levels of the farthest depth, the box on them, commands that go early or
  late. `depth_pyramid.fdg` takes the same box. On Metal one kernel also packs 32 commands into one, as before.
- `clip_box.fdg`, `scene_draws.fdg`: box outside the picture, size of an error in pixels, draw commands with their level of detail,
  visible records, runs of the same model.
- `strata_select.fdg`: selection of clusters, clear, check. One kernel for all kinds of selection (plain, with memory, with a mask,
  checked mask, casters); flags say what it does. Before there were 4 for Vulkan, 3 for Metal and 5 small ones.
- A device now needs 9 storage slots in a kernel for STRATA (`supportsStorageUniformCompute(9)`) and no push constants.
- Deleted: `GpuOcclusionVulkan.h`, `GpuSceneDrawCommandsVulkan.h`, `StrataVulkanCullingShaders.h`, `HomogeneousClipShader.h`, the
  shader texts in `HzbOcclusion.h`, `GpuLodRuns.h`, `GpuSceneCulling.h`, `GpuSceneDrawCommands.h`, `GpuTwoPassOcclusion.h`,
  `StrataGpuCulling.cpp`.

Triangles for the rays of LumaWeave:

- `ray_casters.fdg`: triangles from moved vertices, offsets and triangles of STRATA clusters, new boxes of the tree. Uniforms in place of
  push constants. Deleted: `GiGpuCasterVulkanShaders.h` and the MSL in `GiGpuCasterRefitMetal.h` and `GiGpuClusterCasterBatch.h`.

`tools/fledge/shaders.py` gave textures their slots in the order in which Fledge lists them, and that is the order of first use through
all helpers. Now it is the order of the parameters. Only `scene_occlusion` was wrong.

Results (Linux container, Vulkan of Mesa in software), old and new with the same input:

- VIVID: 8 compute cases, worst difference 6e-8; corners for sculpting against the CPU, 1.4e-6; 6 pictures of triangle numbers, all the same.
- Draw commands: 6 scenes with up to 4000 records, all words the same. Hidden commands: 4 sizes, both passes, the same. Depth levels:
  the same (the pair of nearest and farthest with RGBA32F images, since Vulkan here cannot write RG32F).
- The packed commands, the runs and the visible records had only MSL. Against the same work on the CPU: no word differs.
- STRATA: 360 cases (trees with missing nodes, wrong data, no room, memory, masks, limit of indices), all words the same.
- Triangles for rays: 60 cases, all words the same. Exception, in old and new alike: when a cluster has a wrong vertex, the other
  triangles of that dispatch are written or not, as the threads go; the status says "wrong" and the result is not used.
- CTest pass: `vivid_gpu_contract`, `vivid_cpu_actor`, `vivid_actor_retirement`, `vivid_human_creator`, `vivid_vulkan_sculpt_id`,
  `vivid_gles_sculpt_id`, `vivid_vulkan_vertex_override`, `fledge_shaders_gles`, `fledge_kernels_spirv`, `spatium_hzb`, `spatium_clip`,
  `vulkan_lod_fade`, `vulkan_two_pass_hiz`, `strata_gpu_culling`, `strata_vulkan_compile`, `strata_vulkan_kernel`,
  `strata_render_routing`, `rt_deform_visibility_caster`, `rt_deform_visibility_vulkan`,
  `lighting_gi_gpu_bvh_sparse_upload`, `terraweave_mixed_luma_scene_vulkan`. The program of `sun_vsm_renderer_casters_vulkan` ends well
  after 219 s; CTest stops it here after 180 s, since Vulkan is in software.

NOT RUN: MSL on a Mac (also `strata_metal_*`, `metal_lod_fade`, `vivid_metal_*`), a real GPU, WebGPU with the draw commands (its pack of WGSL
has to be recorded again), MSVC, the whole suite, Studio.

Next: the walk of rays and the light of LumaWeave, the 220 headers that nothing includes, then the other passes.
