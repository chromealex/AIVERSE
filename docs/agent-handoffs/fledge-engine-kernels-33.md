# fledge-engine — stage 55: rays, without the rays

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-32.md.

- `engine/compute/shaders/rt_denoise.fdg` has the three steps that take the noise out of reflections, `rt_deform.fdg` bends a model for the structure
  that rays search. The shaders that send rays (`Rt*Shaders*.h`) are still text in C++.
- Deleted: `RtDenoiseShaders.h` and the texts in `RtDeform.cpp`.
- `RtDeform` has one pipeline for Vulkan and Metal. On Vulkan it reads the vertices as a storage buffer, not by address.
  `Device::bindComputeGeometryRead` has a parameter `current` for it: a vertex buffer that changes, such as a pool that grew, is read as a draw at
  this point of the frame would read it. `rt_dynamic_geometry_vulkan` found that such a buffer was refused. The checked poses of the ambient shade
  still take immutable buffers only.

Results (Linux container, Mesa in software), old text against new text in one program:

- Denoiser: 24 rounds, 1.57 million numbers, all bits equal. A change made on purpose shows up.
- Bending: 64 rounds, 576000 words, all bits equal, the same 16 refused.

Passed: `rt_denoise_vulkan` 224 s, `rt_reflections_vulkan` 192 s, `rt_reflection_chain_vulkan`, `rt_hit_lighting_vulkan`,
`rt_shading_complete_vulkan`, `rt_terrain_vulkan`, `rt_deform_visibility_vulkan` and `_caster`, `rt_gbuffer_vulkan`, `rt_gbuffer_shader_compile`,
`rt_shader_compile`, `rt_vulkan_accel`, `rt_scene_contract`, `rt_material_tables`, `rt_reflections_params`, `vivid_gpu_contract`,
`light_shaders_glsl`; `nemi_tests` with stages 51 to 56: 280964 checks. `lumaweave_hybrid_ao_gpu_layout` failed one check of 12439: its made up
device did not say that kernels can read vertex buffers, which bending needs on Vulkan now. The device says so and it passes.

NOT RUN: MSL on a Mac, a real GPU, Studio.

Next: docs/agent-handoffs/fledge-engine-kernels-34.md.
