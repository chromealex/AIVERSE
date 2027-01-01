# fledge-engine — stage 52: which pages of shadows and textures a picture needs

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-29.md.

- `page_views.fdg` has the small programs of shadows in pages: which pages a picture needs (scenes of Renderer3D, scenes with shaders of their own,
  lamps), the relief of a map in a page, clearing, copying and merging of depths.
- Library `sun_own.fdg`: page shadows for a scene that has shaders of its own. `page_probe.fdg` is only for tests.
- Deleted: `SunShadow{Feedback,Sampling,Selection,Terrain}Shaders.h`, `VirtualShadowLocal{Feedback,Sampling}Shaders.h`,
  `engine/gfx/VirtualTextureFeedbackProgram.h` and the texts in `SunVirtualShadows.h`, `VirtualShadowDepthAtlas.h`, `engine/gfx/VirtualTextureFeedback.h`.
- A host no longer puts texts of the engine into its shader by hand: it writes `use sun_own` in its `.fdg`. docs/virtual-sun-shadows.md says how.

Results (Linux container, Mesa in software):

- `sun_vsm_clipmap`, `sun_vsm_receiver_feedback`, `sun_vsm_caster_roster`, `sun_vsm_sampling`, `sun_vsm_depth_atlas`, `sun_vsm_depth_atlas_vulkan`,
  `sun_virtual_shadows_vulkan`, `sun_virtual_shadows_gles`, `sun_vsm_renderer_casters_vulkan` (278 s), `sun_shadow_slope_glsl` and the eleven
  `virtual_texture_*` pass.

NOT RUN: MSL on a Mac (`metal_texture_gpu.mm` is changed), WebGPU, a real GPU, OpenGL ES on a device, MSVC, Studio.

Next: docs/agent-handoffs/fledge-engine-kernels-31.md.
