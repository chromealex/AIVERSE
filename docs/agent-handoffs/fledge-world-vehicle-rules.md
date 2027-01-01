# Vehicle rules and public match types

Base e3cb7407f8. Registration 0b408c961f. Implementation be7008d785.
Last shared reading before integration 31.4% switched, 59.7% written.

## Native comparison

VehicleRules.cpp accepts a driving block and a list of type identifiers.
The standalone Fledge API is game/vehicle_rules.parse_driving(reader,
block, ids). game/drive_setup.cars passes the original block and keeps
tick conversion, reach, decks and direct control checks on the host.
Non-object blocks preserve disabled defaults. Duplicate names in the
type list resolve to the last index. All entries in the vehicle object
must parse, even later duplicates. Keep the first vehicle of each type
and sort once before lower-bound lookup.

The old grid loader serialized and reparsed surfaces and wheels and
repeated the controller reader. Both now read the original document
through rule_cars and share the typed row consumers in game/vehicle_files
with actor files. With a listener, RuleRows.cpp walks all nested objects
before checking a block, including objects inside rejected fields. The
new code does the walk only for a listening reader. It also reproduces
the two wheeled lookups for the object check and the field reader.

Vehicles.h defaults for a new vehicle type and a hit now live alongside
the drive, occupant, rules, sweep and frame constructors in game/vehicles.
The [host comparison](fledge-world-vehicle-host.md) covers entity order,
seating, sticks, lock and pilot changes, motion, hash and archive. Race
dispatch uses the same host and the [race owner](fledge-world-race-positions.md).
VehicleRules.cpp and Vehicles.h are Ready for callers. Keep the native
files until grid and actor C++ targets no longer depend on their API.

## Checks

Built the small tests/fledge/compare/old_sums/vehicle_rules.cpp fixture
on Mac x86_64 with clang++ C++20, -O1 -ffp-contract=off, NEMI_NUMERIC_FLOAT
0 and 1, repo and libraries/include roots. Linked VehicleRules.cpp, Json.cpp,
data/fledge/RuleRows.cpp and matching nemi_vehicles, nemi_engine and
nemi_fledge archives with -Wl,-dead_strip.

The same 29 documents in tests/fledge/modules/vehicle_rules_test.fdg
check header defaults, type resolution, surfaces, wheel parameters,
dimensions, invalid decimals, bounds and exact errors. The access digest
includes the count of iterated objects, key sequence and typed defaults.

| Cumulative digest | Fixed | Float |
|---|---:|---:|
| Fields and errors through document 7 | 2618734213078538950 | 1321818234914691420 |
| Fields and errors through document 29 | 9106163203466689728 | 8369884306618712784 |
| Access through document 29 | -7597645977950521446 | -7597645977950521446 |

Pinned 7e23e18aa9 interpreter matched both modes. Standalone vehicle rules
passed 2/2 per mode and drive_setup checked cleanly. The staged regression
package initially lacked region_mutations.fdg. After linking that source,
vehicle_host, vehicle_damage, vehicle_frame, vehicle_rules, project_driving
and race_restore imports with CPATH set to the repo root passed the
vehicle filter 12/12, driving 2/2 and race restore 5/5 per mode.
No full build or land. Next check remaining mechanics outside engine/vehicles.
