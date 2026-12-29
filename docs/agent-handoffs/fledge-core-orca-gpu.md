# Crowds on the GPU, the compute profiler and the choice of a path in Fledge

- `engine/fledge/game/orca_gpu_batch.fdg`: `GpuOrca.h` and `OrcaGpuBatch.h`, at once and with an answer some frames later. `avoidance.fdg` calls it, has
  `set_compute`, `set_async_compute`, `submit_async_compute` and `receive_async_compute` for the host, and now takes the job of the last tick away as the C++ does.
- `engine/fledge/compute_twins.fdg` (the catalogue), `compute_profile.fdg` (counts of many threads, scopes, late times), `compute_choice.fdg` (choice, context,
  runtime of a host). A host gives a match a `game/gfx.Device`: the door of the device, its timer and the kernel.
- Compared with the C++ of bdb52bee32 by a program outside the tree: 60 runs of six random crowds on a device that notes all calls and refuses some: the same
  calls, velocities, counts and bytes; on Vulkan (llvmpipe) with `run` and `submit` the same velocities, equal to `crowd.keep_clear` for every body.
  `fledge test` holds the cases of `compute_profile_test.cpp` and `compute_policy_test.cpp`.
- Not compared on Vulkan: times of the GPU (the comparison was linked from two builds, and the C++ side got none there); the calls for them are the same.
- Not run: the generated C of the game library, its matches, a match with a GPU.
- Next: the lighting that is left in engine/render (`GiMainGpuBridge.h`, caster rosters).
