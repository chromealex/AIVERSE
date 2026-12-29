# fledge-engine — stage 50: the ground of large worlds, 24 old shader files gone

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-27.md.

- `land.fdg` has four programs: `whole` (materials, receivers of LumaWeave, tiles, MACRO), `plain`, `depth` and `pages` (which pages of a virtual
  texture a view needs). Libraries: `land_cells` (near and far maps), `land_layers` (a material from arrays or from pages), `land_relief` (rays through
  grains and heights), `ground_light`.
- New `engine/render/LandProgram.h`: `LandVariant` says what a program has, `landTexts` makes its three texts. `GeometryClipmapGpuRenderer.h` uses it for
  all its pipelines. `tests/render/LandVariants.h` lists the 192 variants that the renderer can ask for.
- Deleted: 15 headers `GeometryClipmap*Shaders.h`, `TerrainControlSamplingShaders.h`, `TerrainControlAppearanceChartShaders.h`, `TerrainPbrShaders.h`,
  `MacroBoundedReliefSearchShaders.h` and the MACRO texts for the terrain (`MacroAppearanceShaders.h`, `MacroAnalyticShaders.h`,
  `MacroReliefShaders.h`, `MacroCompositeShaders.h`, `MacroCrystalShaders.h`). `StochasticTileSampling.h` has only its C++ now.
- The material microscope (`demos/macro-sand-grass/web`) draws `macro_chart.fdg`. It used the deleted texts.
- `ground_probe.fdg` is only for tests: `stochastic_tile_frame` and the streamed heights in `terraweave_mixed_luma_scene_vulkan`.

One picture is different on purpose. Under MACRO with grains or heights the direction of the ground came from `cross(px, py)`, the steps to the next
pixels. Below 3 millimetres a step that product was under the limit for "no direction", and the ground near the feet of the player got the direction
(0, 0, 1), so wrong light. `up_from_ground` makes the steps long before it multiplies them. The comparison below has the same change in the old text.

What the tests check is as before, with one exception: searches for lines of the old text went with that text. `testLandTexts` and
`testLandReliefTexts` look at slots, blocks, keys and which variants move their depth. The pictures below say more than the lines did.
`web-terrain-shader-storage.yml` compares native and web texts; its comparison with a commit from stage 23 is gone, for those texts are gone. The same
in `web-model-shader-storage.yml` for the comments in the MACRO texts.

Results (Linux container):

- OpenGL ES 3 of Mesa in software, old text and new text, 128 by 128 pixels: 1056 pictures with grains, heights, both and what the mesh leaves out,
  with and without seams, pages and the far map, for each kind of tile and receiver, and 420 and more without MACRO relief. As many rays hit in both.
  All match to 2e-4, but for three pictures of steep heights, where 3 to 5 pixels differ by up to 0.015: there a step of the search ends on the
  other side of a rounding. Changes made on purpose to the search show up in the pictures, so the pictures do reach it.
- The material microscope in Chromium with SwiftShader, page with old text against page with new text: 12 pictures (sand, snow, stone; two widths; with
  and without grains), no channel differs by more than 1 of 255.
- Metal texts: the 192 of the ground and those of the kernels and models before them, read by clang with the stand-in: no errors. It is no Metal compiler.
- Tests that pass: `geometry_clipmap*` (5), `terrain_control_map`, `stochastic_tile`, `stochastic_tile_glsl`, `terrain_webgl_glsl_reserved`,
  `terrain_vulkan_glsl`, eleven `macro_*`, `picture_stones`, `model_batching_policy`, `shader_source_storage`, `vulkan_lod_fade`, `fledge_shaders_gles`,
  `terraweave_mixed_luma_scene_vulkan` (whole frames, 192 s), `rt_terrain_vulkan`.

NOT RUN: MSL on a Mac, `stochastic_tile_frame` and `stochastic_tile_metal_compile` (changed here, need a Mac), a real GPU, OpenGL ES on a device,
WebGPU, MSVC, the microscope built with Emscripten (its texts and numbers came from a native build), MACRO on the ground in whole frames, the whole
suite, Studio, the two changed workflows on GitHub (their commands were run here).

Next: shadows from pages, then MACRO on the screen.
