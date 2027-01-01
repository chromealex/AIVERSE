# Match vehicle controllers and the six drives

Base 31dd29c8bf. Registration 618ff3b96a. Implementation 6f51a9e2aa.
Shared reading 31.4% switched, 59.5% written.

## Scope

VehicleControllers.h is Ready for callers. vehicle.fdg already owns the
four solvers, limits, events and telemetry. game/vehicle_controllers.fdg
already owns the types, contacts, control input, reset, steering, suspension
readback, collision and pair response, preparation and authoritative step.
It now also writes the six shared suspension slots and offers each config
check separately using the same rows as the solver. Actor commit and grid
save validation use the same typed state check. outside.vehicles_valid
no longer packs 17 numbers and eight words into two temporary arrays.
Native consumers remain in place. No change to physics or generated code.

## Why the Linux float digests failed on Mac

tests/fledge/streets.cpp had a single historical Linux x64 float digest
per drive. The original controller from 0b47585e98^ also fails all six
on Mac. FixedMath.h specifies native double trig for float with no
cross-platform bit guarantee. On x86_64 the old Release C++ and the
current adapter agree exactly. On arm64 the optimized native binary
imports __sincos_stret. The Fledge binary uses separate sin and cos.
Keeping normal Release flags and disabling only the two corresponding
compiler builtins in an extra build of the old source reproduced every
adapter record, including the running digest. The normal arm64 Release
build differs in low bits. No change of compiler flags in production.

| Drive | x86_64 old and current | arm64 old Release | arm64 scalar C++ and current |
|---|---|---|---|
| Car | ba5b9cc140fac474 | 5f0c8dea6d75ed60 | d3fa46f7c68007cf |
| Springs | abd6a250f2a9b11d | 0b4886db769f602c | 569a1f403a571a10 |
| Manual | 18a4a9f6921ee087 | ccfb9c70936cbf57 | 7c665d59ca34b01e |
| Tracks | 4861870fd1978726 | 4b3ca643232ab412 | 91782343ce1afcb4 |
| Hover | 9e56356b195e9a54 | 0ce49a262189d9b9 | dea5cd96897c5c1b |
| Aircraft | c0909ac584367f20 | b9fb6c41eeec5ef2 | c39b69a4c0d25fd9 |

Compared all 18,000 ticks on each architecture. Every discrete field
and event digest agreed. Maximum absolute differences from normal arm64
Release were 1.421e-13 in position, 2.842e-14 in velocity, 4.547e-13 in
the remaining channels. The comparison requires the exact scalar trace
and exact old arm64 Release sums in addition to checking these differences.
streets.cpp uses one exact float digest per Mac CPU. Fixed, Linux and
other platforms retain their previous expectations. No Linux run here.

## Reproduce

From the repository root, set TMPDIR to scratch space on BUILD_VOLUME.
Use an existing native archive for each CPU. The trace script uses the
original driver and header from Git and keeps its output in TMPDIR.

```sh
python3 -B tests/fledge/compare/vehicle_rides.py x86_64 "$BUILD_ROOT/mac/libnemi_fledge.a" "$TMPDIR"
python3 -B tests/fledge/compare/vehicle_rides.py arm64 "$BUILD_ROOT/perf-arm-reference/libnemi_fledge.a" "$TMPDIR"
for arch in arm64 x86_64; do
  archive="$BUILD_ROOT/mac/libnemi_fledge.a"
  if [ "$arch" = arm64 ]; then archive="$BUILD_ROOT/perf-arm-reference/libnemi_fledge.a"; fi
  for mode in 0 1; do
    clang++ -std=c++20 -arch "$arch" -O2 -ffp-contract=off -DNEMI_NUMERIC_FLOAT=$mode \
      -I. -Ilibraries/include tests/fledge/streets.cpp engine/core/Fixed.cpp engine/core/FixedMath.cpp \
      "$archive" -Wl,-dead_strip -o "$TMPDIR/streets-$arch-$mode" && "$TMPDIR/streets-$arch-$mode"
  done
done
```

All four streets runs passed. The first trace harness mistakenly included
the historical header for the adapter as well. Isolated that header in a
separate include directory and reran both CPU comparisons successfully.

tests/fledge/compare/old_sums/vehicle_controller.cpp gave 16979662792479876188
fixed and 928893139875964375 float for both headers on both architectures.
Three new Fledge checks include those same digests and state rejection.
The initial scratch suite missed the example path for vehicle_frame.
With CPATH set to the repo root, pinned 7e23e18aa9 interpreter ran
vehicle_controller, vehicle_batch, vehicle_forces and vehicle_frame
successfully, 10/10 per mode. No regeneration, full suite or integration.
Next check the remaining native callers before removing the header.
