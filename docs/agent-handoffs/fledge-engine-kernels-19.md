# fledge-engine — stage 41: terrain, planets, paint, fog, weather, sprites and the physical sky

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-18.md.

One Fledge text for all backends now draws:

- the terrain (`terrain`, 29 programs: layers, wind, wetness, GI, pages of the sun). The old code changed the shader text at run time
  for a receiver of GI; now that is a program of its own;
- planets (`planet`, `planet_sky`, `nereid_waves`), paint and cells on the ground (`game_paint`), fields of values (`value_field`),
  the sheet of the fog of war (`fog_sheet`);
- local fog and weather (`local_fog`, `weather_volumes`), sprites with shadows and puddles (`sprite_draw`, `water_mirror`);
- the physical sky (`physical_sky`, `air`, `night_sky`, `night_view`).

Six headers with shader text are gone: `GameTerrainShaders.h`, `GamePlanetShaders.h`, `WeatherVolumeShaders.h`, `LocalFogShaders.h`,
`SpriteShaders.h`, `PhysicalSkyShaders.h`.

Repairs on the way:

- The coast of a planet's sea and the borders of painted grass took derivatives after a `discard` or inside a branch, where they are not
  defined. They are taken for every pixel now, so these edges differ from the old picture on purpose.
- The page `demos/physical-sky-night/web` called the sky functions with an old signature and could not compile. It draws with the generated
  shader now.
- `sun_vsm_renderer_casters_vulkan` failed since stage 37: that stage put the cells and candidates before the shadow data in one buffer, and
  the test still read from byte 0. It reads from the binding's `wordBase` now; the engine code was right.

Results (Linux container, Vulkan of Mesa in software), old and new with the same input:

- Terrain: 360 pictures, no difference above the limit, 0.003 at most. Depth was compared for the plain programs only.
- Planets: land is the same. The sea differs at the coast (see the repair); in a run without discarded pixels nothing differs.
- Paint, fields, fog sheet: 108 pictures. 26 of the cells differ at borders of grass (see the repair); against the old text with that one
  derivative taken for every pixel the most is 0.0005. The others are the same.
- Weather: 16 pictures, 4 with a hurricane differ in 2 or 3 pixels of 65536, where rounding decides one step. Rain and snow: the same.
- Local fog: 16 pictures, 0.0007 at most. Sprites: 96 pictures, 0.001 at most. Physical sky: 36 pictures, 0.0008 at most.
- The shadow caster of sprites was not compared as a picture.
- The GLSL of all these files compiles and links in OpenGL ES 3.0 of Mesa with each set of `NEMI_HDR`, `NEMI_HW_SHADOW`,
  `NEMI_NO_LIGHT_GRID`.

Tests (same container, Release):

- PASSED: `sun_vsm_renderer_casters_vulkan`, `sun_vsm_sampling`, `lighting_lighting_terrain_gi_shader_contract`, `hdr_texture`,
  `stochastic_tile`, `stochastic_tile_glsl`, `terrain_vulkan_glsl`, `terrain_webgl_glsl_reserved`, `sun_shadow_slope_glsl`,
  `view_visibility_alias`, `weather_volumes`, `local_fog`, `weather_frame_vulkan`, `weather_frame_gles3`, `physis_weather_presentation`,
  `physical_sky`, `ui_sprites`, `compute_twin_catalog`. `nemi_game_view` builds.
- `tools/fledge/shaders.py` was run over all files: the headers of the stages before stay as they are, but for `ground_marks.h`.

NOT RUN: MSL on a Mac, a real GPU, GLES on a device, WebGPU, MSVC, the whole suite, Studio, the emscripten build of the night page (opened in
Chromium with a stub of the engine only), pictures with a texture that compares (`NEMI_HW_SHADOW`).

Next: the NEREID sea, then models, lamps, MACRO and the rest of `Shaders.h`.
