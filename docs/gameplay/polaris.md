# POLARIS · Magnetic interactions

5.2.0 preview, [gameplay plan](mechanics-5.2.md#polaris--магнитные-взаимодействия--q3). The current native policy evaluates a single pair. Hosts still own candidate selection, body binding and application of impulses.

| Policy | Scalar reference | GPU twin |
|---|---|---|
| Bounded pair force | `engine/mechanics/Polaris.h` | `engine/mechanics/GpuPolaris.h` using GpuReal and SPATIUM kernels |

## Native call

```cpp
#include "engine/mechanics/Polaris.h"

using namespace aiverse;
using namespace aiverse::lib::mechanics::polaris;
Magnet north{Pole::North, 1_fx, 2_fx, 12_fx};
Magnet steel{Pole::Passive, Real::fromRatio(1,2), 4_fx, 8_fx};
const Vec3 delta{1_fx, {}, {}};
const Vec3 onA = force(north, steel, delta);
const Vec3 onB = Vec3{} - onA;
```

Fields are pole, susceptibility (0 to 1), radius (0.001 to 10000 m) and pair force limit (0.001 to 1000000 N). Default material has zero response. Reject bad authoring with `valid`. Invalid fields or a nonfinite displacement yield zero force. Unlike poles attract. Equal active poles repel. A passive susceptible material follows either pole. Two passive materials have zero interaction.

Use the displacement from A to B in metres, in the same frame and from one tick. For radius R and force cap F use the smaller value on either body. Write u = delta / R and g = max(0, 8191/8192 − dot(u,u)). Multiply 2 g u by F and both susceptibilities. Reverse the sign for repulsion. This compact gameplay model softens to zero at coincidence and at the edge, with a continuous peak below 0.77 F before quantization. The small inset covers normalized coordinate rounding at diagonal boundaries in Q47.16. Apply component signs after rounding, then negate the whole result for the partner. SIMD: exempt — the scalar API reads one pair at a time with no traversal. A future batched CPU path needs independent SIMD review.

## GPU

For each candidate call `GpuPolaris<>::appendPair` to validate and append seven packed reals to one input vector. Each call reserves one output triple, including rejected pairs. Create distinct RHI storage buffers sized to 7 and 3 reals per pair (`compute::kGpuRealWords<Real>` words per real). Initialize once, dispatch inside the existing device frame, retain the buffers to the completion fence, then shut down the kernel set. Keep the CPU fallback on unsupported devices and failed dispatch. The twin shares validation and polarity admission with the scalar reference and evaluates the same force law with one shader body across Metal, Vulkan and GLES.

CTest `polaris_pairs` covers both modes. The SPATIUM GPU runners also execute both modes. For focused parity set `AIVERSE_SPATIUM_GPU_ONLY=polaris`. Deterministic output must match every component bit for bit. Float maximum absolute component error divided by max(1 N, F) must be at most 0.000002. See [handoff](../agent-handoffs/polaris.md) for backend results.

## Integration boundary

No component schema or new system is installed at this stage. Bind one Magnet per participating Entity. Read only current-generation endpoints. The optional Box3D host will apply equal and opposite impulses before its existing Scene step. Float trajectories cannot become lockstep input. CIRCUIT power routing, host scheduling, map editing, MCP and live demos remain subsequent work.
