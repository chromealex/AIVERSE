# fledge-engine — stage 30: the particles of SpectraFX that live on the GPU

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-10.md.

- One kernel with 16 modes and 6 `#define` variants is now 12 kernels in `engine/compute/shaders/emitter.fdg`, with the program of an
  emitter in `emitter_code.fdg` and what particles fly into in `emitter_hits.fdg`. Each takes at most 8 storage buffers; before it
  were 18, which some Vulkan devices do not have. Curves and owners are flags in the uniform block, not variants.
- `ComputeParticles` runs them by the phases of `SpectraGpuFramePlan.h`; the numbers of modes are gone. Births that the GPU places take
  two calls (place, then birth), and a step of these takes two (move, then lists).
- The program alone (`gpu_program::VmPass`, before `MetalVmPass`) is the 13th kernel, `run_alone`. It uses the same interpreter and
  runs on Vulkan too.
- Deleted: `engine/fx/SpectraGpuProgramShaders.h` and all kernels of `engine/fx/SpectraGpuShaders.h` (the billboards stay for now).

Results (Linux container, Vulkan of Mesa in software):

- Old kernel against new ones, whole frames from the same input, 182 cases (both kinds of allocation, records and squares, ball, field,
  shifted field, depth, curves, owners, three ways to leave out what is not seen, no births, frozen, programs with all operations and
  with wrong statements, growth, packing): the same bits in all buffers, apart from the order that atomics give.
- 262144 particles, a frame: 22 ms before, 22 to 25 ms now, for the second pass over the list. Not measured on a real GPU.
- CTest pass: `spectrafx_vulkan_allocator` (new case: the program alone), `vfx_gpu_backend` (order of the kernels by name),
  `shader_source_storage`, `fledge_kernels_spirv`.

NOT RUN: MSL on a Mac (`vfx_metal_compaction_smoke` now runs the new kernels, `spectrafx_metal_*`), a real GPU, MSVC, the whole suite,
Studio. The WGSL pack must be recorded again.

Next: the shaders that draw these particles, then texture graphs, sculpting, lighting.
