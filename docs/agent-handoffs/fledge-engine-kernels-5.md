# fledge-engine — stage 24: compute shaders of queries, sorting and tree builds in Fledge

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-4.md.

- 46 kernels of 14 twins in `engine/spatial`, their GLSL and MSL text in the C++ headers is gone: `flat_query`, `kept_query`,
  `grid_query`, `wide_query`, `ray_boxes`, `packed_bvh`, `candidate_mask`, `radix_sort`, `neighbour_grid`, `light_clusters`,
  `depth_pyramid`, `jump_flood`, `morton_tree` and `ploc_tree` (`.fdg` in `engine/compute/shaders`).
- Shared by them: `bounds.fdg` (boxes against a box and planes), `slab.fdg` (a line through a box; `shape_cast` uses it too) and
  `morton.fdg` (the order along a Z curve).
- `gpu_query_detail::createKernel(device, kernel, label)` takes a `compute::Kernel`.
- One kernel now reads whole and packed nodes of the wide tree: `GpuWideParams::tree[3]` says which, the class sets it. The
  depth pyramid gets its `HzbConvention` as uniforms (`GpuHzbParams::spans`, `pass`), not as text.
- `spatium_candidate_mask` no longer prints the shader with `--glsl`: nothing used it.

Left in `engine/spatial` as text: `MortonKeyMergeShader.h`, `HomogeneousClipShader.h` and `hzbHidden*` of `HzbOcclusion.h`. The
renderer builds its own shaders of them; they go with it.

Results (Linux container, OpenGL ES of Mesa, software):

- Old and new kernels on the buffers and uniforms taken from the running CTests: every word of every buffer is the same. Where
  atomics choose the order of a list, the sorted lists are the same. `candidate_mask` had no test on a GPU, so it ran on 12 made
  inputs. Times are the same within the noise.
- CTest: `spatium_gpu_gles`, `nav_gpu_gles`, `compute_gpu_gles`, `fledge_kernels_spirv`, and all of spatium, strata, shatter,
  destruction and liqua that are built here pass. `liqua_mcp` and `splat_ops` did not run: their programs are not built here.

NOT RUN: as in the handoff of stage 20. The WGSL pack must be recorded again for the new kernels.

Next: `engine/nav`, then the other compute kernels.
