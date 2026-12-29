# fledge-engine — stage 56: wind, grass under feet, pages for rays

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-33.md.

- A shader graph of the engine can call functions from Fledge: `graph::Program::glslFunctions` and `mslFunctions` have their text,
  `ModelGraphText.h` puts it in front of the shader once, and `SG_PICTURE<n>` is texture n of the graph. `wind_rig.fdg`, `crown_wind.fdg` and
  `ground_tread.fdg` are such functions. `tools/fledge/shaders.py`: a file with `functions` can use textures and structs now.
- `depth_copy.fdg`: the depth of a scene for particles (Metal). `hybrid_pages.fdg`: colours of a virtual texture for rays of LumaWeave.
  `checker_floor.fdg`: the floor of the water demo and of its tests.
- Deleted: `engine/gfx/VirtualTextureSampling.h` (`virtual_pages.fdg` has it), `LumaWeaveHybridTextureFootprint.h`, `MacroSedimentReliefShaders.h`
  (`macro_look.fdg` has it).
- Four tests read colours of pages through the text that is deleted; they draw the program `colours` of `page_probe.fdg` now.
- `check_virtual_texture_sampling_shaders.py` compiles the texts of `page_requests.fdg` and `page_probe.fdg`. The two scripts
  `check_virtual_texture_feedback_*.py` read a text that stage 52 deleted, so they would have failed on GitHub; they are gone, the first script
  checks what they did.

Results (Linux container, Mesa in software), old text against new text in one program, 5 rounds of 4096 points with made up plants and maps:

- Grass under feet and the three pictures of the parts of a plant: all bits equal.
- The parts of a plant and the three kinds of crowns: 77 to 95 of 100 numbers have equal bits, the largest difference is 4e-6 of 39 (1e-7 of 1):
  the sums stand in another order.
- Passed: `wind_rig`, `wind_rig_glsl`, `ground_tread_glsl`, `view_ground_tread`, `shader_graph`, `fledge_metal_texts`, `fledge_kernels_spirv`,
  `shader_source_storage`, `virtual_texture_*` (6), `nemi_tests`.

Shader text that is not in Fledge yet: the shaders with rays and what they use (`Rt*Shaders*.h`, `RtHitShading.h`, `LightShaders.h`,
`GiDynamicShaders.h`, `ReflectionProbeShaders.h`, `SubsurfaceShaders.h`, `ModelEnvironmentShaders.h`, `LumaWeaveHybrid{NativeQuery,MaterialQuery}.h`,
`LumaWeaveHybridAoNativeOpaqueValidation.h`), the page of `demos/subsurface-leaf` that uses them, HLSL for thumbnails on Windows
(`HeadlessModelFrame.cpp`), the Mac program `tools/macro/showcase/render.mm`, the mesh stage of models (`ModelDrawText.h`) and what the backends write.

NOT RUN: MSL on a Mac (four tests for a Mac are changed), the two tests in a browser that are changed, a real GPU, Studio.
