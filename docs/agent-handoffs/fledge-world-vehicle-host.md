# Vehicle dispatch and occupant state

Base 2533c2d11d. Registration 786d9c1ffa and c5af2d03b0. Implementation
5877c0a144. Shared reading before integration 31.4% switched, 59.7% written.

## Scope

VehicleSystems.h has one step and three race methods for both hosts.
The independent grid traversal is gone. game/vehicle_systems.fdg binds
the grid controls, terrain, sweep, damage, race and placement once per
tick. game/vehicle_host.fdg now orders both hosts. The race controls
use the same pedal selection as normal driving without retaining a
binding or capturing it in its own closure. A bot can wake a parked
vehicle. A stale race input never follows a recycled entity index.

Vehicles.cpp queries and changes live in game/vehicles.fdg.
Reading the driver used to index the packed data before a borrowed row
was materialized. Seating could also bypass materialization. Query,
seat and post-step pose now account for lazy rows. Both pose writes
use the same position, yaw, speed and deck. The screen stick goes through
vehicle.stick as in the native adapter. VehicleStep.cpp delegates the
controller to the existing solver. game/vehicle_step.fdg keeps damage
credit from the start of each sweep even if its first victim disappears.

VehiclePersistence.cpp has matching IO in game/persistence.fdg and
validation and hash in game/outside.fdg. Hashing can borrow an ordered
column since it does not dispatch callbacks. A swapped column still
takes a sorted copy. Both hosts keep snapshots when callbacks can remove
vehicles. These four files are Ready for callers. Keep the native files.
Check VehicleRules.cpp and the remaining Vehicles.h contract separately.

## Checks

Built tests/fledge/compare/old_sums/vehicle_host.cpp with clang++ C++20
on Mac x86_64 at -O1 -ffp-contract=off with NEMI_NUMERIC_FLOAT set to
0 and 1, repo and libraries/include header roots, matching nemi_vehicles,
nemi_engine and nemi_fledge archives and -Wl,-dead_strip. The 18 events,
including credit for a second victim, agree. The test hashes each archive
byte as a u32 after hashing with decks disabled and enabled.

| Check | Fixed | Float |
|---|---:|---:|
| World without decks | -5246562782582532744 | 3221220470363607243 |
| Then with decks | 4239230506567170129 | -7759169461955334071 |
| Then 832 bytes with occupant | 3311458247254735877 | 5408833141368096106 |
| Then occupied world and 290 bytes | 9108649636486965910 | -8547416874868554021 |

The first combined float digest failed when compared across CPUs.
Reproduced with the original C++ stick mapping alone. At angles ±7/16
turns the absolute steering bit pattern differs by two between the two
Mac math libraries. NEMI_STICK_ONLY runs all 34 stick cases separately.
For each architecture use the matching archive with the command below.

```sh
clang++ -std=c++20 -arch "$ARCH" -DNEMI_NUMERIC_FLOAT=1 -DNEMI_STICK_ONLY \
  -O3 -ffp-contract=off -I. -Ilibraries/include \
  tests/fledge/compare/old_sums/vehicle_host.cpp engine/vehicles/Vehicles.cpp \
  "$LIB/libnemi_fledge.a" -Wl,-dead_strip -o "$TMPDIR/compare-stick-$ARCH"
"$TMPDIR/compare-stick-$ARCH"
```

The independent fixed digest is -9200620903914715668. Float is
5175599024955851897 for arm64 and -5937161619026951915 for x86_64.
Both native outputs were verified. No Linux or other host run.

Pinned 7e23e18aa9 interpreter on Mac arm64, fixed and float, with CPATH
set to the repo root. Initial closure syntax errors in the new test
were corrected before comparison. The vehicle_host, vehicle_order,
vehicle_frame, vehicle_batch, shared_cars and project_driving test imports
passed filters vehicle (10), shared cars (4) and driving (2) per mode.
The race_positions, race_restore and race_session imports passed the
race filter (13) per mode. After switching the stick mapping the final
vehicle_host_test.fdg passed 3/3 and project_driving_test.fdg 2/2 per
mode including both headless driving checksums. No full build or
integrated Release timing was attempted.
