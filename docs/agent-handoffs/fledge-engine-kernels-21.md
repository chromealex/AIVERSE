# fledge-engine — stage 43: the screen effects of PRISMA

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-20.md.

All 32 full-screen programs of PRISMA and its composite are Fledge now: `prisma_bloom`, `prisma_edges`, `prisma_exposure`, `prisma_focus`,
`prisma_motion`, `prisma_rays`, `prisma_composite`, with the common parts in `post`. `PrismaShaders.h`, `PrismaShadersExtra.h`,
`PrismaMacroFocusShaders.h`, `RtReflectionComposite.h` and `PostFxShaders.h` are gone. The variants of the reflections (surface G-buffer, hits of
hybrid mode) were cut out of the text at run time; they are features of one Fledge function now.

New in `tools/fledge/shaders.py`: `// shaders.py: open NAME = CONDITION`. A Fledge function `NAME() -> bool` that is the whole condition of an `if`
becomes `#if CONDITION` in the generated text, and a texture that only such branches read is declared only there. The composite has 25 switches
and stays one text.

The composite reads the exposure in slot 9 always (8 or 9 before), and the depth of the scene in slot 14. Depth was in slot 5, where the first
texture of a shader graph is, so water with depth and a graph with a texture could not be in one frame.

`PrismaMacroReceiverShaders.h` keeps the old temporal resolve: the receivers of MACRO are made of its text by anchors. That goes with MACRO.

Results (Linux container, Mesa in software), old engine and new engine:

- Vulkan, whole frames of the HDR scene, 960 x 640, before and after each effect: 37 cases (every effect alone but `lut`, `fade`, `rayTracedReflections`
  and `dlss`, all style presets, 19 effects at once) are the same to the bit. Haze, grain, the presets and the long chain ran with a
  stopped clock, because they move with time.
- OpenGL ES 3.0: 32 programs, 8 scenes each, at most 0.000035 apart; 70 mixes of the switches of the composite, at most 0.0000066 apart.

Repair on the way: `tests/render/HdrShaders.h` named the sprite shaders in a namespace that an earlier stage took away, so `nemi_hdr_vulkan`
(`NEMI_BUILD_HDR_TESTS`) did not compile.

Tests (same container, Release):

- PASSED: `prisma_graph`, `prisma_lens_water`, `prisma_volume`, `prisma_compositor`, `prisma_new_effects`, `prisma_style_presets_fresh`,
  `camera_hdr_resolve`, `hdr_texture`, `ssr_shader_compile` (it compiles the composite with every switch now), `rt_gbuffer_shader_compile`,
  `rt_gbuffer_vulkan`, `rt_reflections_params`, `rt_reflections_vulkan`, `rt_reflection_chain_vulkan`, `macro_material`,
  `macro_appearance_shaders`, `compute_twin_catalog`, `ecs_nereid_renderer_contract_test`, `nereid_sea_renderer`; `nemi_game_view` builds.
- The 13 checks `prisma_*_vulkan` pass with a `nemi_hdr_vulkan` that was linked by hand.

NOT RUN: MSL on a Mac, a real GPU, GLES on a device, WebGPU, MSVC, the whole suite, Studio, DLSS, the receivers of MACRO on a device.

Next: screen lighting of PRISMA, then models, lamps and MACRO.
