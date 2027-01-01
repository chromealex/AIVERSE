# fledge-engine — stage 47: shadows and page feedback of models

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-24.md.

- `engine/render/shaders/model_shadow.fdg`: models in shadow maps. Gone: `kModelShadowVS`, `kModelShadowFS`, `kModelShadowMSL`.
- `engine/render/shaders/model_feedback.fdg` with the library `page_feedback`: which virtual pages a deformed model needs. The text in
  `VirtualTextureDeformedFeedback.h` that patched the shadow shader is gone. No file includes this header yet.
- New libraries for the colour shader too: `model_shape` (instances, skins, baked clips, morphs) and `model_graph` (what a graph gives and takes).
- `ModelGraphText.h` puts the text of a user's graph in the marked place. A graph reads `sg_anim` and `sg_uv0`, not `I.anim` and `%UV%`.
  The three graphs of the engine (wind, wind rig, tread) do so.
- `tools/fledge/shaders.py`: `flat`, `stored` (Metal reads instances through a pointer), `fragment` (Metal has a fragment function only
  under a condition) and `inline` (a function that a host adds text to).

`VirtualTextureDeformedFeedback.h` had old layouts: 36 floats of material and 16 of morph. They are 40 and 136 now, as in the draw itself.
Its old text did not link on OpenGL ES (material blocks of two sizes) and projected with the matrix of the light. The new one uses the view.

Results (Linux container):

- OpenGL ES 3 of Mesa in software, old text and new text: 140 comparisons (1 and 28 instances, rigid, skinned, baked and morphed, 5 kinds of
  cover, with and without a graph). Without a graph: the same. With a graph that cuts holes: at most 3 pixels at the edge of a hole differ.
- Page feedback, the old text with those two faults repaired against the new one: 72 comparisons, the same.
- Vulkan of Mesa in software, whole frames of the engine before and after: lamps, volumes, lamps with shadow pages, probes: the same to the byte.

Tests (same container, Release): PASSED `ground_tread_glsl`, `view_ground_tread`, `wind_rig_glsl`, `wind_rig`, `model_batching_policy`,
`rt_gbuffer_shader_compile`, `rt_deform_visibility_vulkan_compile`, `rt_deform_visibility_vulkan`, `rt_reflection_chain_vulkan`, `shader_graph`,
`light_shaders_glsl`, `sun_shadow_slope_glsl`, and `model_shader_source_storage` built by hand.
`sun_vsm_renderer_casters_vulkan` FAILED by its limit of 180 seconds next to other work. Run by itself without the limit it PASSED twice, in 177
and 167 seconds; with the old shader it takes 175. Its time goes to the G-buffer of models, not to shadows.

NOT RUN: MSL on a Mac, a real GPU, OpenGL ES on a device, WebGPU, MSVC, `check_model_lod_shaders.py` (no `glslangValidator` here),
`model_feedback` in a frame of the engine, the whole suite, Studio.

Next: the colour shader of models.
