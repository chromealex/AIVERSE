# fledge-media — connections and the server of matches in Fledge (2026-12-29)

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-speaker.md.

Connections (`engine/fledge`):
- `net_conn.fdg`: a connection as games see it, and two ends inside one program.
- `net_udp.fdg`: open and encrypted UDP over a `Port`, and the server that lets clients in. It stands on `net_end.fdg`, `net_door.fdg`, `net_channel.fdg`.
- `net_tickets.fdg`: tickets of players and the locks of packets. `net_sim.fdg`: a network made up for tests, and bad weather before a real port.
- `engine/system/fledge/net_ways.fdg`: the same over sockets, WebSocket, the search for games in the local network, plain HTTP. `SocketHost.c` got
  `nemi_system_random`: the random module of Fledge cannot be used for keys on Windows, and its crypto module needs libsodium.

Server:
- `match_server.fdg` and its parts `match_{house,lobby,play,guests,hosted,end,bytes}.fdg`: all that the server decides and keeps.
- `match_host.fdg`: connections, voices, replays, the judge in a thread, machines that play along, hosted matches, settings from a file.
- `battle_control.fdg`: requests of a matchmaker. `engine/system/fledge/match_ports.fdg`: listening, and the port of that desk.
- `map_info.fdg`: what both sides know of a map (`describeMap`).

Not wired to the C++: its callers move too. The list is in docs/fledge/media.md, "Ready, waits for its callers".

Checks that ran, on Linux x64:
- `match_server_test.fdg`: 8 random scenes, 26 354 messages, questions to the host and answers are the same as those that the C++ server gave.
- `ways_test.fdg`: the questions of tests/net_mobile/battle_tests.cpp to encrypted UDP (loss, repeated packets, a new address, ping), and UDP,
  encrypted UDP, WebSocket, local network and HTTP over real sockets inside one program. It found that a token over 2^31 was read with a sign:
  about half of the open connections heard nothing from their client. Only the new code had this.
- `match_host_test.fdg`: the hosted matches and the desk of battle_tests.cpp, a lobby up to the verdict and the replay (read again by
  `game/replay.fdg`), voices with and without datagrams, a machine, tickets of another matchmaker, real sockets.
- Memory: 320 s of a running match with chat, pings and checksums: not one page more.

Other than before: an error inside a machine that plays along or a judge is no longer caught by the server; they say it with their answer.

NOT RUN: Windows, macOS, phones, browser; two computers; C++ clients against this server; load runs (`battle::runBattleLoad`); times against the C++;
the old C++ tests after the changes in `net_channel.fdg`, `net_end.fdg`, `net_ws.fdg` (their exports only pass the type check).

Next: the client of a match (`NetClient`), then online services, city, replication.
