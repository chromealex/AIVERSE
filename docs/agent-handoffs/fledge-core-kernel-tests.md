# Fledge, core: kernels tested in Fledge; circles and corridors on the GPU again

The GPU versions of ways between circles and of walks on a mesh went when their C++ was deleted. They are back, without C++ hosts.

- `engine/compute/shaders/circles.fdg` and `corridor.fdg`. Their comments say what each buffer holds; `spatial::GpuKernelSet` runs them.
- `tests/fledge/kernels/circles.fdg` and `corridor.fdg` call the kernels on the CPU and compare them with the package `navigation`:
  60 scenes of circles; 1200 rays, paths with cut corners and 96 people over 8 steps. All are equal.
- `tools/fledge/kernel_tests.py` runs these tests and writes the recorded runs. `nemi_compute_gpu_{metal,vulkan,gles}` repeat them on the
  GPU and compare the buffers. How to add one: [Fledge in the engine](../fledge-in-engine.md#compute-shaders).
- The tests need the compiler and the package of fledge PR 78 (ab4be56e). They are not in CTest, because CTest has no Fledge compiler;
  what they record is, through the GPU tests.

Checks on Linux x64: `kernel_tests.py --check` passes, 10 and 12 tests. `nemi_compute_gpu_vulkan` on lavapipe and `nemi_compute_gpu_gles` on
llvmpipe (`EGL_PLATFORM=surfaceless`) pass: 22 recorded runs, 26 buffers, and all older twins. With one wrong digest the test fails, as it
should. Not run: Metal, a real GPU, WebGPU.

Next: the GPU version of the mesh from triangles (`nav_layers.fdg`), the path scheduler, ways on a sphere outside the map grid.
