# fledge-media — voice settings, city on a server, matches

Owner: engine. Branch `claude/project-thread-d9hega`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. After fledge-media-grpc.md.

- `voice_settings.fdg`: what the player set for voice chat, and the loudness of a frame.
- `city.fdg`: the server keeps a book of all units by number and a table for each player instead of hash maps of C++; units lie in one sorted list of squares. All
  packets are written and read here. The hero that is drawn ahead of the server is here too.
- `match_queue.fdg`: the clock of a match, groups from a queue, seats, ratings.
- `EntityState`, `Shot` and `PremiseState` in `CityNet.h` are rows of `city.fdg` now, with fields of 4 or 8 bytes. The packets did not change.

Checks: `tests/fledge/city_show.cpp` and `match_show.cpp` were built with the old C++ and with Fledge, gcc 13 and clang 18: the same sums, which the tests hold.
The numbers of units that went away have no order in a packet, so they are compared sorted. Voice settings: 3000 random ones, the same way.

Times: docs/fledge/media.md.

NOT RUN: MSVC, MinGW, macOS, iOS, Android, a browser, a real server.

Left in C++: `CityNet.cpp` `prepare`, `contentId` and `FileAccounts` (they work on `Json`, which moves with the core), what is bound to units, shops and accounts of
the game; rooms and connections of the server; `net/shard` (bound to the entities of the world).

Next: what waits for the next version of the Fledge compiler, then the rest of the sound engine.
