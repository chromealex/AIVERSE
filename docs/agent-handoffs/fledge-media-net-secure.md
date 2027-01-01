# fledge-media — stage 9: the encrypted way, tickets, a bad network

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-speech.md.

- `engine/fledge/net_secure.fdg`: open parts of packets, the window of numbers seen before, requests, pings, layouts of tickets.
- `net_air.fdg`: loss, bursts, delay, doubles and the presets of `SimNet.h`; the loopback of `Conn.h` uses it too. `net_lan.fdg`: calls and
  answers in the local network.
- `engine/fledge/NetSecure.h`: these parts for C++. `SecureUdp.cpp`, `MatchTicket.cpp`, `SimNet.cpp`, `Loopback.cpp` and `LanDiscovery.cpp` keep
  sessions, queues and sockets.
- From Fledge itself: `random.Pcg`, `url` (in `net_web.fdg`) and `encoding`, now in `net_link.fdg` and `sound.fdg` too. Hex of `Crypto.cpp` is that of `digests.fdg`.

Results (Linux container, x64), old and new code in one program, with the same random keys:

- 80 000 runs (tickets with damage, three kinds of networks, whole links with loss, repeated and damaged packets, a new address): 0 differ.
- 1 200 runs with the address and undefined sanitizers are clean (before the last changes for speed).
- These runs and times are with Monocypher; since the merge the locks are `sealing.fdg` (area core), which is slower than Monocypher for now.
- Time: whole links 0.98 to 1.07 times the C++, tickets 1.0 to 1.15, the simulated network 1.1, the loopback 1.2 (40 ns for each message).
- CTest: `fledge_net_secure`, `nemi_battle_tests` and the other `fledge_` tests pass.

NOT RUN: MSVC, macOS, iOS, Android, WebAssembly for this stage, two machines in a local network, the whole suite.

Next: the owner wants no part slower than the C++ (2026-12-28), so messages, movies, blows and effects need work. No copies of algorithms that
Fledge has; what it lacks goes there by pull request. Then rollback, smoothing, reports of desyncs, replication, then the mixer. JSON is ready in Fledge (`json`), so the readers of audio.json can move too.
