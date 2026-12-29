# Handoff: spatial search from the packages `spatial` and `geometry`

2026-12-29, landed in `claude/project-thread-85kgdi`: e9667416fc, a1bef972c9, 51fe5af1d1, 6a2b92aeaa, 9995e65770, 97e3f2948e, 3283d7f475. Written after the stage, from its commits, `docs/fledge/core.md` and the full test run.

## Done

- Triangulations, hulls, convex parts, nearest points, trees and grids of boxes, rays, swept and convex bodies, moving boxes, changes, balls, neighbours in a crowd and rooms through doors come from the packages. The headers that went are named in the table of `docs/fledge/core.md`.
- Rows for the kernels: `space_rows.fdg`. Tests of the kernels in Fledge: `tests/fledge/kernels/convex.fdg`, `ways.fdg`.
- `ray_tree.fdg` and `msgpack.fdg` became faster.

## Results

- The kernels are compared with the packages on the CPU, and the recorded runs are repeated on a device by `tests/render/recorded_kernels.h`.
- Full run on Linux x64 at 37ee8644ff (whole set: 1514 of 1543 passed). Passed here: `fledge_kernels_spirv`, `spatium_base`, `spatium_budgeted_buckets`, `spatium_candidate_mask`, `spatium_caverns`, `spatium_clip`, `spatium_collision`, `spatium_curves`, `spatium_ddgi_cell_range`, `spatium_dense_buckets`, `spatium_device_background_budget`, `spatium_exact_metric`, `spatium_gpu_contract`, `spatium_gpu_gles`, `spatium_gpu_vulkan`, `spatium_grid`, `spatium_legacy_clip_envelope`, `spatium_lights_jfa44`, `spatium_lod_obb44`, `spatium_metal_frame_cost`, `spatium_metal_icb_instance_rows`, `spatium_metal_icb_reservations`, `spatium_metal_icb_roster`, `spatium_migration`, `spatium_migrations`, `spatium_migrations_render`, `spatium_migrations_voxel`, `spatium_morton_batch_trial_budget`, `spatium_morton_batch_workload`, `spatium_morton_bvh`, `spatium_morton_delta`, `spatium_morton_maintenance`, `spatium_morton_measured_route`, `spatium_morton_snapshot_policy`, `spatium_pairs_knn`, `spatium_performance_bench`, `spatium_performance_router`, `spatium_portals`, `spatium_presentation_work_budget`, `spatium_quantized_bvh`, `spatium_segment_cells`, `spatium_structures48`, `spatium_terrain_selection`, `spatium_terraweave`, `spatium_topology49`, `spatium_treelet`, `spatium_trees_lists`, `spatium_water_bvh`, `spatium_wide_bvh`, `spatium_world_cast`.

## Not run, open

- Real graphics cards, Metal and WebGPU.
- Windows (MSVC), iOS, Android and the web at these commits.

## Next

- Slower places: the list at the end of `docs/fledge/core.md`, to speed up after the move.
- The C++ sides go when their last caller in C++ has moved.
