# Handoff: trees that the GPU builds, points on a sphere, what a view keeps

2026-12-29, landed in `claude/project-thread-85kgdi`: 3a348cd7aa, b47c09877a, 244d3804fe, 410910264f, 338055d3de. Written after the stage, from its commits, `docs/fledge/core.md` and the full test run.

## Done

- `ploc_rows.fdg` and `packed_rows.fdg`: trees built on the GPU and packed trees.
- `float_tree.fdg`: the distance to many bodies, trees that turn after their boxes have moved.
- `kept_seen.fdg`: what a view keeps of its last look, four boxes at a time.
- `sun_parts.fdg`, `occlusion.fdg`, `room_rows.fdg`: the shadow of the sun in parts, what large things hide, rooms.
- `light_cells.fdg`: lights of the cells of the view.

## Results

- Each kernel has a test in `tests/fledge/kernels` (`ploc`, `fields`, `kept`, `lights`, `flood`) with recorded runs in `recorded/`.
- Full run on Linux x64 at 37ee8644ff (whole set: 1514 of 1543 passed). Passed here: `fledge_kernels_spirv`, `spatium_gpu_contract`, `spatium_gpu_gles`, `spatium_gpu_vulkan`, `spatium_lights_jfa44`.

## Not run, open

- Real graphics cards, Metal and WebGPU.
- Windows (MSVC), iOS, Android and the web at these commits.

## Next

- The C++ sides go when their last caller in C++ has moved.
