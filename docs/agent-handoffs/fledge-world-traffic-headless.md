# Headless traffic and driving

Implementation 84cf91f272.

Base `e4fbcc7f37`. The last reported measurement before marking the files
Ready was 31.3% switched and 56.4% written.

## Native comparison

All Fledge paths below are under `engine/fledge/game`. The three source files
remain available to their existing C++ callers.

* `engine/game/TrafficPriority.h` maps to `traffic_priority.fdg`. The existing
  active response and beacon checks cover player control, emergency tasks,
  transport ownership, HP and script overrides. Added the missing
  `sync_traffic_signals` using the sorted drive list and the same beacon gate
  before selecting an explicit or automatic siren. The old host template has
  no in-tree invocation. Headless keeps the callback optional.
* `engine/game/Traffic.cpp` uses `traffic_reader.fdg` for parsing, numeric
  ranges, fleet weights, roads, buses, services, lights and pedestrians.
  `traffic_setup.fdg` handles map opt-out, driving compatibility, parking,
  tile and spline networks, crossings, lines and population. The service
  components and ledger use `saved_parts.fdg`. Stop discovery, accessors,
  lights, fleet scaling, road and junction queries, hash and archive records
  remain in `traffic.fdg`. The match registers its event collector in
  `match_run.fdg`. A point 65,536 cells past a junction caused FDG1017 when
  squaring a 32-bit delta. Widening before both products matches the native
  int64_t arithmetic and returns -1.
* `engine/game/Driving.cpp` uses `drive_setup.fdg` for driving rules, type
  reach, surfaces, explicit and spline decks and races. Apply the 32,000
  limit on each parsed deck before insertion, so later malformed paths
  cannot change the first diagnostic. `driving.fdg` owns deck projection,
  height, entry selection, ordered adoption and removal, exit placement,
  forced ejection, lock and autopilot accessors, hashing and deck persistence.
  It delegates drive and seat state to `vehicles.fdg` and race queries,
  hash and IO to `vehicle_race.fdg`. The grid match uses the same systems
  for standalone and shared maps.

## Checks

The pinned interpreter passed all four `traffic headless` cases in both
fixed and float in `tests/fledge/modules/traffic_headless_test.fdg`. The
fixture builds a 16 by 16 crossroads with two cars, a bridge and two heroes.
Checks include signal order and overrides, invalid road side and disabled
map precedence, fleet scaling from the original values, distant junction
lookup, tied entry, deck height, a blocked exit and wreck ejection. The deck
boundary test shares one parsed deck across the test list. A fresh match
reloaded the occupied traffic state and reproduced its checksum and all
save bytes, including vehicle signals and a used-car record.

The existing `shared cars grid` filter also passed 1/1 fixed after 200
steps with a grid race and a reload. No native build or new cross-binary
comparison ran here. Next run the native traffic fixtures when validating
the callers before removal. No C++ or generated files changed.
