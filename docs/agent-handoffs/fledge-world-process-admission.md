# World Processes project admission

Implementation 8ae4070801.

Base `4b164a00dc`. Shared progress 31.3% switched and 57.5% written.

## Native comparison

`libraries/include/nemilib/world/WorldProcessesNativeModule.h` reads suite
flags and rejects CROWD gravity on a flat host before hydrating entities.
When a forest is active it requires Boolean true for a bank's rootFalls
before parsing the bank pipeline. `engine/data/Json.h` treats the string
"true" as the fallback false here. `WorldProcessesMapHydration.h` checks
each entity in four groups, basic, extended, extended links and basic
links. Component keys in the map can appear in any order.

`engine/fledge/game/process_module.fdg` checks the host between flag parsing
and map preparation. It checks the forest dependency after hydration.
`engine/fledge/game/process_map.fdg` uses native component priority while
preserving entity order and the original prepare entry point.

## Checks

Three new tests through match_setup.begin failed before the change. The
first errors were EchoZone, missing heightfield and EchoPortal respectively,
where C++ checks gravity, rootFalls and EchoZone first. Added a fourth
test for coverage of every process form in the priority list.

Pinned Fledge interpreter with the following module filters passed.

- `tests/fledge/modules/process_admission_test.fdg` (process admission) 4/4 fixed and 4/4 float.
- `tests/fledge/modules/process_map_test.fdg` (world map) 2/2 fixed.
- `tests/fledge/modules/process_module_test.fdg` (world processes installs) 1/1 fixed including save and restore.

No native rebuild or compiled demo rerun here. Next compare the distinct
extended and basic link diagnostics for stale and incompatible targets.
