# RESONANCE · Mechanical response

5.2.0 preview, [gameplay plan](mechanics-5.2.md#resonance--механический-резонанс--f3). A source drives a receiver once per fixed tick. The normalized envelope represents the level of mechanical excitation. It omits carrier phase and sound synthesis.

| Policy | Scalar reference | GPU twin |
|---|---|---|
| One receiver tick | `engine/mechanics/Resonance.h` | `engine/mechanics/GpuResonance.h` via GpuReal and shared SPATIUM kernels |

```cpp
#include "engine/mechanics/Resonance.h"

using namespace aiverse;
using namespace aiverse::lib::mechanics::resonance;
Drive motor{80_fx, 1_fx};
Resonator beam{80_fx, 5_fx, Real::fromRatio(1,4), Real::fromRatio(3,4)};
Real prior{};
const Response response = advance(motor, beam, prior);
```

A drive supplies a frequency in Hz and normalized intensity from 0 to 1. Zero intensity switches it off. Active frequencies and the natural frequency must be positive and at most 20000 Hz. Half-width is 1 to 20000 Hz. Damping and threshold are greater than zero and at most 1. Use `valid` before storing authored values. Invalid input preserves the prior level and produces no rising edge.

Let δ be the drive frequency minus the natural frequency, and w the half-width. The target level is intensity times w²/(w² + δ²). At either half-width offset, the response is half the tuned response. Every tick removes the damping fraction of the remaining error, with a minimum step of 1/65536 that stops exactly at the target. An unpowered source therefore settles to zero. A threshold crossing requires the previous level below the threshold and the new level at or above it. Persist only the committed level in the ECS host. Replaying a transition with the same prior level reproduces the edge. The host must consume it once per confirmed tick.

The CPU reference takes one input state and returns one response. SIMD: exempt — there is no CPU batch traversal. `GpuResonance<>::appendSample` validates the input and packs five reals per accepted sample. The caller owns separate input and output storage buffers, with one result per receiver, using `compute::kGpuRealWords<Real>` words per real. Dispatch inside a device frame and retain storage through the completion fence. On failure apply the CPU policy. Compute rising edges on the host from the accepted result and previous level. Use the same authority for a whole simulation. The float error tolerance does not ensure the same threshold decision near equality.

Tests cover scalar excitation and release in both modes. SPATIUM runners with `AIVERSE_SPATIUM_GPU_ONLY=resonance` compare Fixed results bit for bit and FloatReal with maximum absolute error 0.000002. See [handoff](../agent-handoffs/resonance.md) for backend results. Structural propagation, ECS installation, durable event delivery and editor workflows remain subsequent stages.
