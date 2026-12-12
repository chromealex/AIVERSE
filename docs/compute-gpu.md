# GPU twins of compute algorithms

SPATIUM (`engine/spatial`) and NAV (`engine/nav`) already have GPU twins for their algorithms. This page covers the
GPU twins of the other engine and library compute algorithms. Each twin runs on Vulkan, OpenGL ES 3.1 and Metal and
is checked against the unchanged CPU reference.

Rules:

- **Bit-identical.** A twin returns the same bits as the CPU function for every input, including the "no result"
  answer for out-of-range input. Integer and fixed-point algorithms are written with 32-bit integer operations only
  (every `int64` is a `uvec2`), so no driver precision or fast-math setting can change a result.
- **Moved, not rewritten.** The CPU function stays the reference and keeps its results. The twin follows its
  operation order line by line.
- **One kernel source.** Kernels use the shared GLSL/MSL subset of `engine/spatial/GpuComputeKernel.h`
  (`gpuKernelSource`, `GpuKernelSet`) and the 64-bit helpers of `engine/spatial/GpuFixedPoint.h`.
- **Exceptions are named.** Baked presentation output that is not simulation state may be verified within a
  tolerance instead. Such a twin is marked `GPU-TWIN: exempt — baked output, not sim state; tolerance-verified`
  in its header and listed below with the reason.

Tests: `compute_gpu_vulkan`, `compute_gpu_gles` (Linux; lavapipe / llvmpipe in CI) and `compute_gpu_metal`
(macOS, with `AIVERSE_SPATIUM_METAL_GPU_TESTS=ON`). The runners link only the graphics backend.

## Integer noise

`libraries/include/aiverselib/algorithms/GpuNoise.h`, twin of `Noise.h` (package `noise`).

| Kind (`GpuNoiseKind`) | CPU reference |
|---|---|
| `Value`, `Gradient` | `periodicValueNoiseSample`, `periodicGradientNoiseSample` |
| `Simplex`, `SimplexSkew` | `simplexNoiseSample`, `simplexSkewNoiseSample` |
| `Fractal` | `fractalNoiseSample` (all bases and modes) |
| `DomainWarp` | `domainWarpNoiseSample` |
| `Cellular` | `cellularNoise` (F1, F2 squared) |
| `Curl`, `Vector` | `curlNoise`, `vectorNoise` |

```cpp
#include <aiverselib/algorithms/GpuNoise.h>
using namespace aiverse::lib::algorithms;
GpuNoiseRequest req{};
req.kind = GpuNoiseKind::Fractal;
req.dimensions = 2;
req.seed = 7;
auto params = gpuNoiseParams(req, count);          // nullopt: the CPU rejects these options
GpuNoise noise; noise.initialize(device);
// points: gpuNoisePackPoints<2>(points), 3 x int64 per point; out: 5 x int64 per point
noise.dispatch(device, 2, pointsBuffer, outBuffer, *params);   // inside a GPU frame
auto results = gpuNoiseDecode(readBack);            // GpuNoiseResult: ok, value, v[3]
```

`gpuNoiseReference<N>(req, point)` is the CPU result in the same layout. One thread per point; up to
`spatial::kMaxGpuQueryEntries` points per dispatch.

The map generator noise (`engine/game/gen/GenNoise`) and the voxel generator noise (`engine/systems/voxelgen`) are
separate algorithms with different hashes. They are not merged into `Noise.h`, because that would change generated
maps and worlds; each gets its own twin.
