# fledge-engine — stage 20: the first compute shaders

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-passes.md.

- `engine/compute/shaders`: `number.fdg` (Fixed as two words, or a float), `polaris`, `resonance`, `umbra`, `liqua`, `liqua_flip`,
  `liqua_flood`, `liqua_lattice`: 19 kernels, each in two numeric modes. The GLSL/MSL text in their C++ headers is gone, and with
  it `gpuRealFunctions` of `engine/compute/GpuReal.h`.
- `tools/fledge/shaders.py` makes compute shaders too. A function that several kernels of a file use is in the header once.
- `spatial::GpuKernelSet` takes a `compute::Kernel`.
- Fledge needed two repairs, on its branch `claude/shader-structs` (59971ebd): structs and operators of another file in shaders,
  and `array(N, x)` of a `value struct`. Make the headers with that compiler until it is in main.

Results (Linux container, OpenGL ES of Mesa, software):

- Old and new kernels on the same random input, both modes: every word of every buffer is the same to the bit, for all 19.
- Time about the same; the numbers are small and noisy.
- CTest `compute_gpu_gles`, `spatium_gpu_gles` and the new `fledge_kernels_spirv` (all kernels to SPIR-V) pass.

NOT RUN: the MSL on a Mac, a run in Vulkan, WebGPU (its pack of translated shaders must be recorded again), a real GPU, the whole
suite, Studio, and stages 8 to 20 with MSVC, on macOS, iOS and Android.

Next: the kernels over `gpuKernelSource` in `engine/spatial`, `engine/nav` and the others (about 53 files).
