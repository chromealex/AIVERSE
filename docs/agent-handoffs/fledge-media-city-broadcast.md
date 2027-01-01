# City authority broadcasts

Code `9143cc8ea7` follows `87713d732a` and `ce29e6e030`. Registration `ef54026e45` is on the integration branch. Last reported progress was 31.4% switched and 58.6% written.

## Scope

`engine/fledge/game/city_broadcast.fdg` implements Server::collectEvents, tellPremises, tellNews and broadcast from `engine/net/city/CityNet.cpp`. Use city_broadcast.step(server) after polling. It binds the two callbacks of city_server.step and reads the authoritative match ECS. The existing city codec handles sorting, interest, table growth and packet formats. Server and peer state in `engine/fledge/game/city_server.fdg` retains visibility, news, private premises and account deltas between ticks and measures broadcast time.

Event location fallback affects visibility only. News keeps the original coordinates and resolves missing trigger messages before delivery. Only the operator sees financial fields. The latest snapshot and reliable updates use the separate connection methods.

## Checks

- Staged `tests/fledge/modules/city_broadcast_test.fdg` beside the engine package. Pinned JIT `fledge test --in city_broadcast_test.fdg city_broadcast_test.fdg` passed 3/3 in both deterministic and float modes, with 290 imported tests excluded. Also reran city_server_test in deterministic mode, 3/3 passed. The first news assertion missed a real player-defeated event collected on tick one. The test now checks that event and the appended messages. Other checks cover the 96 event limit, delivery after table growth and the operator's private accounts.
- `python3 tests/tools/fledge_city_server.py "$BUILD_ROOT/perf-arm-reference"` and the same command with `"$BUILD_ROOT/perf-arm-float-old"` matched 263/263 output rows in each mode. Native CityNet.cpp and CityNet.h were checked against this tree. The test compares every packet by recipient and delivery channel plus statistics and checksums over 80 ticks for each of two empty-seat policies. It covers 7 Hz snapshots over 20 Hz simulation, a disconnect, stick release and 25 owned premises crossing the 24-entry packet boundary.
- The additional `--continuous` run matched 261/261 rows in deterministic mode. In float mode both policies differed only in the tick 43 checksum, 259/261 matching rows. Every packet and counter matched. This strict optional scenario still returns failure for that discrepancy.
- Diagnostic probes compared the two position, velocity and facing components as double bits. A first temporary probe accessed a missing hero and crashed. Restricting the read to the occupied seat with an existing hero at tick 43 isolated one ULP in velocity X and facing X. For the input angle 8037, a separate arm64 Clang C++20 probe at `-O3 -fno-fast-math` computing sin and cos of the same turn together called `__sincos_stret` and returned X bits 4604448924563846684. A separate sin returned 4604448924563846685. These were the exact native and Fledge facing values. No shared math changes or checksum tolerances were introduced.

Next port the CityNet client and integrate the application host. Vehicle, projectile and traffic incident branches still need dedicated end-to-end city project coverage. Keep the cross-runtime float trigonometry discrepancy separate from wire checks. CityNet.cpp is not ready to retire.
