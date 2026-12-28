# fledge-engine — stage 40: cloth, fluids, interface, cameras, light of the sky and marks on the ground

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-17.md.

One Fledge text for all backends now draws:

- cloth and LIQUA (`cloth_draw`, `liqua_draw`: mesh, depth, thickness, smoothing, picture);
- the splash and Spine (`flat_quads`), overlays of the game (`overlay_draw`), the interface (`ui_draw`), the canvas (`canvas_draw`);
- panorama, photo, layers of a camera and the picture of a phone behind AR (`camera_draw`).

`sky_light` (roughness bands of the environment) and `ripples` (rings on the water that a view sees) are compute kernels.

The shared part of the scene shaders is a set of modules now: `scene` (frame, fog), `sun_shadow`, `lamp_light` (lamps, baked light, probes),
`fog_of_war`, `height_shadow`, `probe_boxes`, `loose_tiles`, `sun_pages`. The marks on the ground (`ground_marks`) are the first that draw with
them. A parameter with `@slot(n)` keeps the slot of the scene, and a line `// shaders.py: switch FEATURE DEFINE` gives one GLSL text for the
prelude of a phone or of WebGL. `loose_tiles`, `height_shadow`, `probe_boxes` and `sun_pages` pass `fledge check` only; the terrain will use them.

`tools/fledge/shaders.py` can take several programs from one file (`// shaders.py: program name = vertex fragment: features`).
Six headers with shader text are gone: `GameGroundFxShaders.h`, `LiquaShaders.h`, `ClothShaders.h`, `SplashShaders.h`, `SpineShaders.h`, `GameOverlayShaders.h`.
The compiler is now the main of Fledge; all 180 files of the stages before give the same text with it.

Results (Linux container, Vulkan of Mesa in software), old and new with the same input:

- 348 pictures, LDR and HDR, with depth: no difference but for the depth pass of LIQUA (0.0008 at most).
- Marks on the ground: 224 pictures over 28 kinds of shadow, with lamps, baked light and probes; 0.001 at most.
- Light of the sky: 1 of 222215 half floats differs, by 6e-5. Rings: no difference.

Tests (same container, Release):

- PASSED: `hdr_texture` (also after the marks on the ground), `cloth_runtime`, `cloth_gpu`, `cloth_render`, `liqua_game_view`, `liqua_mesh`,
  `liqua_render_gles`, `liqua_render_vulkan`, `nemi_ui_viewport_tests`, `compute_twin_catalog`, `video_core`, `video_player`,
  `shader_source_storage`, `camera_layout`, `camera_lens_physics`, `camera_capture_graph`, `camera_png`, `camera_hdr_resolve`, `splash_choice`,
  `splash_boot_steps`, `spine_components`.
- FAILED: `nereid_sea_renderer`, "the bed is learnt a little at a time": 304 questions a frame, 256 allowed. It counts what `NereidSea.h` asks
  from the CPU, with limits in milliseconds; this branch did not change that code. Not run on `6.0.0` without the branch, so where it began is
  not proven.
- The GLSL of `ground_marks` compiles and links in OpenGL ES 3.0 of Mesa with each set of `NEMI_HDR`, `NEMI_HW_SHADOW`, `NEMI_NO_LIGHT_GRID`.

NOT RUN: MSL on a Mac, a real GPU, GLES on a device, WebGPU, MSVC, the whole suite, Studio.

NOT RUN too: pictures of the marks on the ground with a texture that compares (`NEMI_HW_SHADOW`), which only phones and WebGL use.

Next: terrain, planets, layers of paint, fields.
