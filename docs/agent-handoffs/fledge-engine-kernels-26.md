# fledge-engine — stage 48: the colour of models

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-25.md.

- `engine/render/shaders/model_draw.fdg` draws models: everything `kModelVS`, `kModelFS` and `kModelMSL` do with the injectors for light that goes
  in, virtual textures, graphs, the G-buffer, page shadows of the sun and of lamps. `Renderer3DPipelines.cpp` uses it for all models without MACRO.
- `ModelDrawText.h` gives the textures of a variant their slots, puts a user's graph in and adds the mesh stage for Metal.
- MACRO surfaces, tiles, particles on them and rays that hit them still use the old texts, which stay until the next stage.
- `tools/fledge/shaders.py`: `goes on`, `table`, `medium`, `size ... if ... else ...`; `only` also works for a struct of a used file, for several
  outputs and for varyings in Metal; `else if` after an open switch.
- New test `fledge_metal_texts` (`tools/fledge/metal_check.py`): clang reads 1132 Metal texts with a stand-in for `<metal_stdlib>`.

The new test found faults of earlier stages that only a Mac would have shown, now repaired: `prisma_focus` and `prisma_rays` had locals with the names
of their textures (depth of field, reflections), `brick_paths` and `grid_paths` took `sign` of whole numbers.

Results (Linux container):

- OpenGL ES 3 of Mesa in software, old text and new text: about 85 variants with 20 scenes each. Without holes at most a few pixels of 65536 differ, by
  up to 0.01. Next to pixels that `discard` leaves out this Mesa gives other slopes to the new text: values after a branch
  are not written for left out pixels. GLSL ES leaves these slopes undefined.
- Whole frames before and after: the HDR scene with lamps, volumes, page shadows and probes on Vulkan; 16 frames of light that goes in, 38 of weather,
  plane mirror and reflection probes on OpenGL ES: the same to the byte, but for one weather frame where a value differs by 1 of 255.

Tests (same container, Release): PASSED 45 of the tests that use the model renderer, `fledge_metal_texts`, `fledge_kernels_spirv`, `shader_graph`.
`model_inspector_mcp` did not start: `nemimcp` was not built. `sun_vsm_renderer_casters_vulkan` FAILED by its limit of 180 seconds; by itself without the
limit it PASSED. With the old shader it is as slow here.
Also PASSED: 53 tests of VIVID, light, `macro_analytic` and `subsurface`; 13 of navigation, PRISMA and the repository rules.

NOT RUN: MSL on a Mac, a real GPU, OpenGL ES on a device, WebGPU, MSVC, `check_model_lod_shaders.py` (no `glslangValidator` here), light that goes in on
Vulkan as whole frames (too slow in software), MACRO in whole frames, the whole suite, Studio.

Next: MACRO surfaces, then the old texts and their injectors go.
