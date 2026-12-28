# fledge-engine — stage 49: MACRO on models, the old model shader is gone

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-26.md.

- `model_draw.fdg` has a second program, `macro`: surfaces that show grains (2), heights (3), both (4) or only their look (1), with sediment, edges of
  particles, slabs, surfaces for rays and tiles. Its libraries: `model_macro`, `macro_look`, `macro_hit`, `macro_height`, `macro_grains`, `macro_graph`,
  `macro_mix`, `macro_sediment`, `macro_slab`.
- New `engine/render/ModelProgram.h`: `ModelVariant` says what a program of a model has, `modelTexts` makes its three texts. `Renderer3DPipelines.cpp`
  and the tests use it. Nothing puts text into a model shader by searching for a line any more.
- Deleted: `ModelShaders.h`, `BakedShaders.h`, `MacroModelReceiverShaders.h`, `MacroParticleMixShaders.h`, `MacroSedimentSampling.h`,
  `MacroSlabTransmissionShaders.h`, `VirtualShadowSurfaceShaders.h`, and the injectors in nine other headers. Renamed, as only data is left:
  `MacroTileModelShaders.h` to `MacroTileModel.h`, `MacroSurfaceRayModelShaders.h` to `MacroSurfaceRaySources.h`.
- `GfxMetal.mm` knew MACRO by names in the old text. It now reads the line `#define NEMI_MACRO n` (`gfx::macroShaderMode`).
- `tools/fledge/shaders.py`: `number`, `inline NAME FEATURE`; a struct whose first member is switched off is correct in Metal.
- The old texts for the terrain (`MacroAppearanceShaders.h`, `MacroAnalyticShaders.h`, `MacroReliefShaders.h`, `MacroCompositeShaders.h`,
  `MacroCrystalShaders.h`) stay until the terrain of large worlds moves.

23 tests read the old text or its injectors. They now ask `modelTexts` for a variant. `tests/render/ModelVariants.h` leaves only the lines that the
preprocessor would leave, so a test looks at what the variant has. What they check is as before, with two exceptions: tests of the injectors themselves
(a second injection, a missing anchor) went with the injectors, and the count of `return` in Metal became "one way out".
`macro_analytic` and `macro_appearance_shaders` compile without the SPIR-V optimizer (125 s became 10 s); `macro_material` keeps it.

Results (Linux container):

- OpenGL ES 3 of Mesa in software, old text and new text: about 330 variants of MACRO. They match to 1e-5, but for two things. For frost and ice
  crystals this Mesa compiles the old text wrongly. Pixels beside discarded ones have other slopes, as in stage 48; without the discard they match.

- Metal texts: `fledge_metal_texts` reads all of them with clang and a stand-in for the Metal headers. It is no Metal compiler. It now also refuses
  slots that Metal does not have (16 samplers, 31 buffers, 31 textures). That found two faults, both corrected: the edge of two materials had a sampler in
  slot 47, and the ordinary program of models kept the unused blocks of MACRO in slots 46 to 50. `lean` in `shaders.py` drops such blocks, and
  `ShaderText.h` moves samplers with their textures.
- Tests: the 23 changed ones pass, except the four that need a Mac or `glslangValidator` (below). Of a wider run of 218 tests 217 pass and
  `vivid_gles_sculpt_id` is skipped. `sun_vsm_renderer_casters_vulkan` passes in 283 seconds, so its limit is 420 seconds now, not 180. It took 159
  seconds at stage 46.
- Time to build one variant, old against new: GLSL to SPIR-V with the optimizer 1.0 to 1.35 times as long, the software GPU of Mesa 1.4 times. The
  optimized code is a little smaller. Nobody has measured this on a real GPU. It is worth a look before 6.0.0: the text from Fledge has more small
  functions and copies.
- After the last changes of `shaders.py` all shaders were written again; `fledge_metal_texts`, `vulkan_lod_fade`, `model_batching_policy` and
  `macro_material` pass after that. `generate.py --check` and `catalog.py check` pass.

NOT RUN: MSL on a Mac, a real GPU, OpenGL ES on a device, WebGPU, MSVC, `check_model_lod_shaders.py` and `check_material_palette_shaders.py` (changed
here, no `glslangValidator`), `metal_lod_fade.mm` and `metal_variants.mm` (changed here, need a Mac), MACRO in whole frames on a device, the whole suite,
Studio.

Next: shadows from pages, the terrain of large worlds, then what is left of MACRO on the terrain and the screen.
