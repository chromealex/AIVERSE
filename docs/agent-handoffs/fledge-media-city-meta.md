# City accounts and world service

Code `43d33c8bf5` follows `933492b12e`. Registrations `571175b365` and `d264524aed` are on the integration branch. Last reported progress was 31.4% switched and 58.6% written.

## Scope

`engine/fledge/game/city_project.fdg` now supplies the enter, save and known callbacks of CityNet.h AccountStore. Its file adapter keeps the existing city_server.start API intact. Pass city_meta.store(accounts) to city_server.start_with to use the service instead. City server startup, admission, save, departure and sell-out all use the same interface.

`engine/fledge/game/city_meta.fdg` follows CityMeta.cpp. The adapter sends local trusted requests to meta_service.execute, with service revision as the initial operation counter and two clock reads per call. Duplicate profile creation is tolerated. The adapter counts refused world calls, preserves known-account iteration order and queries the world service for absent players. The service still owns transactions and validation. JSON account values are copied at the game_data boundary.

## Comparison

- Pinned JIT `fledge test --in city_meta_test.fdg city_meta_test.fdg` staged with engine/fledge passed 3/3 in both numeric modes. Also reran city_server_test in deterministic mode, 3/3. The new tests cover tests/tests_city_net.inc city_accounts_in_the_meta_service with a compact direct-control map. A real city client receives 42 raw cash after 25 ticks, then disconnects and the authority sets the offline flag and saves. Rejected commits, a missing world module, ordering and restart are covered separately.
- `python3 tests/tools/fledge_city_meta.py "$BUILD_ROOT/perf-arm-reference"` and the same command with `"$BUILD_ROOT/perf-arm-float-old"` passed 81/81 rows each, using examples/meta/service.json. The reference compiles the original CityMeta.cpp and Service.cpp with matching headers. It compares 32 accounts, ordering, save, leave, absence, failed requests and the full extras documents before and after restart. The first native probe used a const JSON subscript to update the wallet and an ambiguous integer overload. The corrected probe uses find and int64_t.
- Repeated `tests/tools/fledge_city_server.py` with `--release-bench` against both builds, 445/445 rows each. Each sample covers 2048 snapshots of 250 moving entities in stable order. Seven samples per mode showed deterministic medians of 1.48 microseconds C++, 3.32 JIT and 1.87 Fledge Release. Float medians were 1.49, 3.48 and 1.87 microseconds. The repeated timings show a real 25–26% Release slowdown for this loop compared to the C++ host using the shared city codec. The initial script refactor missed a colon in the source-file check, caught by the help invocation and fixed before running either suite.

## Status

CityMeta.cpp and its header have counterpart functions and differential coverage. CityNet's file and service backends are now both represented, in addition to the setup, authority, broadcast and client stages. The main city app remains on C++. Before switching it, address snapshot overhead, verify vehicle and traffic incident branches and track the separate continuous float trajectory difference in the broadcast handoff. No common libraries were regenerated.
