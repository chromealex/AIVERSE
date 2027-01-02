# City connection client

Code `469838d4f2` follows `5800d5c962`, registration `c90ad8079b`. Last integration progress was 31.4% switched and 58.6% written.

## Scope

`engine/fledge/game/city_client.fdg` follows Client::Client, submit and poll in `engine/net/city/CityNet.cpp` and the getters, close and consuming event queues in CityNet.h. It retains snapshots, tracks standing and moving records independently of the arrival order, keeps the latest projectile set, replaces changed premise rows, and delivers accounts, traffic and simulation events. The handshake keeps the first 64 name bytes and discards an oversized ticket. Commands use the existing match_run archive on a copy. Event text and style are copied from packet offsets. It bounds polling at 256 messages, skips packets above 131072 bytes and limits each event queue to 4096 entries.

The wire codec remains in city.fdg. Identifiers on CityUnit/CityFlying and news are 32-bit bit patterns in the codec's signed ints. The hero getter uses an unsigned value in a long. `city_project.fdg` supplies the common native default premise record to this client and `city_broadcast.fdg`. The client reuses decode buffers and row references, checks each cached ID and invalidates rows after removals. A lower bound on the oldest moving tick avoids scanning when no entity can expire.

## Checks and timings

- Staged `tests/fledge/modules/city_client_test.fdg` alongside engine/fledge. Pinned JIT `fledge test --in city_client_test.fdg city_client_test.fdg` and the float variant each passed 5/5, 290 imported tests excluded. Covered stale, equal and malformed updates, expiry boundary, reordering and re-entry, text and queue limits, and rejected welcomes. An early test needed explicit sharing of prefilled event objects. A later test accidentally stopped at tick four while expecting tick five, fixed with an exclusive upper bound of six.
- `python3 tests/tools/fledge_city_server.py "$BUILD_ROOT/perf-arm-reference" --release-bench` and the same command with `"$BUILD_ROOT/perf-arm-float-old"` each matched 445/445 rows. The comparison now uses the real Fledge client for both players and checks received entity state, premises, balance, event and connection counters alongside all server packets and the 80-tick checksums of both seat policies. It uses the unchanged C++ CityNet.cpp and CityNet.h from the reference tree. The separate continuous-input float discrepancy described in the broadcast handoff remains outside this client change.
- The script times 2048 loopback snapshots of 250 moving units in stable order (7192576 bytes received). Initial deterministic JIT cost 5.99 microseconds per packet. Final deterministic C++ 1.98, JIT 3.28 and isolated Fledge Release 1.86 microseconds. Float C++ 1.74, JIT 3.27 and Fledge Release 1.88 microseconds. These are individual runs. The float Release sample was 8% slower. More repeated timings with real packet churn are needed before claiming speed parity. No shared libraries were regenerated.

## Remaining work

CityNet.cpp setup and FileAccounts were compared in the city-project stage, authority startup and command handling in city-server, publication in city-broadcast and the consumer here. The ticket and hex wrappers already call city.fdg. The native server also accepts an abstract AccountStore. Its Fledge counterpart still takes FileAccounts, and the production MetaAccounts implementation in CityMeta.cpp needs the same interface backed by meta_service. Keep CityNet.cpp pending until the account adapter and checks are complete. The apps/city host and live transports were not switched.
