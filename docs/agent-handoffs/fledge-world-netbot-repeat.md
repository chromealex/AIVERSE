# Repeated netbot matches

Implementation 477c9e6401.

Base a2ea8b15f2. Shared progress 31.3% switched and 57.6% written.

## Native comparison

apps/netbot/main.cpp resets requested and started at MatchEnded, but
requests another game only when NetClient::inMatch() is false.
engine/net/NetClient.h tests match_ there. engine/net/NetClient.cpp
keeps match_ after delivering the end and rating events. Its leaveMatch
would release both the simulation and the room. In contrast,
engine/net/server/ServerMatch.cpp returns a manual room to the lobby
and removes connected players only from matchmade rooms. The same
distinction is present in match_end.finish.

## Change and checks

game/match_client.finish_match separates local cleanup from leaving the
room. Explicit leave_match still does both. game/netbot consumes the end
event, drops the old AI list, keeps any already pending new start and
respects the match limit before sending further lobby requests. A manual
host reuses the room and bot seats. Queued clients request matchmaking
again. This corrects the inherited CLI behavior for multiple games.

Both new netbot_test cases failed the server count assertion before the
fix. They run two clients in a queue or one creator with an AI seat
through two one-second survival matches, then pump the in-memory server
for another 400 ms. They check exact game counts, team one victories,
room retention, peer release and the absence of desync and errors.
Pinned interpreter netbot passed 6/6 fixed and 6/6 float. Float checks
the handshake refusal and skips the lockstep scenarios.
Fixed netbot_stream passed 3/3 and match_client's explicit leave test
passed 1/1. Next verify compiled server and netbot over loopback. No
live sockets or native rebuild in this stage.
