# fledge-engine — stage 21: compute shaders of voxels, hulls, ground, heat and splats

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels.md.

- `mesh_voxels.fdg`, `convex_hull.fdg`, `soft_ground.fdg`, `heat.fdg` and `splats.fdg` in `engine/compute/shaders`: 7 kernels. Their
  GLSL/MSL text in the C++ headers is gone.
- `wide.fdg`: whole numbers of 64 bits as two halves, for the kernels that used the `I64` helpers of `gpuKernelSource`.

Results (Linux container, OpenGL ES of Mesa, software):

- Old and new kernels on the same random input: every word of every buffer is the same to the bit.
- The voxels took 0.6 ms instead of 0.5 ms there, with 40 bodies: a product of 64 bits has no instruction in Fledge's GLSL. On a
  Mac the text before used `long`; not measured. The others took the same time.
- CTest `compute_gpu_gles`, `spatium_gpu_gles`, `splat_gpu_gles` and `fledge_kernels_spirv` pass.

NOT RUN: as in the handoff of stage 20.

Next: the kernels with fixed-point text (`kGpuFixedFunctions`) in `engine/nav` and `engine/spatial`, over `number.fdg`.
