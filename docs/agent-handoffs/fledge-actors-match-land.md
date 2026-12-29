# fledge-actors — stage 33: a match of people in a world that comes in pieces

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `engine/fledge/cell_loads.fdg`: `ChunkStreamer.cpp`, `AsyncChunkStream.cpp`. `engine/fledge/game/wall_loads.fdg`: `CollisionStream.cpp`, `WorldAssets.cpp`
  (its papers were in `world_papers.fdg` already). `engine/fledge/game/actor_land.fdg`: `ActorStreaming.cpp`. See docs/fledge/actors.md, "A match in a world
  that comes in pieces".
- `VehicleRace::possibleRespawnPositions` and `imminentRespawnPositions` are `actor_vehicles.may_come_back` (0 as the way: any way).
- The regions of a match now look whether the world is there: a car that goes into another region, a destination, a region that wakes. With that the three
  C++ files of regions are ready for the switch.
- A host calls `actor_land.reads(h, read, threads)` once after `actor.begin`, then `actor.ready(h)` before each tick until it says yes, and
  `actor_land.close_land(h)` at the end.
- `game_rows.read` and `actor_rules.book_of` say where a text is broken, as the C++ did ("JSON error at 1:2: ...").

Checked on Linux, fixed point, against the C++ before (its loads built in the way of the web, one piece in each update, so both go the same way step by step):
- 2000 random worlds with 120 requests each: missing and wrong files, broken JSON, too little room, grounds that do not fit, other ranges of ids. After each
  request the same: the answer, all counts, the text of the error, every solid. 2000 random runs of the loads alone with watchers, taking back and refusals.
- About 170 matches of all sixteen kinds, with bots, ways of moving, regions and saves: the same waits, the same solids, the same match after each tick.
- Places where a car of a race may come back: 11 matches, three lengths of way in each tick, the same.
- 31 of these matches again with loads on threads: the match after each tick is the same however the waits fall.
- `module_tests.py actor_match` (30 matches, two in pieces) and `wall_loads` pass; tests of `cell_loads.fdg` (with threads), `wall_loads.fdg` and
  `actor_land.fdg` pass with fixed and floating point.

NOT RUN: numbers with a floating point against the C++ before; time of a tick against
the C++; a full configuration and build and the tests of the merged tree (main port thread); Studio, WebAssembly, MSVC, macOS, iOS, Android,
`check_feature.py`.

Next: what is left of engine/actor (settings, durable shots), then engine/buildings and the region files.
