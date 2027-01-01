# fledge-engine — stage 44: screen lighting, lamps and the small programs of the renderer

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-21.md.

Fifteen programs are Fledge now: the screen lighting of PRISMA (`prisma_light`: bounce, temporal, scatter, two copies), the ground map of the
lamps with and without shadows from pages, glow, contact shadow and beam (`lamp_draw`), the filter of the reflection probes (`probe_filter`),
the copy of a traced scene (`scene_copy`), flat shadows and lines (`scene_flat`) and the editor's interface (`imgui_draw`). `local_pages` is the
reading of a lamp's shadow pages as a library. `PrismaScreenLightingShaders.h` and `ScreenLightingShaders.h` are gone, and the old texts of the
other programs are cut out of the headers they were in.

`VirtualShadowLocalSamplingShaders.h` stays, for `VirtualShadowSurfaceShaders.h` puts it into the model shader. It goes with that one.

Results (Linux container, Vulkan of Mesa in software), whole frames of the HDR scene, 960 x 640, old engine and new engine: 10 cases are the same
to the bit. They are screen lighting (still, turning, with a volume, both, its temporal part), a lamp scene (spot with beam and shadow, 14 lamps
with glow, contact shadows, lines, a triangle), the same in a volume, with shadows from pages, with a reflection probe, and a window of the interface.
OpenGL ES 3.0 of Mesa compiles and links all programs.

Tests (same container, Release):

- PASSED: `sun_vsm_renderer_casters_vulkan`, `sun_vsm_depth_atlas_vulkan`, `sun_vsm_receiver_feedback`, `reflection_probes_unit`,
  `light_shaders_glsl`, `ssr_shader_compile`, `rt_gbuffer_vulkan`, `rt_reflection_chain_vulkan`, `compute_twin_catalog`; `nemi_game_view` builds.
- `gles_capture_transfer.cpp` was built by hand and passes.

NOT RUN: MSL on a Mac, a real GPU, GLES on a device, WebGPU, MSVC, the whole suite, Studio, `nemi_reflection_probes_gpu` (it needs a window).

Next: motion and reactive passes, then the shaders of lit meshes and models.
