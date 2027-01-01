# fledge-engine — stage 27: caves, volume mesh, destruction and block textures in Fledge

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-7.md.

- 22 kernels, about 1100 lines of GLSL and MSL text are gone. `.fdg` in `engine/compute/shaders`: `caves`, `volume_mesh`, `debris`,
  `load_paths`, `fracture_cells`, `block_textures`; shared `srgb`, more in `wide`.
- `GpuBcEncoder::encode` can write from a given word on, so `TextureGraphGpuOwner` uses it for the whole chain of levels. It made a
  shader text per level before, up to 20 pipelines; now there are 2.
- The kernel that finds the chunk below in `load_paths` does not use the counter, so it is not bound. The contacts of debris are at 2 in
  the last kernel, not at 3.
- All kernels of the libraries in `engine/spatial`, `engine/nav` and the twins of the catalog are in Fledge, so the shared shader text is
  deleted: `GpuFixedPoint.h`, `GpuInt64.h`, `gpuKernelSource`. `GpuKernelSet` stays.

Results (Linux container, OpenGL ES of Mesa, software):

- Old and new kernels on the buffers and uniforms taken from the running CTests give the same words, all 25 cases, floats too.
- CTest: `compute_gpu_gles`, `destruction_load`, `destruction_debris`, `destruction_split`, `modeling_volume_fields`,
  `texture_graph_gpu_resource_cache`, `fledge_kernels_spirv`, `compute_twin_catalog` pass.

NOT RUN: as in the handoff of stage 20, and the chain of levels of `TextureGraphGpuOwner` on Metal and Vulkan
(`texture_graph_gpu_acceptance`). The WGSL pack must be recorded again for the new kernels.

Next: SpectraFX, splats, sculpting, cloth, texture graphs; then the compute passes of the renderer.
