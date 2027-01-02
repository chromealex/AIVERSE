# Loading sample modules from parsed data

Base deaf61e3df. Registration 9a36e732a8. Implementation 6c997c5cd9
and correction 71fb03f251 use the shared JSON access work in 2b09891a99.

Gather, Fog Tour, waypoint learning, Director, wave rules, waypoint and
Courtyard now use the parsed configuration tree directly. game_access.flatten
passes rows to existing readers without a JSON writer and a second parse.
See fledge-core-json-access.md for the Json.cpp event and row oracle.
tests/fledge/modules/json_access_test.fdg also compares the old text path
on nested, escaped, NUL and duplicate inputs.

## Checks

The initial combined driver omitted sample_digest.fdg. The module runner
then caught an invalid question mark on Courtyard's non-failing reader.
After correction, 11 module suites passed via module_tests.py and the
combined driver passed 397 tests per numeric mode.

Used tests/tools/fledge_headless_examples.py check with all 16 projects
from fledge_headless_copies.py, seed 7. Before and after arm64 Release
executables agreed on checksums, save and AI bytes, restore and load.
Included native x86_64 references for the eight RTS projects and the three
universal AI projects for correctness only.

Eight alternating timed pairs with headless_speed.measure and compare,
seed 7, workers 0, 60 game seconds, previous and current Fledge hosts.
Median loop times in milliseconds were 4.5 to 4 for fog-memory, unchanged
at 1 for order-upgrade, 2 for action-rpg, 4 for universal_ai, 3 for
Director and 8 for Gather. These short runs check for loop regressions.
They cannot isolate the setup savings.

Integration f7ac380547 tracks twin_format dependencies and exercises
string.format in tests/tools/fledge_project_hooks.py. The twin suites
passed 660 tests per mode. Eight paired Release runs against the original
C++ host at 60 game seconds matched 16 format commands and checksums.
Median loop time fell from 112 to 46 ms fixed and 110 to 46 ms float.

Next check other users of JSON text conversions for observable formatting
and validation differences before migrating. Keep native JSON listeners
available until the remaining editor paths are covered.
