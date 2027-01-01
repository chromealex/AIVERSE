# fledge-engine — stage 25: compute shaders of navigation in Fledge

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-5.md.

- 51 kernels of 12 twins in `engine/nav`, their GLSL and MSL text in the C++ headers is gone (3200 lines): `cell_search`,
  `graph_field`, `grid_field`, `circles`, `corridor`, `groups`, `nav_layers`, `grid_paths`, `grid_planner`, `brick_field`,
  `sparse_paths`, `brick_paths` and `volume_paths` (`.fdg` in `engine/compute/shaders`). No shader text is left in `engine/nav`.
- Shared by them: `heap.fdg`, `links.fdg` (the table of off-mesh links), `grid_links.fdg` (guesses with links), `grid_steps.fdg`,
  `volume_steps.fdg` and `brick_volume.fdg`. `wide.fdg` got `root` and `ratio`, `number.fdg` got `part`.
- `GpuKernelSet::encodeReset` zeroes a counter with the kernel `flat_query::reset`. Some passes bind fewer buffers than before: a
  kernel lists only what it uses.
- `shaders.py` writes `atomic_get` in GLSL as a plain read, as the old text did; `atomicOr(x, 0)` was twice as slow on Mesa.
- `compute_twin_catalog` failed since the modeling stages: two rows were missing in `ComputeTwinCatalog.h`. They are there now.

Results (Linux container, OpenGL ES of Mesa, software):

- Old and new kernels on the buffers and uniforms taken from the running CTests: every word of every buffer is the same. Sweeps that
  read what they write were compared on one thread. Times are the same within the noise; the any-angle search in bricks went from
  44 to 27 ms.
- CTest: `nav_*`, `nav_gpu_gles`, `spatium_gpu_gles`, `compute_gpu_gles`, `game_orca_gpu_gles`, `twin_bench_gles`,
  `fledge_kernels_spirv` and `compute_twin_catalog` pass.

NOT RUN: as in the handoff of stage 20. The WGSL pack must be recorded again for the new kernels.

Next: the other compute kernels (neural, audio, voice, video, bake, animation, terrain, water, modeling).
