---
name: nemi-noise
description: Deterministic value, gradient, simplex, cellular, fractal, vector, domain-warp and curl noise for native games, on the CPU and the GPU.
---
The noise is the Fledge package [noise](https://github.com/chromealex/fledge/tree/main/packages/noise). Fledge code uses it directly:

```fledge
use noise

let s = noise.fractal(noise.Vec { x: -32768, y: 98304, z: 0 }, 7, noise.plane(16, 16), noise.fbm(4))
if let v = s { print($"{v.value} {v.slope.x}") }
```

C++ calls it through `engine/fledge/Noise.h` (link `nemi_fledge`; the target of the package is `NEMI::lib_noise`), many points at once:

```cpp
#include "engine/fledge/Noise.h"
nemi::fledge::NoiseRequest r;   // kind, dimensions, seed, period, options of the octaves and of the warp
r.period = {16, 16, 0};
const auto results = nemi::fledge::noise(r, points);   // ok, value, v[3] for each point
```

- Positions, values and slopes are Q16: 65536 is one cell of the lattice. Periods are whole cells, 0 means that it never repeats.
- Limits: positions to 2^46, periods to 10^8, 1 to 16 octaves, lacunarity 1 to 8, gain 0 to 65536, a frequency of at most 65536,
  a warp of at most 8 cells. Outside of them there is no result (`none`, `ok == false`); nothing is clamped.
- Simplex noise has no periods. `SimplexSkew` repeats, at a position along the skewed axes of its lattice.
- Modes of a sum of octaves: FBm, Turbulence, Ridged, Billow. It is the weighted mean, and its slope follows the chain rule.
- Curl is a flow without sources or sinks up to rounding; it is not normalized.
- `engine/game/gen/GenNoise.h` stays the authority for saved worlds. Do not replace it.

Test: `fledge_noise` (recorded results of the C++ before); the package has its own.

GPU twin: include `<nemilib/algorithms/GpuNoise.h>` (it includes `engine/spatial/GpuComputeKernel.h`, so the include path needs the repository root and a `gfx::Device`). `GpuNoiseKind` covers Value, Gradient, Simplex, SimplexSkew, Fractal, DomainWarp, Cellular, Curl and Vector. Build parameters with `gpuNoiseParams(request, count)` (nullopt when the CPU rejects the options), upload `gpuNoisePackPoints<N>(points)` (3 x int64 per point), call `GpuNoise::dispatch(device, N, points, out, params)` inside a GPU frame, read back 5 x int64 per point and decode with `gpuNoiseDecode`. Every result, including `ok == false` for out-of-range points, is bit-identical to `gpuNoiseReference<N>`, the results of the CPU: all int64 work is done with 32-bit integer operations. Tests `compute_gpu_vulkan`, `compute_gpu_gles`, `compute_gpu_metal`; see docs/compute-gpu.md.
