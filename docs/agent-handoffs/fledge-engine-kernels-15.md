# fledge-engine — stage 37: the light of LumaWeave

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-14.md.

New, one text for all backends:

- `luma_rays.fdg`: the walk of a ray through the tree, with holes of textures, relief, grains and terrain of many materials.
  Its kernels `distances*` only give distances; tests use them.
- `luma_light.fdg`: what a light gives to a point and what a surface sends on. Reflections with ray tracing call the same functions.
- `luma_direct.fdg`: 13 kernels of one function. `shaders.py: NAME = ENTRY: features` lists them.
- `shadow_page.fdg`: a place in the shadow maps of lamps. `luma_denoise.fdg`: 2 kernels. `luma_screen.fdg`: what they share.
- `engine/render/shaders/luma_compose.fdg`: adds the light to the scene. It reads texels, so the filter of a texture does not matter.

What changed around them:

- Metal has the layout of Vulkan now: candidates after the cells in one buffer, words of the shadow maps after them, the status of the
  triangles from the GPU in the node after the tree. Before, Metal had 7 buffers and its own texts.
- Uniforms have a new `sizes`: how many nodes and triangles the buffers have, first word of the shadow maps, word of the counters.
  Fledge does not know the length of a buffer in a shader.
- `tools/fledge/shaders.py`: kernels with features, files with functions only in the compute directory, slots of textures by place
  in the parameters.
- Deleted, 13 files: `LumaWeaveVulkanShaders.h`, `LumaWeaveShadowKernel.h`, `LumaWeaveFullscreenMetalShader.h`,
  `LumaWeavePbrMetalShader.h`, `LumaWeaveDenoiseMetalShader.h`, `LumaWeaveMetalCommon.h`, `LumaWeaveMetalScreenCommon.h`,
  `LumaWeaveHdrCompositeShader.h`, `GiGpuBvhVulkan{Relief,Terrain}Shader.h`, `GiGpuBvhMetal{,Relief,Terrain}Shader.h`.
- `lumaweave_direct_reference` and `gi_gpu_bvh_sparse_upload` looked for words in the old texts. Those checks went with the texts; that a
  box turned inside out is skipped is checked with a real ray in `rt_deform_visibility_vulkan` now.

Results (Linux container, Vulkan of Mesa in software), old and new with the same input:

- Rays: 36 cases, worst difference 5.4e-7.
- Direct light, 13 kernels: 136 cases. Worst 8.6e-4, on one number of a terrain case. With a wrong status old and new write nothing.
- Less noise: 30 cases, the same. Adding to the scene: 96 cases, worst 9.4e-4 in half floats.
CTest (Linux Release, lavapipe): 28 of 28 passed: lighting_vulkan_compute_shader, rt_deform_visibility_{caster,vulkan_compile,vulkan},
strata_{vulkan_compile,vulkan_kernel,gpu_culling}, vivid_vulkan_vertex_override{_compile,}, rt_reflections_{params,vulkan},
rt_hit_lighting_vulkan, rt_shading_complete_vulkan, sun_vsm_depth_atlas_vulkan, lumaweave_gles_{pbr,compute}, compute_twin_catalog,
compute_gpu_vulkan, shader_source_storage, lighting_lumaweave_{gpu_packet,direct_reference,exact}, lighting_lighting_{luma_mobile_fallback,
gpu_bridge,gi_cascades,gi_scrolling}, lighting_gi_gpu_{bvh_sparse_upload,bvh_validation,chunk_bvh_cache}. rt_deform_visibility_vulkan failed
once: its check waited for -1, a value that only the shader of the test itself wrote; the kernel of the engine gives the limit of the ray.

Bounced light of small scenes: `engine/compute/shaders/bounced_light.fdg` took the place of `GiGpuSmallSceneShaders.h` and
`GiGpuVulkanShaders.h`; 18 cases against the old text, 16 the same (worst 7.6e-6) and 2 with nothing to write.

Begun: `ao_scene.fdg`, `ao_tree.fdg` and `ao_trace.fdg`, the tree and rays of the ambient shade. 384 cases, no difference in any word.
The engine still runs the old text of these; the next stage connects them.

NOT RUN: MSL on a Mac (all LumaWeave kernels there, now with a new layout of buffers), a real GPU, WebGPU, MSVC, the whole suite, Studio.

Next: the rest of the lighting together with the 220 headers that nothing includes, then the other passes.
