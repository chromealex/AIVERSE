# fledge-engine — stage 29: cloth, gas, volumes, dents and triangle pairs in Fledge

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-9.md.

- 13 kernels in `engine/compute/shaders`: `cloth`, `dents`, `gas` (the box of smoke and fire, particles that give to it and take from
  it), `puff_order` (particles of smoke from far to near), `triangle_pairs` (separate, meet, bounce), `volume_view` (the box of gas,
  one effect of shapes, many of them, shapes with gas). `flames` holds the shapes that the last three share.
- Deleted: 7 headers of shader text, 6 of `engine/fx` and `engine/cloth/ClothComputeShaders.h`.
- `MeshPairCompute` picks its kernel by `MeshPairKernel`, not by a text.

Results (Linux container, Vulkan and OpenGL ES of Mesa in software):

- Old text against new kernel, the same input, 162 cases: cloth, gas, particles of smoke, dents and all volumes give the same bits.
  Triangles that meet differ by 1.2e-6 at most, impulses by 2e-7.
- New case in `spectrafx_vulkan_allocator`: fire, fire of fronts, smoke and magic on the GPU against the CPU, light and shade differ
  by 0.6% to 2.4% (limit 3%).
- CTest pass: `cloth_runtime`, `cloth_sleep`, `cloth_lod`, `cloth_gpu`, `cloth_render`, `cloth_gpu_parity_vulkan`,
  `cloth_gpu_parity_gles`, `spectrafx_vulkan_allocator`, `spectrafx_functional_volume`, `object_deformation`,
  `shader_source_storage`, `fledge_kernels_spirv`.

NOT RUN: MSL on a Mac (cloth, dents and `spectrafx_metal_*`), `deformation_mesh` (its target is not in this configuration), WebGPU,
a real GPU, MSVC, the whole suite, Studio. The WGSL pack must be recorded again.

Next: the particles of SpectraFX that the GPU owns, its other shaders to draw, then texture graphs, sculpting, lighting.
