# fledge-media — the client of a match in Fledge (2026-12-29)

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-links.md.

All in `engine/fledge/game` unless said otherwise:

- `match_peer.fdg`: a match in step with the server: goes ahead, goes back, plays again, checksums, the record of the match.
- `match_letters.fdg`: the messages between client and server, and texts that the server sends by key.
- `match_client.fdg`: the client: lobby, rooms, queues, the match, a new connection after a drop, a pause for all, edits in it, voice.
- `match_join.fdg`: joining a hosted match with a ticket.
- `match_judge.fdg`: plays a match again from its commands when the players do not agree. It works in slices in the thread of the server.
- `engine/fledge/judge_thread.fdg`: a judge in its own thread. `match_host.Judge` has `begin` now, and gives `ready` and `stop`.
- `engine/fledge/hero_input.fdg` and `net_pace.fdg` got the rest of `HeroInput.h` and `Smoothing.*`.
- `match_run.take_moment` uses the memory of an old moment again; going back writes into the pools in place (`crossing.refresh`).

Not wired to the C++: its callers move too. The list is in docs/fledge/media.md, "Ready, waits for its callers".

Checks that ran, on Linux x64 with Fledge daf7494932: `python3 tools/fledge/module_tests.py match_client match_host`.
`match_client_test.fdg` plays whole matches of two people over slow, uneven lines with server, clients, match and judge in Fledge:
- a room with rollbacks and one who looks on (43 times back); a queue in step, one who freezes and one whose program was closed;
- a line that breaks; different states are found; who leaves gives up, and the server decides the match itself;
- a pause for all; edits in a pause while both lines break; a hosted match by ticket over encrypted UDP that loses packets.
Both players got the same end and the same sum, and the record of either plays again to the same sums. Three runs at once on a busy computer gave the same.
With `--feature float` the server refuses, as in C++. There `match_setup.fdg` has one test with a sum of the fixed-point mode, which fails; it is not of this stage.

Known faults:
- The systems of a match leave about 98 KB in each step (docs/fledge/media.md, at the end). It is not caused by the client.

NOT RUN: the same match against the C++ client or server, times against C++, two computers, a browser, phones, Windows, macOS.

Next: see fledge-media-to-codex.md.
