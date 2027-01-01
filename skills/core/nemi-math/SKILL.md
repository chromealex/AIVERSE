---
name: nemi-math
description: Use Nemi C++ math capabilities for fixed arithmetic, vectors and trigonometry, including native modules of external game projects.
---

# Nemi math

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

Matrices, systems of equations, curves and numerical integration are in the package `linear` of Fledge, in fixed.Q32: `linear` (vectors,
quaternions, 3x3 and 4x4 matrices, placing and its inverse), `linear/solve` (LU, inverse, determinant, Cholesky, QR, least squares, the
largest eigenvalue), `linear/curve` (Hermite, Catmull-Rom, B-spline, Bezier, length along a curve), `linear/numeric` (trapezoids, a root
between two bounds, Euler, midpoint, Runge-Kutta, Verlet).

## Calibrating coordinate frames

`engine/fledge/frames.fdg`. Choose a world number from 1. Use `aligned` for axes along
those of the world with a unit of length, or `calibrate` with the positions in
millimetres of the local origin and of the three unit points. For a voxel grid say
in the importer whether the origin is a voxel centre or corner.

```fledge
use fixed
use frames
use linear

fn in_centimetres(image: frames.Frame, p: linear.Vec3) -> linear.Vec3? {
	let zero = fixed.q32(0)
	let object = frames.aligned(image.world, linear.v3(zero, zero, zero), "cm")?
	return frames.between(image, object, p)
}
```

`turned_to_world`, `turned_from_world` and `turned_between` leave the translation out.
Normals require a separate inverse transpose. Another world, marks almost in one
plane or a coordinate above 2^20 give none. Errors can grow with distance: check
independent landmarks over the intended domain.

`History` keeps at most 4096 calibrations with rising ticks; `at(tick)` is the last one
at or before the tick, none before the first. `encode` and `decode` save the marks only.
Tests: `python3 tools/fledge/module_tests.py units frames recordings volumes`.

## Synchronized channels

Use `engine/fledge/recordings.fdg` and the [recording guide](../../../docs/time-series.md).
Add each named source once with an explicit physical unit, microsecond offset and
maximum interpolation gap. Check every record call. Pass none for missing samples.
Replay on the session clock and check Quality before consuming values. For Studio
or MCP use `time_series_preview` with AITS1 text. Preserve the returned canonical
recording for export. The preview has no filesystem or project mutations.
