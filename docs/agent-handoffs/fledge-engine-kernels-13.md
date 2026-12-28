# fledge-engine — stages 32 and 33: shader graphs of particles, texture graphs

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-12.md.

The compilers of the graphs stay in C++ and write GLSL and MSL. All text around and under what they write is Fledge now.

Particles with a shader graph:

- `particle_graph`, `particle_graph_display` and `particle_graph_sources` in `engine/render/shaders`, with a hole for the graph
  (`graph_hole.fdg`). `render::graph::fill` puts the statements in; `tools/fledge/shaders.py` checks that the parameters keep their names.
- `shaders.py` gives textures their slots in the order of the parameters, not of the first sample.
- Deleted: `engine/fx/ParticleShaders.h`, `engine/fx/FxDisplayShaders.h`, the making of shaders in `SpectraGpuMaterial.h`.

Texture graphs:

- `texture_patterns.fdg` (noise, cells, the 14 patterns), `macro_morph.fdg` (relief of MACRO surfaces, also for the rays into them and
  for the resolve of Prisma) and `texture_formula.fdg` (what formulas call). `shaders.py` makes headers with only the functions.
- The generated text names them by a line, and the text for Metal or GLSL gets those of its language. Before, one MSL text was
  turned into GLSL by replacing words.
- Deleted: `TextureGraphGpuPatterns.h` and the texts in `TextureGraphGpu.h`, `TextureGraphCustomCompute.h`, `TextureGraphMacroSurface.h`.
- The tracer in `MacroSurfaceRayGpu.h` stays until MACRO moves.

Results (Linux container, Vulkan of Mesa in software):

- Particles: 88 pictures, old and new, agree within 0.001.
- Texture graphs: 321 generated kernels, old and new, 3185664 values, all the same: every pattern and its mask in 4 scales, noise,
  cells, the 8 MACRO reliefs, fused and split graphs, formulas, reads with both filters and addresses, 8 kernels of rays.
- CTest pass: the 15 `texture_graph_*` tests, vfx_graph_ops, macro_material, shader_graph, spectrafx_vulkan_allocator,
  vfx_gpu_backend, vfx_graph_runtime, fledge_shaders_gles, spectrafx_contract.

NOT RUN: MSL on a Mac, a real GPU, WebGPU, MSVC, the whole suite, Studio, `texture_graph_gpu_acceptance`, the resolve of Prisma for
MACRO on a device.

Next: sculpting and VIVID, lighting with the 220 headers that nothing includes, the other passes.
