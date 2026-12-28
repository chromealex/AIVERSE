# Fledge in the engine: sim

Code: `sim`, `world`, `game`, `physics`, `physis`, `mechanics`, `fluid`, `cloth`, `destruction`, `buildings`, `actor`, `neural`, `toolkit`, `libraries/include`, `animation`, `character`. Rules: [Fledge in the engine](../fledge-in-engine.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| Heat and phases of matter | `heat.fdg` | `HeatField.cpp`, `HeatKernels.inl` |
| Soft ground: tracks, slopes, falls of snow | `soft_ground.fdg` | `SoftGround.cpp`, `GroundKernels.inl` |
| Soft bodies: jelly, rubber, clay | `soft_body.fdg` | `SoftBody.cpp` |

What is left of these `.cpp` files holds the memory of a field and calls the functions. Their `io` layouts did not change, so saved
games open.

## Measured

Linux, x64, Release, GCC. New code is built for the plain x64 (SSE2); the old code chose AVX2 at run time.

| Work | Before, AVX2 | Before, SSE2 | Now |
| --- | --- | --- | --- |
| Heat, conduct, 96x32x96 cells | 1.05 to 1.2 ms | 1.4 to 1.55 ms | 1.75 to 1.85 ms |
| Heat, settle, 96x32x96 cells | 1.3 ms | 1.3 ms | 1.1 to 1.4 ms |
| Soft ground, one step, 512x512 cells | 0.27 ms | 0.59 ms | 0.64 ms |
| Soft ground, one press of a foot | 9.6 us | | 10.3 us |
| Soft body of 10x10x10 cells, one tick | 6.1 ms | | 7.9 ms |

The temperature of one cell costs a call (0.1 us), so code that reads many takes `HeatField::temperatures()` once.

## Differences

- `HeatField` and `GroundField` have no choice of a SIMD backend any more: there is one code.
- A soft body that is thrown stops 1 km from the corner of the field. The C++ ran over the end of its numbers there and could
  loop for ever. Up to that place the numbers are the same.

## Loops that become SIMD

The C compiler makes SIMD of a Fledge loop when the bounds checks can leave it: the innermost `for x in a..b`, an index that is the
loop variable plus something that does not change, the array in a local variable, the reads outside of `unchecked(...)` and only the
arithmetic inside. `_exchange` in `heat.fdg` and `_move` in `soft_ground.fdg` are examples.
