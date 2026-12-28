# fledge-engine — stage 46: lit surfaces and NEREID water

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-23.md.

`engine/render/shaders/lit.fdg` is the shader of lit surfaces and of water. New libraries: `screen_rays` (reflections of the screen),
`nereid_lod` (what far water leaves out), `page_lamps` (lamps with shadow pages). Gone: `kLitVS`, `kLitFS`, `kLitMSL`, `NereidWaveShaders.h`,
`NereidFoamLodShaders.h`, `NereidRippleLodShaders.h`, `NereidWakeBudgetShaders.h`, `MacroTileMeshShaders.h` and the parts of
`SunShadowSamplingShaders.h` and `VirtualShadowSurfaceShaders.h` that rewrote the text of this shader at run time. One text has all variants now:

- `NEMI_SUN_PAGES`, `NEMI_SUN_PAGES_SPLIT`, `NEMI_PAGE_LAMPS`: shadow pages of the sun and of lamps.
- `NEMI_TILE`, `NEMI_TILE_NATIVE`: tiles of MACRO. The owner in uniform 7 has the kind of tile in `z`.
- `NEMI_NEREID_SHOW_*`: what `NEMI_NEREID_DIAGNOSTIC` selected. The environment variable has the same name and values.
- The defines of NEREID and of phones have the same names as before.

`NEMI_MOBILE_SINGLE_COMPARE` is a define in the libraries too, so the ground has no program `single` any more: `GameTerrainProgram.h` puts the
define before the plain one. The far map of the sun is read on Vulkan and Metal only, as before.

`tools/fledge/shaders.py`: open conditions for outputs and uniform members (`only`), arrays with a size from a define (`size`), moved texture slots
(`place`), functions in the same order in all variants.

Results (Linux container):

- OpenGL ES 3 of Mesa in software, old text and new text: 31 variants, with and without comparing samplers and HDR, 14 scenes each. The largest
  difference is 5e-4, except in three scenes with very coarse pixels: at most 15 single values differ, by up to 0.05, in cells of noise.
- Vulkan of Mesa in software, whole frames of the engine before and after: lamps, volumes, lamps with shadow pages, probes, plain and
  with screen lighting: the same to the byte.
- `nereid_gles_parity` with refraction reuse, wake budget, foam, ripples, mobile lite and combined LOD: PASSED. The probes of foam, wake
  budget and ripples: PASSED.

Tests (same container, Release): PASSED `macro_appearance_shaders`, `rt_gbuffer_shader_compile`, `rt_gbuffer_vulkan`,
`rt_reflection_chain_vulkan`, `ssr_shader_compile`, `shader_source_storage`, `ecs_nereid_renderer_contract_test`, `game_water_nereid_test`,
`nereid_mobile_lite`, `nereid_sea_renderer`, `nereid_water_governor`, `compute_twin_catalog`, `sun_vsm_receiver_feedback`, `sun_vsm_sampling`,
`sun_vsm_depth_atlas_vulkan`, `light_shaders_glsl`, `sun_shadow_slope_glsl`, `terrain_webgl_glsl_reserved`, `terrain_vulkan_glsl`,
`lighting_lighting_terrain_gi_shader_contract`, `ui_sprites`, `camera_terrain_prepared_api`, `camera_sprite_vfx_prepared_api`, `engine_layers`.
`sun_vsm_renderer_casters_vulkan` FAILED next to other tests and PASSED alone, in 159 of its 180 seconds.

NOT RUN: MSL on a Mac, a real GPU, OpenGL ES on a device, WebGPU, MSVC, tiles of MACRO as whole frames, the whole suite, Studio.

Next: the shader of models.
