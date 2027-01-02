# Fledge port, shaders: rays of the graphics card

Branch `feature/aiv600_fledge_engine`, work of 2 January 2027 on top of `6.0.0`. Commits `3cd936caa1` (shaders) and the one after it (tests).

What a ray of the graphics card meets, how that is lit, reflections and glass, the debug view and the ray queries of LumaWeave are in Fledge:

| Shader | What it has | Instead of |
|---|---|---|
| `engine/render/shaders/ray_things.fdg` | records of materials and things, corners of a triangle, holes, the surface at a hit | `RtHitShading.h`, `RtGeometryShaders.h`, `RtTraversalShaders.h`, `ModelEnvironmentShaders.h` |
| `engine/render/shaders/ray_mirror.fdg` | reflections, glass, bounces, light of a hit | `RtReflectionShaders.h`, `RtReflectionShadersMetal.h` |
| `engine/render/shaders/ray_asks.fdg` | rays from a list: 3 kernels for LumaWeave, one for tests | texts in `LumaWeaveHybridMaterialQuery.h`, `LumaWeaveHybridNativeQuery.h`, `LumaWeaveHybridAoNativeOpaqueValidation.h` |
| `engine/compute/shaders/ray_view.fdg`, `engine/render/shaders/ray_view_draw.fdg` | the debug view and its picture on the screen | `RtDebugShaders.h`, `RtDebugShadersMetal.h` |

Light of lamps, boxes of probes, rooms, sky and thin materials are the functions that models use (`lamp_light`, `probe_boxes`, `room_probes`,
`sky_picture`, `model_inner`), so there is no second copy of them. Their old texts `LightShaders.h`, `GiDynamicShaders.h` and
`ReflectionProbeShaders.h` had no other user and are deleted, with the test `light_shaders_glsl` that compiled only that text.

`tools/fledge/shaders.py` can now make kernels with rays and with a table of textures (`docs/fledge-in-engine.md`). `compute::withTextures` puts the size of the table into a text.

Changes that a reader may not expect:

- The reflection kernel has one buffer for boxes of probes, rooms and lamps of LumaWeave on every backend. Metal had three. The Metal scene of the debug view is at buffer 11 like that of the others, not 10.
- `tests/fledge/ray_passes.cpp` has a new number for `mirrors`, because of the two buffers that are not made any more. `smooths` and `poses` are checked first now;
  their numbers in this order are those that the code before this stage gives.
- A fault of `6.0.0` is repaired: in `rt_denoise.fdg` and `luma_denoise.fdg` one `@format(rgba16float)` stood before several images and counted only for the
  first. In Vulkan the others were declared `rgba32f`, but their textures are `rgba16f`.
- `rt_gbuffer_shader_compile` does not compile the hit shading as a fragment shader any more: nothing draws with it. As a kernel, `rt_reflections_params` compiles it.

Left: `SubsurfaceShaders.h` stays as the text for the page of `demos/subsurface-leaf`. That demo did not build before this stage either (it uses `kGlslDirectNew`, which is gone).

## Results (Linux container, Mesa lavapipe in software)

- Old shaders (a28d51473e) and new ones, the same six tests: `rt_reflections_vulkan` 115 checks, `rt_denoise_vulkan` 92,
  `rt_shading_complete_vulkan` 57, `rt_reflection_chain_vulkan` 37, `rt_renderer_vulkan` 25, `rt_hit_lighting_vulkan` 23: no failures in both.
  The six pictures that `rt_reflections_vulkan` writes are the same in every pixel, and the numbers the tests print are the same, except times and
  one ratio of the noise test (3438.3, now 3438.8).
- Time of `rt_reflection_chain_vulkan`, one run each on the processor: 36.5 s before, 28.5 s now. It says nothing about a graphics card.
- After the merge with 6.0.0 (2ad8a5a458) 34 tests: all `rt_*`, `fledge_kernels_spirv` (910 kernels), `subsurface`, `subsurface_frame_vulkan`, `ssr_shader_compile`,
  `sun_shadow_slope_glsl`, `terrain_webgl_glsl`, `terrain_vulkan_glsl`, `virtual_texture_sampling_glsl`, `vivid_gpu_contract`, `vivid_human_hair_fringe`,
  `lumaweave_hybrid_ao_gpu_layout`, `fledge_ray_passes` and others: 33 passed at once. `fledge_kernels_spirv` compiled the kernel with rays for a
  Vulkan without them; repaired in the test, then it passed.
- `model_shader_source_storage` with GCC, Clang, as a web build and with comments: passed.
- `shaders.py --check`, `generate.py --check nemi_fdg`: up to date. `metal_check.py`: 343 texts, no errors. `check_contracts.py`, `check_feature.py`: no errors.
- `progress.py`: shaders 93.4 % before, 98.4 % now; all 31.4 % before, 31.7 % now.

## NOT RUN

Metal on a Mac (the texts pass the check of `metal_check.py` with its stand-in only), a real graphics card and its speed, DirectX, Android, Studio, WebGPU, the quick gate on a Mac.

## Next

- Run `rt_reflections_vulkan`, `rt_hit_lighting_vulkan` and a scene with reflections on a Mac with Metal and on a card with ray tracing, and compare times with `6.0.0`.
- MAIN integrates the branch.
