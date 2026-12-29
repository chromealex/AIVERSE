# Battle command handlers in Fledge

2026-12-29. Started at `f3bd40ffdd`, tested alongside `515cc3aeeb`, compiler `daf7494932`. The branch measurement from `python3 tools/fledge/progress.py` was 31.3% moved and 55.4% written. This stage leaves the C++ executable in place.

## Scope

`engine/fledge/battle_commands.fdg` handles `keygen`, `ticket`, `control` and `ping` through `run(host, cmd, args)`. The argument list starts after the command. `BattleReply` holds the exit code and the output and error lines, without their final newlines. The load runner has a separate host.

- `net_tickets` already owns key and ticket encoding, claims and issue. The host supplies secure randomness, a wall clock in milliseconds and a reader for files. Never log the result of key generation or ticket issue.
- `battle_control` signs the request and verifies the first response line. `wire.Reach` owns the stream. The control client polls the connection, flushes queued bytes and accepts a final signed line when the peer closes. It uses a single ten second deadline.
- `net_udp` owns address comparison and ping packets. The client makes up to twenty attempts of fifty ten-millisecond polls and closes its port. The host supplies resolution and a port for the resolved address family.
- Only the command dispatch, argument and result handling live here. No new transport or cryptographic algorithm was added.

## Checks

- Extracted `splitHostPort`, the value lookup and the match, player, slot and expiration assignments from `apps/battle/main.cpp`. The isolated C++ probe used a fixed clock, stopped before ticket issue and performed no I/O beyond the digest. For 4,096 combinations of address, port, match and slot/TTL inputs the digest was `9788367120318094804`. The module test reproduces it.
- `fledge test battle_commands_test.fdg` and `fledge test --feature float battle_commands_test.fdg` on the module and its imports both passed 26/26. `fledge check` and formatting checks passed. The first run failed on a multiline expectation for a one-field JSON reply. The C++ dumper uses the same Fledge formatter, which puts small objects on one line. The test now checks that exact result.
- `tests/fledge/modules/battle_commands_test.fdg` uses fixture bytes, an in-memory reader and clocks, `wire.pair` and `net_sim`. It covers all four commands, all four control operations, missing arguments, an invalid port, unsigned and split replies, failure status, deadlines and port closure. No system networking or real secrets were used.

## Next

Supply the production host from the system modules for files, clocks, secure randomness, streams and datagrams. Route `load` separately. Compare the executable with `apps/battle/main.cpp` before switching the target. Real transports, OS integration, a full build and the complete module suite were outside this isolated check.
