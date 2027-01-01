# Require two completed matches on the same pair of UDP clients
Apps, claude/project-thread-85kgdi.
Implementation f380239191.


Compared apps/netbot/main.cpp and the Fledge client event loop with
the same local test server. Before the fix each executable completed
one game with two bots then exceeded the 12 second observation window.
Both printed exactly one start and one victory per bot. The C++ behavior
remains unchanged. See fledge-world-netbot-repeat.md for the lifecycle fix.

The live test requests two 1v1 matches from a single client process
then exercises the mixed UDP and WebSocket room on the same server.
Each pair must have distinct slots on each round, four ordered events
per client and winner team one both times. Root CTest fledge_server_netbot
and fledge_server_replay passed 2/2 on macOS x86-64 after rebuilding the
Fledge bot. The repeat test also passed with a native server and native
WebSocket joiner. Local loopback only. No external service or real room
was used. Next verify scripted matches with the same peers.
