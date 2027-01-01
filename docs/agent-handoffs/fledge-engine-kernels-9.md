# fledge-engine — stage 28: particle steps and splats in Fledge

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-8.md.

- 6 compute kernels and 2 shaders to draw. `.fdg`: `engine/compute/shaders/particles` (move, pack, sort by depth), `splat_view`
  (projection, order), `engine/render/shaders/splat_draw`. Deleted: `engine/fx/SpectraFxComputeShaders.h`.
- `tools/fledge/shaders.py` takes images, textures, samplers and other sizes of a group. `engine/compute/Pipeline.h` makes the pipeline
  of such a kernel; `Kernel::textureSlot` tells where a texture is on Metal and on Vulkan.
- A kernel with textures runs on Vulkan and Metal only. A page without WebGPU does not carry the text of kernels.
- The compiler is the branch `claude/shader-gaps` of the language, commit 7be49c88. All shaders from before come out the same.

Results (Linux container, Mesa in software: OpenGL ES, and for the first time Vulkan):

- The order of the splats is the same word for word. The projection differs in the last digits, at most 3.7e-5 of the value; its
  contract is 1e-4.
- CTest pass: `compute_gpu_vulkan` and `compute_gpu_gles` (with a new case: sort and pack against the CPU, on Vulkan),
  `splat_gpu_vulkan`, `splat_gpu_gles`, `vulkan_backend`, `fledge_kernels_spirv`, `spectrafx_contract`, `spectrafx_vulkan_allocator`,
  `shader_source_storage`.
- The kernels of stages 8 to 27 pass on Vulkan too: spatium, nav, bake, motion director, video mocap, splats, orca, twin bench, neural
  surface, two pass occlusion, strata, lighting, ray tracing structures.

NOT RUN: MSL on a Mac (`spectrafx_metal_*`), WebGPU, a real GPU, MSVC, the whole suite, Studio. The WGSL pack must be recorded again.

About 220 headers of the engine are used by no build, app or test, most of them of LumaWeave. The owner decided on 28 December 2026 to
move them to Fledge as well, not to delete them.

Next: the volumes of SpectraFX, cloth, dents, triangle pairs; then the other SpectraFX shaders, texture graphs, sculpting, lighting.
