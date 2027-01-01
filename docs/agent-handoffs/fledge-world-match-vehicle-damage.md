# Damage zones and authored vehicle tracks

Base 595119cce7. Registration 09f5c9bace. Implementation 0dc6555b7c.
Shared reading 31.4% switched, 59.5% written.

## Scope

VehicleData.h used to have two gaps in game/vehicle_files.fdg. The reader
skipped all damage zones and stopped before the tracks. It now consumes
the existing rule_cars rows, keeps penalties, validates the whole
definition, normalizes gate normals, resolves optional respawn locations
and yaw, and checks race lines and courses. The vehicle file uses 3D
milli-units. The map race block still uses scaled ground coordinates.
A surface overlay can be read without mutating its base table.

game/vehicle_damage.fdg keeps state by zone id. The vehicle_harm solver
owns damage ordering, nearest zone selection, repairs, transformations
and performance. The adapter checks compatibility, validates tick order
and commits only successful results. game/library_vehicles.fdg now uses
the same loader and state instead of walking one hardcoded zone and
track. Its hit uses the original local coordinate (0, 0, -2).

## Checks

Ran tests/fledge/compare/old_sums/vehicle_damage.cpp with pre-port
VehicleData.h and VehicleDamage.h, then with both current headers. The
test reads examples/libraries/mechanics/vehicles-sports/vehicles.json.
It checks surface names and map errors, all track points, slots and
gates, zone penalties, local and world points, unordered and repeated
hits, rejected ticks, critical failure, repairs, performance, events
and state. Both native runs and the Fledge test yielded
13847906825791567780 fixed and 4150098334248185766 float.

Reproduce with scratch on BUILD_VOLUME and the existing x86_64 archive.

```sh
old=$(mktemp -d "$TMPDIR/damage.XXXXXX")
mkdir -p "$old/engine/mechanics"
git show cafe1317ff^:engine/mechanics/VehicleData.h > "$old/engine/mechanics/VehicleData.h"
git show 10fd73c6b5^:engine/mechanics/VehicleDamage.h > "$old/engine/mechanics/VehicleDamage.h"
for mode in 0 1; do
  for headers in "$old" .; do
    clang++ -std=c++20 -arch x86_64 -O3 -ffp-contract=off -DNEMI_NUMERIC_FLOAT=$mode \
      -I"$headers" -I. -Ilibraries/include -include engine/fledge/Perks.h -include engine/fledge/VehicleCare.h \
      tests/fledge/compare/old_sums/vehicle_damage.cpp engine/data/Json.cpp engine/data/fledge/RuleRows.cpp \
      engine/core/Fixed.cpp engine/core/FixedMath.cpp "$BUILD_ROOT/mac/libnemi_fledge.a" \
      -Wl,-dead_strip -o "$old/test-$mode" && "$old/test-$mode" "$PWD"
  done
done
```

The first mixed-header compile needed the two explicit includes for the
current seats. The first overlay check expected sorted names, but both
native and Fledge readers assign new ids in source order. The first
float zone check used the fixed archive's RuleRows implementation.
Compiling that translation unit in the test mode fixed the mismatch.

Ran the 7e23e18aa9 interpreter in both modes with CPATH set to the repo
root, importing vehicle_damage_test, vehicle_frame_test and
library_vehicles_test, filter vehicle. All 10 tests passed in each mode,
including the existing definition and record hashes. No shared build,
regeneration or integration.

## Next

VehicleData.h, VehicleDamage.h and the VehicleDefinition aggregate in
mechanics/Vehicles.h are Ready for callers. Retain the C++ headers until
their native users switch. This stage preserves the actor host's selection
of controller and seats. It does not introduce new combat rules for actors.
Check the remaining race respawn policy in engine/vehicles/VehicleRace.cpp.
