# UMBRA · Simulation contours

5.2.0 preview, [gameplay plan](mechanics-5.2.md#umbra--материальные-тени--q3). The native policy projects one authorized triangle under a point light onto a horizontal receiver. The result is a geometric contour. Collision, support and pinning are later stages.

| Policy | Scalar reference | GPU twin |
|---|---|---|
| Project one triangle | `engine/mechanics/Umbra.h` | `engine/mechanics/GpuUmbra.h` via GpuReal and shared SPATIUM kernels |

```cpp
#include "engine/mechanics/Umbra.h"

using namespace aiverse;
using namespace aiverse::lib::mechanics::umbra;
Projection p;
p.source = {0_fx,2_fx,0_fx};
p.caster = {{{0_fx,1_fx,0_fx}, {1_fx,1_fx,0_fx}, {0_fx,1_fx,1_fx}}};
p.receiverY = 0_fx;
const auto outline = project(p);
```

Select the active source, authorized caster and receiver from the same committed simulation tick. Use metres in one local frame with every input coordinate in [−128,128]. Do not sample render meshes, shadow maps, quality settings or the camera. The light must be above the receiver, every vertex on or above it and at least 0.001 m below the source. When any vertex would require magnification above 16, reject the whole primitive. Split or rebase larger scenes in the host.

For each vertex, multiply its XZ displacement from the source by the ratio of light height above the plane to light height above the vertex, then add the source XZ. The output preserves input vertex order. A contour with twice its projected area below 0.001 m² is rejected. An empty optional means no usable contour. The example produces (0,0), (2,0), (0,2). SIMD: exempt — single primitive without CPU batch traversal.

`GpuUmbra<>::append` stores twelve packed reals per eligible primitive. A rejected input adds no packet. The caller owns separate RHI storage buffers and retains them to the completion fence. Dispatch within a device frame. Decode six reals in XZ pairs per primitive and apply `checkedContour` before use. Each real uses `compute::kGpuRealWords<Real>` words. Use the scalar fallback when compute is unavailable. SPATIUM runners with `AIVERSE_SPATIUM_GPU_ONLY=umbra` compare Fixed coordinates bit for bit and FloatReal with maximum absolute error 0.0015 m per axis. The host must keep one simulation authority. Floating-point classification near the minimum-area boundary can differ across devices.

The headless and device fixtures cover geometry. Live server/client sessions with different graphics settings, scene binding, ECS installation, editor workflows and support transitions remain pending. See [handoff](../agent-handoffs/umbra.md).
