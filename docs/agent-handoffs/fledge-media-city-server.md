# City server authority and connection loop

Code `87713d732a` follows project setup `42b1bb1d31` and its handoff. Registration `f48c081b53`. Last reported progress was 31.4% switched and 58.6% written.

## Scope

`engine/fledge/game/city_server.fdg` follows the Server constructor through step in `engine/net/city/CityNet.cpp`. It opens an authoritative match, controls vacant seats, imports account data, admits guests and ticket holders, sends welcomes, enforces poll and command limits, and stamps player and tick from the connection and match. It saves and restores commerce, careers and hero home positions through carrying_over and city_project. Disconnect releases the stick, controller and optional seat hero. The simulation owns traffic scaling and command execution. Auth uses the existing city ticket and digests.equal functions. The city command packet uses the match archive command with an unconditional args length, as in Simulation.cpp.

The caller supplies event collection and broadcast at the original tick boundaries. Snapshot production, broadcast timing statistics, the network client, and selection in apps/city remain separate work. The account store here is FileAccounts. Do not mark the entire CityNet.cpp ready.

## Checks

- Staged `tests/fledge/modules/city_server_test.fdg` with engine/fledge. Pinned JIT `fledge test --in city_server_test.fdg city_server_test.fdg` and its float variant each passed 3/3 targeted cases. The filter excluded 290 imported tests. Checks include guest uniqueness, command queue and size limits, timeout boundary, ticket expiry, rejected mismatches, snapshot cadence, disconnected seat cleanup and commerce/career re-entry.
- `python3 tests/tools/fledge_city_server.py "$BUILD_ROOT/perf-arm-reference"` and the same command with `"$BUILD_ROOT/perf-arm-float-old"` passed. The driver compiles the original CityNet.cpp and runs native loopback connections against the JIT implementation. The native tree at `257968fad3` has the same CityNet.cpp and CityNet.h contents. The test verifies both files before compiling. Both numeric modes matched all 40 rows, including two welcome summaries and 38 per-tick simulation checksums. Covered both empty seat policies, direct and guest admission, forged player and future tick fields overwritten by the server, a burst exceeding 16 queued commands, and departure on tick 12. Snapshot rate one at 20 Hz places the first broadcast outside the 19-tick comparison.
- Initial native link failed with mixed simulation header revisions and incomplete dependencies. The driver now reads the reference build's matching include root and static library paths. The first JIT staging lacked gpu.c. The comparison now includes this dependency and surfaces compiler diagnostics. No common libraries were generated.

Next connect collectEvents and broadcast to the existing city packet encoder and extend differential checks to the packets emitted on the twentieth tick and later.
