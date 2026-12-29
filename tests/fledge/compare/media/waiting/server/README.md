# The match server in Fledge (engine/net/server)

State 2026-12-29: complete, equal to the C++ code byte for byte (relay.cpp: 111,539 messages, the sums of tests/fledge/server_relay.cpp;
lobby.cpp: 5,600 random scenes with damaged messages, about 8 million messages, the log lines, reports, ratings files and replays), memory
flat over 100,000 matches (leak.cpp). About 5 % slower than C++ in lobby.cpp and 20 % in relay.cpp, clients included: to do after the port.

Needs a Fledge with PR 103 (memory of an object) and PR 124 (places of deleted arrays).

- Into engine/fledge: match_bytes, match_house, match_lobby, match_play, match_end, match_hosted, match_guests, match_server and the changed
  match_relay and match_queue. Export as in nemi_srv.fdg. Old exports match_*/relay_* go, with tests/fledge/match_show.cpp.
- Server.cpp replaces engine/net/server/Server.cpp; ServerInternal.h, ServerMatch.cpp, ServerHosted.cpp, Matchmaker.cpp, ServerReserved.cpp
  and ServerVoice.cpp go. Server.h stays as it is.
- lobby.cpp becomes tests/fledge/server_lobby.cpp with sums of the C++ code; leak.cpp a check that memory stays flat.
- One difference on purpose: a QueueJoin whose list of maps is damaged gets "no such queue", as before stage 9; since then the maps before the
  damage counted.
- To compare again: lib.sh, cmp.sh, run.sh, many.sh (paths of the container inside), trace/ finds what stays in memory.
