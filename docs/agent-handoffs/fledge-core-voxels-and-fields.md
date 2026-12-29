# Handoff: trees of voxels, bricks, distances to closed meshes

2026-12-29, landed in `claude/project-thread-85kgdi`: f5a42fa319, 341e35ee41, fe1529bddd, cd9bdeab9f. Written after the stage, from its commits, `docs/fledge/core.md` and the full test run.

## Done

- Voxels, values in bricks and the ways through them come from `spatial/voxels`, `spatial/bricks` and `navigation`; `brick_rows.fdg` makes the rows for the kernels.
- `mesh_field.fdg` and `geometry/distance` replace `MeshDistanceQueries.h` and `MeshDistanceGrid.h` of `engine/bake`, `MeshSdf.h` and `GpuMeshSdf.h` of `engine/spatial`. The C++ sides lie in `engine/bake/fledge`.

## Results

- Tests: `tests/fledge/mesh_field.cpp`, `tests/fledge/kernels/spaces.fdg`.
- Full run on Linux x64 at 37ee8644ff (whole set: 1514 of 1543 passed). Passed here: `fledge_kernels_spirv`, `fledge_mesh_field`, `spatium_structures48`.

## Not run, open

- Real graphics cards, Metal and WebGPU.
- Windows (MSVC), iOS, Android and the web at these commits.

## Next

- The C++ sides go when their last caller in C++ has moved.
