# Fledge, core: ways between circles go into the package

- `navigation/circles` is a new module of the Fledge package `navigation` (pull request 78 of chromealex/fledge): `rounds` prepares the ways
  between round obstacles once, `path` finds the shortest one with arcs and links, `corners` gives points for `navigation/crowd`.
- Deleted here: `engine/nav/CircleNavigation.h`, `GpuCircleNavigation.h`, `engine/fledge/CircleWays.*`, `circle_ways.fdg`, the kernels
  `engine/compute/shaders/circles.fdg`, their tests and exports. Nothing in the engine used them, so the package is not called from here yet.
- Checks of the package: 8000 random scenes, half of them with whole numbers so that many circles touch, against a separate search in
  Python: the same lengths, no step inside of a circle. 4000 scenes take 0.4 s; the old code took 0.29 s for 240 ways.
- In the engine build: `nav_composite`, `nav_gpu_vulkan` (lavapipe), `nav_gpu_gles` and seven more `nav_*` tests pass. Metal was not run.

Next: raise `generated/VERSION` when the pull requests are in (the simulation area does it), then `zstd.decode_into` in `Zstd.cpp`.
