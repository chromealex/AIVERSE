# fledge-engine — stage 31: the shaders that draw particles

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-11.md.

- Eight draw shaders in `engine/render/shaders`: `particle_quads`, `particle_multiply`, `particle_sources`, `particle_records`,
  `particle_display`, `particle_dots`, `particle_crystals`, `particle_volumes`. Fog and colour are in `particle_look.fdg`, the solid
  of a snow crystal in `crystal.fdg`. Particles in the reactive mask now use `sprite_reactive`, as water sprites do.
- The clouds had six variants by `#define`. Now there is one: the uniform block tells what is used, and a volume without a texture gets
  one of 1 x 1 x 2. All three texture slots are always bound.
- Metal takes the records of the GPU as attributes for each instance, as Vulkan did: `PipelineDesc::vertexPerInstance` works in
  `GfxMetal.mm` too.
- `tools/fledge/shaders.py`: a file with `// precision: medium` gets mediump in its fragment shader, for the weakest phones. The block of
  uniforms stays highp, because GLSL ES links it only if both stages agree.
- Deleted: `SpectraGpuShaders.h`, `SpectraVolumetricParticleShaders.h`, `SpectraFxCrystalParticleShaders.h`, `FxReactiveShaders.h`, the text
  in `SpectraFxGpuBillboardRenderer.h` and most of `ParticleShaders.h`. What is left there and in `FxDisplayShaders.h` is only for
  particles with a shader graph. `MacroCrystalShaders.h` stays until MACRO is in Fledge.
- Repaired: `tests/render/model_shader_source_storage.cpp` did not compile since stage 29. It is not in CMake, only in the workflow
  `web-model-shader-storage.yml`, so nothing showed it. `HdrShaders.h` checks all eight shaders.

Results (Linux container, Vulkan of Mesa in software):

- Old and new pictures of 256 x 256 in RGBA16F, 272 cases (blend modes, tints of sources, fog, HDR and not, crystals with and without own
  axes and smooth edges, clouds of three shapes with noise, texture, bricks, shadows and scene depth): 264 agree within 0.0005. The
  other 8 are the reactive mask: at most 47 of 262144 values differ, because `sprite_reactive` drops coverage below 0.002 and the
  old text below 0.001.
- Times are the same within the noise, except clouds without a texture: 428 ms before, 552 ms now for 24 pictures. Not measured on a
  real GPU.
- CTest pass: `spectrafx_vulkan_allocator`, `vulkan_backend`, `spectrafx_contract`, `spectrafx_architecture`, `spectrafx_retirement`,
  `spectrafx_preview_policy`, `spectrafx_entity_effects`, `vfx_gpu_backend`, `vfx_graph_ops`, `vfx_graph_runtime`, `shader_source_storage`, `fledge_shaders_gles`. By hand: `model_shader_source_storage` (native, web and
  web with comments) and `checkHdrShaders` on Vulkan.

NOT RUN: MSL on a Mac (`spectrafx_metal_*`, records as attributes), a real GPU, WebGPU, MSVC, the whole suite, Studio. The WGSL pack must
be recorded again.

Next: shader graphs of particles and materials, texture graphs, sculpting, lighting.
