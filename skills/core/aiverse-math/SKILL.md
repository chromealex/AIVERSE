---
name: aiverse-math
description: Use AIVERSE C++ math capabilities for fixed arithmetic, vectors and trigonometry, including native modules of external game projects.
---

# AIVERSE math

Resolve paths relative to the engine root. Read `libraries/catalog.json`,
`docs/libraries.md` and `docs/native-modules.md` before integration.

## Select and integrate

- Layer: **simulation**. Current coverage: Fixed arithmetic, vectors and trigonometry.
- Read `engine/core/FixedMath.h` as the current API authority. No Lua implementation is required.
- Use existing Fixed; angles in turns. Check zero vectors and overflow.
- Use the existing C++ engine API documented in the source above. This reference entry is not a standalone library target.
- Use `examples/native/libraries` as a compiling project-local example.
- Pin with `python3 tools/libraries/catalog.py pin math --project /absolute/game` for C++ foundation entries; verify with the same command using `verify` before upgrading.
- Do not copy algorithms into the game. Extend the common library if a reusable operation is missing.

## Contracts

IDs and indices are zero-based unless documented otherwise; task worker IDs are positive.
Keep definitions immutable. Store persistent gameplay values in NativeState values/arrays,
reconstruct transient structures locally and write changes back before returning from a tick.
Library containers do not register ECS pools, hash themselves or serialize automatically.
Never retain references across rollback. Validate commands before calling helpers.
No floating-point scores or platform RNG in simulation. Supply sim.rng() through an explicit adapter
with the documented integer range. Resolve ties deterministically; sort entity inputs by index.
Presentation.h is presentation only and must not drive simulation outcomes.

## Verify

Run `python3 tools/libraries/catalog.py check`, `python3 tests/libraries/run.py` and
`python3 tests/libraries/native_consumer.py` after integration changes.
For simulation integration run full engine tests and headless restore/template checks from AGENTS.md.
Coverage is deliberately bounded by the catalog; do not claim BT/GOAP, flow solvers or the entire
category is implemented when only its foundational API exists.

Runtime library: none. This recipe integrates an existing engine subsystem or runs host tools;
it does not provide a separate runtime implementation. Pin the engine revision for that owner.

FixedInterpolation.h extends existing engine math with clamped Q16 lerp (scalar/Vec3), six easing modes and cubic Bezier via de Casteljau. Endpoints bounded to ±2^60 raw; invalid endpoints return nullopt. No floating point. No builds/tests yet.

FixedQuaternion.h: bounded Q16 normalization, normalized Hamilton product, axis-angle in turns, shortest-hemisphere NLERP and vector rotation. Invalid/near-zero inputs return nullopt. Uses existing FixedMath; no float. No build/tests.

FixedQuaternion.h adds normalized rotation inverse, shortest-arc SLERP with NLERP fallback, right-handed rotation basis conversion and look rotation (+Z forward/+Y up). Parallel up/forward rejected; approximate orthonormal basis required. No float or tests.

FixedMatrix.h: row-major 3x3/4x4, column-vector convention, bounded multiply, transpose, TRS, affine point/direction transform and inverse TRS without shear. Near-zero scales rejected; no general inverse yet. Q16 only. No build/tests.

FixedCurves.h: cubic Hermite and derivative, uniform Catmull–Rom, uniform cubic B-spline, sampled arc length table and distance-to-parameter lookup. Bounded Q16 coordinates, 1–4096 samples; approximate constant speed, not exact arc length. No builds/tests.

FixedNumerical.h: bounded trapezoid quadrature, bracketed bisection (continuous function precondition, explicit convergence), scalar Euler/midpoint/RK4 ODE step and constant-step position Verlet. Callbacks return optional<Fixed>; deterministic Q16, quantization limits apply. No build/tests.

FixedLinear.h: bounded Gauss-Jordan with partial pivoting, multiple RHS, general inverse, packed pivoted LU and determinant (nullopt on singular/near-singular or range rejection). Dimensions 1–16, Q16 rounding; no accuracy guarantee for ill-conditioned matrices. No tests.

FixedLinear.h adds fxLUSolve (validated permutation and bounded substitutions), fxCholesky (exactly symmetric input, positive pivots), fxResidualInfinity (absolute Q16 residual, not relative error). Dimensions 1–16. No build/tests. QR and least squares remain.

FixedQR.h: thin modified Gram-Schmidt QR, full-rank least squares (rows <=64, columns <=16), symmetric power iteration with caller seed and explicit eigenpair residual/convergence. Not a full eigensolver; Q16 conditioning limits apply. No build/tests.

## Calibrating coordinate frames

Include `engine/core/CoordinateFrames.h` and use the existing engine Fixed implementation.
Choose a nonzero shared world ID. Keep one `aiverse::frames::History` per frame in
the host's state. World, object, device, image and anatomical frames use the same API.
Use `Frame::aligned` for an axis-aligned length unit or `Frame::calibrate` with the
world positions in millimetres of the local origin and the three positive unit points.
These are absolute positions. For a voxel grid specify whether the origin is a voxel
centre or corner in the importer. Axis steps encode scale, shear and handedness.

```cpp
using namespace aiverse;
auto image = frames::Frame::calibrate(7, {{}, {0_fx, 1_fx, 0_fx},
                                         {2_fx, 0_fx, 0_fx}, {0_fx, 0_fx, 3_fx}});
auto object = frames::Frame::aligned(7, {}, units::Unit::Centimeter);
if (image && object) {
    auto point = image->mapTo(*object, {10_fx, 5_fx, 0_fx});
    // Check point before use. This example gives (1, 1, 0) in centimetres.
}
```

Use `Kind::Displacement` to omit translation. Normals require a separate inverse
transpose. A different world ID, invalid calibration or out-of-range result returns
an empty optional. The local coordinates, world coordinates and relative offsets
are bounded by 2^20 per component. Each axis maximum absolute component must be
in [16/65536, 16384] mm. The normalized inverse residual is limited to 16 Q16 steps
per element and the recovered local unit landmarks to 32 steps per component.
Errors can grow with distance. Check independent landmarks over the intended domain.

Append strictly increasing ticks, at most 4096 entries per history. Query `at(tick)`
for the last calibration effective at that tick. There is no implicit identity before
the first tick. Persist `encode()` bytes with the host frame ID and check `restore()`
before continuing. Version 1 stores tick, world ID and landmarks per record, rebuilding
derived transforms on load. The enclosing store is responsible for integrity checks.
Run CTest `^(physical_units|coordinate_frames)$` for the two foundation APIs.

## Synchronized channels

Use `engine/core/TimeSeries.h` and the [recording guide](../../../docs/time-series.md).
Add each named source once with an explicit physical unit, microsecond offset and
maximum interpolation gap. Check every record call. Pass nullopt for missing samples.
Replay on the session clock and check Quality before consuming values. For Studio
or MCP use `time_series_preview` with AITS1 text. Preserve the returned canonical
recording for export. The preview has no filesystem or project mutations.
